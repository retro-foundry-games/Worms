/* SPDX-License-Identifier: GPL-2.0-or-later */
/* In place of ../network.c's transports: the IPX calls go over UDP broadcast,
 * the COM port over a TCP connection. The lobby and the game above them are
 * ../network.c's.
 *
 *   NETINFO          the game's own settings; set and without -M_, IPX
 *   WORMS_BROADCAST  IPX's broadcast address (default 255.255.255.255)
 *   WORMS_SERIAL     listen[:PORT] or HOST[:PORT]: the other end of the cable
 */
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>
#include <sys/socket.h>
#include <unistd.h>

#include "../worms.h"
#include "port.h"

char *__real_getenv(const char *name);

/* network.c's DOS memory: nothing here uses it. */
uint32_t dpmi_dos_alloc(int bytes) { (void)bytes; return 0; }
int dpmi_dos_free(uint32_t block) { (void)block; return 0; }

/* network.c asks DPMI only whether IPX is there (INT 2Fh, 7A00h); it prints
 * the version from the two bytes it is pointed at. */
void dpmi_real_int(int number, dpmiregs_t *real)
{
    static uint8_t version[2] = { 3, 0 };

    if (number == 0x2f && real->eax == 0x7a00) {
        real->eax |= 0xff;
        real->es = 0;
        real->edi = 0;
        real->ebx = (uint32_t)(uintptr_t)version;
    }
}

/* --- IPX --- */
struct datagram {
    char magic[4];
    uint8_t source[10], node[6], frame[13];
};

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static int udp = -1;
static netbuffer_t buffers[32];

void net_ipx_open_socket(void)
{
    struct sockaddr_in here = { .sin_family = AF_INET, .sin_port = htons(net_socket) };
    int on = 1;
    int s = socket(AF_INET, SOCK_DGRAM | SOCK_NONBLOCK, 0);

    if (s < 0 || setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &on, sizeof on)
        || setsockopt(s, SOL_SOCKET, SO_BROADCAST, &on, sizeof on)
        || bind(s, (struct sockaddr *)&here, sizeof here)) {
        perror("the network socket");
        exit(1);
    }
    pthread_mutex_lock(&mutex);
    udp = s;
    pthread_mutex_unlock(&mutex);
}

void net_ipx_close_socket(void)
{
    pthread_mutex_lock(&mutex);
    if (udp >= 0)
        close(udp);
    udp = -1;
    pthread_mutex_unlock(&mutex);
}

/* A node number of this run's own: the machines are ordered by it. */
void net_ipx_get_address(void)
{
    memset(net_addresses[0], 0, sizeof net_addresses[0]);
    if (getrandom(net_addresses[0] + 4, 6, 0) != 6)
        exit(1);
}

void net_ipx_listen(int buffer)
{
    pthread_mutex_lock(&mutex);
    memset(&buffers[buffer], 0, sizeof buffers[buffer]);
    buffers[buffer].in_use = 1;
    pthread_mutex_unlock(&mutex);
}

void net_ipx_alloc_buffers(void)
{
    memset(buffers, 0, sizeof buffers);
    for (int i = 0; i < 32; i++)
        net_ipx_buffers[i] = &buffers[i];
    for (int i = 1; i < 32; i++)
        net_ipx_listen(i);
}

int net_ipx_free_buffers(void) { return 0; }

void net_ipx_send_frame(int machine, netframe_t frame)
{
    const char *to = __real_getenv("WORMS_BROADCAST");
    struct sockaddr_in there = { .sin_family = AF_INET, .sin_port = htons(net_socket) };
    struct datagram d;

    if (udp < 0 || machine > net_machine_count)
        return;
    there.sin_addr.s_addr = inet_addr(to ? to : "255.255.255.255");
    memcpy(d.magic, "WRMS", 4);
    memcpy(d.source, net_addresses[0], sizeof d.source);
    if (machine < 0)
        memset(d.node, 0xff, sizeof d.node);
    else
        memcpy(d.node, net_addresses[machine] + 4, sizeof d.node);
    memcpy(d.frame, &frame, sizeof d.frame);
    if (sendto(udp, &d, sizeof d, 0, (struct sockaddr *)&there, sizeof there) < 0)
        perror("sending to the network");
}

/* The driver's receive, from the window's thread: a packet for this machine
 * goes into a buffer that is listening. */
void net_pump(void)
{
    static const uint8_t all[6] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

    pthread_mutex_lock(&mutex);
    while (udp >= 0) {
        struct datagram d;
        int i;

        for (i = 1; i < 32 && !buffers[i].in_use; i++)
            ;
        if (i == 32)
            break;
        ssize_t got = recv(udp, &d, sizeof d, 0);
        if (got < 0)
            break;
        if (got != sizeof d || memcmp(d.magic, "WRMS", 4)
            || !memcmp(d.source, net_addresses[0], sizeof d.source)
            || (memcmp(d.node, all, 6) && memcmp(d.node, net_addresses[0] + 4, 6)))
            continue;
        memcpy(buffers[i].source, d.source, sizeof d.source);
        memcpy((void *)&buffers[i].frame, d.frame, sizeof d.frame);
        buffers[i].completion = 0;
        __atomic_thread_fence(__ATOMIC_SEQ_CST);
        buffers[i].in_use = 0;
    }
    pthread_mutex_unlock(&mutex);
}

/* --- the COM port --- */
static int link_fd = -1;
static uint8_t received[sizeof(netframe_t)];
static unsigned received_count;

static int link_listen(const char *port)
{
    struct sockaddr_in here = { .sin_family = AF_INET, .sin_port = htons(atoi(port)) };
    int on = 1, s = socket(AF_INET, SOCK_STREAM, 0), peer = -1;

    if (s >= 0 && !setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &on, sizeof on)
        && !bind(s, (struct sockaddr *)&here, sizeof here) && !listen(s, 1)) {
        printf("waiting for the other machine on port %s\n", port);
        fflush(stdout);
        peer = accept(s, NULL, NULL);
    }
    if (s >= 0)
        close(s);
    return peer;
}

static int link_connect(const char *host, const char *port)
{
    struct addrinfo hints = { .ai_family = AF_INET, .ai_socktype = SOCK_STREAM }, *found;

    if (getaddrinfo(host, port, &hints, &found))
        return -1;
    int s = -1;
    for (int tries = 0; s < 0 && tries < 120; tries++) {
        s = socket(found->ai_family, found->ai_socktype, found->ai_protocol);
        if (s >= 0 && connect(s, found->ai_addr, found->ai_addrlen)) {
            close(s);
            s = -1;
            usleep(500000);
        }
    }
    freeaddrinfo(found);
    return s;
}

int net_serial_open(int port, int bits, int stop_bits, uint32_t parity, uint32_t baud,
                    uint32_t clock, int irq, int fifo)
{
    const char *end = __real_getenv("WORMS_SERIAL");
    char host[256];
    int on = 1;

    (void)port; (void)bits; (void)stop_bits; (void)parity;
    (void)baud; (void)clock; (void)irq; (void)fifo;
    if (!end) {
        printf("set WORMS_SERIAL to listen or to the other machine's address\n");
        return -1;
    }
    snprintf(host, sizeof host, "%s", end);
    char *colon = strrchr(host, ':');
    const char *service = "23213";
    if (colon) {
        *colon = 0;
        service = colon + 1;
    }
    link_fd = strcmp(host, "listen") ? link_connect(host, service) : link_listen(service);
    if (link_fd < 0) {
        perror(end);
        return -1;
    }
    setsockopt(link_fd, IPPROTO_TCP, TCP_NODELAY, &on, sizeof on);
    fcntl(link_fd, F_SETFL, O_NONBLOCK);
    received_count = 0;
    return 0;
}

void net_serial_close(void)
{
    if (link_fd >= 0)
        close(link_fd);
    link_fd = -1;
}

void net_serial_send_frame(const netframe_t *frame)
{
    const uint8_t *at = (const uint8_t *)frame;
    size_t left = sizeof *frame;

    while (link_fd >= 0 && left) {
        ssize_t sent = send(link_fd, at, left, MSG_NOSIGNAL);
        if (sent >= 0) {
            at += sent;
            left -= sent;
        } else if (errno != EAGAIN) {
            net_serial_close();
        }
    }
}

int net_serial_recv_frame(netframe_t *frame)
{
    if (link_fd < 0)
        return 0;
    ssize_t got = recv(link_fd, received + received_count, sizeof received - received_count, 0);
    if (got > 0)
        received_count += got;
    if (received_count < sizeof received)
        return 0;
    memcpy(frame, received, sizeof received);
    received_count = 0;
    return 1;
}

/* No modem to dial. */
void net_modem_dial(void) { }
