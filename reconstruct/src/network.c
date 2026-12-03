/* WRMS.EXE (Worms, Team17, 1995), code object, 0x13c675-0x13fd79: one
 * translation unit. The serial port's driver for a game over a COM port or
 * modem (two rings of 1024 bytes, filled and emptied from the UART's
 * interrupt, and the packets of a netframe_t, 13 bytes, in them), and from
 * 0x13d102 the network game above it: the saved tick counts, the keys as one
 * dword, the table of the machines found, and IPX; from 0x13ded3 its settings
 * from the environment's NETINFO, a check that every machine has the same net
 * configuration file, the wait for the machines to be found, over IPX or the
 * serial port, the start and the end of the network game, the wait for the
 * others in step, the sides' machines, the messages they send, and a tick's
 * exchange of keys and mouse.
 *
 * 0x13c8d3 (puts a byte), 0x13c926 (takes one), 0x13caee (sends a packet)
 * and 0x13cc00 (takes one) save the flags around a cli and rotate a checksum
 * byte with asm.h's macros (docs/units.md). What ties it: functions as far as
 * 0x13f8b9 end in jumps into 0x13cc00's end (0x13cd60, 0x13cd63, 0x13cd64),
 * 0x13d526 and 0x13d566 into 0x13d062's (0x13d0fc), and 0x13da2b, 0x13daf9
 * and 0x13e7b1 into 0x13e372's (0x13e548, 0x13e54d). The object ends after
 * 0x13f8b9 and by 0x13fda5 (docs/units.md); 0x13fcba and 0x13fd6a, which use
 * its data, are kept in it, but that is not shown. */
/* wcc-flags: -zq -ox -s -5r */
#include <conio.h>
#include <dos.h>
#include <i86.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "asm.h"
#include "worms.h"


#pragma intrinsic(inp, outp)
#pragma intrinsic(memcpy, strlen)

/* 0x37f188: a received packet's bytes, and 0x37f198: one to send: which of
 * the 8 bytes of data are zero, a byte of the frame's number, and the others.
 * Their sizes are inferred from what follows each. */
extern uint8_t net_rx_packet[16], net_tx_packet[16];
/* 0x37f1a8, 0x37f5a8: the rings of bytes to send and received. */
extern uint8_t net_tx_ring[0x400], net_rx_ring[0x400];
/* 0x1727b0, 0x1727b4: where the next byte received goes and the next one is
 * taken from. 0x1727b8, 0x1727bc: the same of the ring to send. volatile: the
 * handler writes 0x1727b0, 0x1727b4 and 0x1727bc (0x13c675, 0x13c6e0) and
 * reads 0x1727b8, and 0x13cc00, 0x13c8d3, 0x13c926 and 0x13caee read or write
 * them with interrupts as the caller had them. */
extern volatile int32_t net_rx_head, net_rx_tail;
/* 0x1727c0: where the last packet put in the ring to send starts. */
extern int32_t net_tx_packet_start;
/* 0x1727c4: the packets received whose checksum was wrong. */
extern int32_t net_bad_checksums;
/* 0x37fcd0 to 0x37fce0: the IRQ, its interrupt controller's port and the
 * interrupt's number; the IRQ's bit in the controller's mask, and what that
 * bit was. */
extern int32_t net_irq, net_pic_port, net_irq_vector, net_irq_bit, net_irq_old_bit;
/* 0x37fce4: set for a 16550A. 0x37fce8: how many bytes the UART takes when its
 * transmitter is empty. 0x37fcec: how many of them it can still take.
 * 0x37fcf0: the UART's first port. */
extern int32_t net_uart_16550, net_uart_fifo_size, net_uart_tx_room, net_uart_port;
/* 0x37fd00: the handler to install. 0x37fd06: the one it replaces. */
extern void (__interrupt __far *net_serial_handler)();
extern void (__interrupt __far *net_serial_old_handler)();
extern char net_com_no_port_text[], net_com_no_uart_text[], net_com_no_irq_text[], net_com_16550_text[];
extern char net_com_uart_text[], net_com_settings_fmt[], net_text_two_newlines[], net_uart_register_fmt[];

/* 0x13c675: takes what the UART has received into the ring, the oldest byte
 * going when it is full, and enables the receiver's interrupt. */
void net_serial_receive(void)
{
    while (inp(net_uart_port + 5) & 1) {
        net_rx_ring[net_rx_head++] = inp(net_uart_port);
        net_rx_head &= 0x3ff;
        if (net_rx_head == net_rx_tail) {
            net_rx_tail = (net_rx_head + 1) & 0x3ff;
        }
    }
    outp(net_uart_port + 1, inp(net_uart_port + 1) | 1);
}

/* 0x13c6e0: gives the UART what it can take of the ring to send, and enables
 * the transmitter's interrupt if something is left. */
void net_serial_transmit(void)
{
    int port;

    port = net_uart_port + 5;
    for (;;) {
        if (inp(port) & 0x20) {
            net_uart_tx_room = net_uart_fifo_size;
        }
        if (net_uart_tx_room && net_tx_tail != net_tx_head) {
            outp(net_uart_port, net_tx_ring[net_tx_tail++]);
            net_tx_tail &= 0x3ff;
            net_uart_tx_room--;
            port = net_uart_port + 5;
        } else {
            break;
        }
    }
    if (net_tx_tail != net_tx_head) {
        outp(net_uart_port + 1, inp(net_uart_port + 1) | 2);
    }
}

/* 0x13c770: the UART's interrupt handler. */
void __interrupt __far net_serial_isr(void)
{
    outp(net_uart_port + 1, 0);
    while (!(inp(net_uart_port + 2) & 1)) {
    }
    net_serial_receive();
    net_serial_transmit();
    if (net_pic_port == 0xa0) {
        outp(0xa0, 0x20);
    }
    outp(0x20, 0x20);
}

/* 0x13c7c4: installs the handler on irq and unmasks it. */
void net_serial_hook_irq(int irq)
{
    net_irq = irq;
    if (irq > 7) {
        net_irq_vector = irq + 0x70;
        net_pic_port = 0xa0;
    } else {
        net_irq_vector = irq + 8;
        net_pic_port = 0x20;
    }
    net_serial_handler = net_serial_isr;
    net_serial_old_handler = _dos_getvect(net_irq_vector);
    _dos_setvect(net_irq_vector, net_serial_handler);
    net_irq_bit = 1 << (net_irq & 7);
    net_irq_old_bit = inp(net_pic_port + 1) & net_irq_bit;
    outp(net_pic_port + 1, inp(net_pic_port + 1) & ~net_irq_bit);
}

/* 0x13c883: masks the IRQ, puts the old handler back and then the IRQ's bit as
 * it was. */
void net_serial_unhook_irq(void)
{
    outp(net_pic_port + 1, inp(net_pic_port + 1) | net_irq_bit);
    _dos_setvect(net_irq_vector, net_serial_old_handler);
    outp(net_pic_port + 1, inp(net_pic_port + 1) | net_irq_old_bit);
}

/* 0x13c8d3: puts a byte in the ring to send, the oldest lost and -1 returned
 * when it is full, then gives the UART what it can take with interrupts
 * disabled. */
int net_serial_put_byte(uint8_t byte)
{
    int result;

    result = 0;
    net_tx_ring[net_tx_head++] = byte;
    net_tx_head &= 0x3ff;
    if (net_tx_head == net_tx_tail) {
        net_tx_tail = (net_tx_head + 1) & 0x3ff;
        result = -1;
    }
    asm_pushf_cli();
    net_serial_transmit();
    asm_popf();
    return result;
}

/* 0x13c926: takes what the UART has received with interrupts disabled, then
 * the next byte of the ring received, -1 if there is none. */
int net_serial_get_byte(void)
{
    uint8_t c;

    asm_pushf_cli();
    net_serial_receive();
    asm_popf();
    if (net_rx_tail != net_rx_head) {
        c = net_rx_ring[net_rx_tail++];
        net_rx_tail &= 0x3ff;
        return c;
    }
    return -1;
}

/* 0x13c962: packs frame into 0x37f198, leaving out the bytes of data that are
 * zero, and returns the length. Of frame's number only the low byte goes. */
int net_frame_pack(const netframe_t *frame)
{
    int i, length;

    net_tx_packet[1] = frame->number;
    net_tx_packet[2] = frame->data[0];
    net_tx_packet[3] = frame->data[1];
    net_tx_packet[4] = frame->data[2];
    net_tx_packet[5] = frame->data[3];
    net_tx_packet[6] = frame->data[4];
    net_tx_packet[7] = frame->data[5];
    net_tx_packet[8] = frame->data[6];
    net_tx_packet[9] = (frame->bits[0] & 0x33) | ((frame->bits[1] & 0x33) << 2);
    length = 2;
    net_tx_packet[0] = 0;
    for (i = 0; i < 8; i++) {
        if (net_tx_packet[i + 2]) {
            net_tx_packet[length++] = net_tx_packet[i + 2];
        } else {
            net_tx_packet[0] |= 1 << i;
        }
    }
    return length;
}

/* 0x13c9fb: unpacks the packet at 0x37f188 into frame and returns 13, a
 * frame's size. The number's other bytes are those of the last frame's
 * (0x37fb35), one 256 higher if the low byte is less than that one's. */
int net_frame_unpack(netframe_t *frame)
{
    unsigned int i;
    int j, k, packed;
    uint32_t number;

    number = net_frames[1].number;
    packed = 10;
    for (i = 0; i < 8; i++) {
        if (net_rx_packet[0] & (1 << i)) {
            packed--;
        }
    }
    for (j = 9, k = 7; k != -1; j--, k--) {
        if (net_rx_packet[0] & (1 << k)) {
            net_rx_packet[j] = 0;
        } else {
            net_rx_packet[j] = net_rx_packet[--packed];
        }
    }
    if (net_rx_packet[1] < (number & 0xff)) {
        number += 0x100;
    }
    frame->number = (number & 0xffffff00) | net_rx_packet[1];
    frame->data[0] = net_rx_packet[2];
    frame->data[1] = net_rx_packet[3];
    frame->data[2] = net_rx_packet[4];
    frame->data[3] = net_rx_packet[5];
    frame->data[4] = net_rx_packet[6];
    frame->data[5] = net_rx_packet[7];
    frame->data[6] = net_rx_packet[8];
    frame->bits[0] = net_rx_packet[9] & 0x33;
    frame->bits[1] = (net_rx_packet[9] & 0xcc) >> 2;
    return sizeof(netframe_t);
}

/* 0x13caee: puts frame in the ring to send as a packet: a byte of 0x80 and
 * the checksum's two nibbles xored, the checksum (each byte xored into it
 * rotated left once), and the bytes net_frame_pack packs. If none of the last
 * packet has been given to the UART yet, this one takes its place. Then gives
 * the UART what it can take; interrupts are disabled around both accesses of
 * the positions the handler moves. */
void net_serial_send_frame(const netframe_t *frame)
{
    unsigned int length, i;
    unsigned int sum;
    int head;
    unsigned int since;

    length = net_frame_pack(frame);
    sum = 0;
    for (i = 0; i < length; i++) {
        sum = asm_rolb(sum);
        sum ^= net_tx_packet[i];
    }
    head = ((sum & 0xf) | 0x80) ^ ((sum >> 4) & 0xf);
    asm_pushf_cli();
    since = (net_tx_head - net_tx_packet_start) & 0x3ff;
    if (((net_tx_head - net_tx_tail) & 0x3ff) > since) {
        net_tx_head = net_tx_packet_start;
    }
    net_tx_packet_start = net_tx_head;
    asm_popf();
    for (i = 0; i < length + 2; i++) {
        switch (i) {
        case 0:
            net_tx_ring[net_tx_head++] = head;
            break;
        case 1:
            net_tx_ring[net_tx_head++] = sum;
            break;
        default:
            net_tx_ring[net_tx_head++] = net_tx_packet[i - 2];
            break;
        }
        net_tx_head &= 0x3ff;
        if (net_tx_head == net_tx_tail) {
            net_tx_tail = (net_tx_head + 1) & 0x3ff;
        }
    }
    asm_pushf_cli();
    net_serial_transmit();
    asm_popf();
}

/* 0x13cc00: takes what the UART has received with interrupts disabled, then
 * looks in the ring received for a packet: a byte of 0x80 and two nibbles, the
 * checksum and as many bytes as the third says are not zero. One whose
 * checksum agrees is taken out and unpacked into frame, and 1 returned. A
 * wrong checksum is counted in 0x1727c4; past it, or a first byte that is
 * not a packet's, one byte is passed over and the search goes on. 0 when
 * what is left is not a whole packet. The first
 * byte's test reads (low nibble == the checksum's low nibble) ^ its high
 * nibble, as C's precedence gives it. The checksum's low nibble is an
 * asm_and_f_eax. */
int net_serial_recv_frame(netframe_t *frame)
{
    unsigned int avail, check, bits, packed, sum, i;
    int first;

    asm_pushf_cli();
    net_serial_receive();
    asm_popf();
    for (;;) {
        avail = (net_rx_head - net_rx_tail) & 0x3ff;
        if (avail < 4) {
            break;
        }
        first = net_rx_ring[net_rx_tail & 0x3ff];
        check = net_rx_ring[(net_rx_tail + 1) & 0x3ff];
        if ((first & 0xf0) == 0x80 && (first & 0xf) == asm_and_f_eax(check) ^ ((check >> 4) & 0xf)) {
            bits = net_rx_ring[(net_rx_tail + 2) & 0x3ff];
            packed = 10;
            for (i = 0; i < 8; i++) {
                if (bits & (1 << i)) {
                    packed--;
                }
            }
            if (packed + 2 > avail) {
                break;
            }
            sum = 0;
            for (i = 0; i < packed; i++) {
                sum = asm_rolb(sum);
                sum ^= net_rx_ring[(net_rx_tail + i + 2) & 0x3ff];
            }
            if (check == sum) {
                for (i = 0; i < packed; i++) {
                    net_rx_packet[i] = net_rx_ring[(net_rx_tail + i + 2) & 0x3ff];
                }
                net_rx_tail = (net_rx_tail + packed + 2) & 0x3ff;
                net_frame_unpack(frame);
                return 1;
            }
            net_bad_checksums++;
        }
        net_rx_tail = (net_rx_tail + 1) & 0x3ff;
    }
    return 0;
}

/* 0x13cd7d: sets up the UART at port: bits of data (5 to 8, else 8), stop bits
 * (1 or 2), parity ('NONE', 'ODD' or 'EVEN'), baud from clock, and the FIFO's
 * threshold fifo (1, 4, 8 or 14 bytes, or 0 for none); installs the handler on
 * irq. Returns 0, or -1 without a port, a UART or an IRQ. baud holds the
 * divisor after its division. The register pins hold stop_bits in EDI,
 * parity in ESI, fifo in EBX, the stop bits' field and the probe in ECX and
 * the parity kind in EDX.
 */
int net_serial_open(int port, int bits, int stop_bits, uint32_t parity,
               uint32_t baud, uint32_t clock, int irq, int fifo)
{
    int failed, length, stops, kind;
    int stop_field, lcr;
    stop_bits = asm_pass_edi(stop_bits);
    parity = asm_pass_esi(parity);
    fifo = asm_pass_ebx(fifo);

    if (!port) {
        printf(net_com_no_port_text);
        return -1;
    }
    net_uart_port = port;
    outp(net_uart_port + 1, 0);
    outp(net_uart_port + 4, 0);
    outp(net_uart_port + 4, 0x1f);
    outp(net_uart_port + 4, 0);
    outp(net_uart_port + 4, 0x10);
    failed = inp(net_uart_port + 6);
    outp(net_uart_port + 4, 0x1f);
    failed &= 0xf0;
    failed |= (inp(net_uart_port + 6) & 0xf0) != 0xf0;
    outp(net_uart_port + 4, 0);
    failed = asm_pass_ecx(failed);
    if (failed) {
        printf(net_com_no_uart_text);
        return -1;
    }
    if (!irq) {
        printf(net_com_no_irq_text);
        return -1;
    }
    switch (bits) {
    case 5:
        length = 0;
        break;
    case 6:
        length = 1;
        break;
    case 7:
        length = 2;
        break;
    case 8:
    default:
        length = 3;
        break;
    }
    switch (stop_bits) {
    case 1:
        stops = 0;
        break;
    case 2:
        stops = 1;
        break;
    default:
        stops = 0;
        break;
    }
    stop_field = stops << 2;
    stop_field = asm_pass_ecx(stop_field);
    switch (parity) {
    case 'ODD':
        kind = 1;
        break;
    case 'EVEN':
        kind = 3;
        break;
    case 'NONE':
        kind = 0;
        break;
    default:
        kind = 0;
        break;
    }
    lcr = stop_field | (asm_pass_edx(kind) << 3);
    lcr |= length;
    outp(net_uart_port + 3, lcr);
    outp(net_uart_port + 1, 0);
    baud = clock / (baud << 4);
    outp(net_uart_port + 3, 0x80);
    outp(net_uart_port, baud & 0xff);
    outp(net_uart_port + 1, (baud >> 8) & 0xff);
    outp(net_uart_port + 3, lcr);
    switch (fifo) {
    case 0:
        outp(net_uart_port + 2, 0);
        break;
    case 1:
        outp(net_uart_port + 2, 7);
        break;
    case 4:
        outp(net_uart_port + 2, 0x47);
        break;
    case 8:
        outp(net_uart_port + 2, 0x87);
        break;
    case 14:
        outp(net_uart_port + 2, 0xc7);
        break;
    }
    if ((inp(net_uart_port + 2) & 0xc0) == 0xc0 && fifo) {
        net_uart_16550 = 1;
        net_uart_tx_room = 0;
        net_uart_fifo_size = 16;
    } else {
        outp(net_uart_port + 2, 0);
        net_uart_16550 = 0;
        net_uart_tx_room = 0;
        net_uart_fifo_size = 1;
    }
    if (net_uart_16550) {
        printf(net_com_16550_text);
    } else {
        printf(net_com_uart_text);
    }
    inp(net_uart_port + 6);
    outp(net_uart_port + 4, 0xb);
    inp(net_uart_port + 5);
    net_serial_hook_irq(irq);
    printf(net_com_settings_fmt, net_uart_port, net_irq_vector, net_irq);
    outp(net_uart_port + 1, 1);
    return 0;
}

/* 0x13d03c: turns the UART's interrupts, FIFO and modem lines off and removes
 * the handler. */
void net_serial_close(void)
{
    outp(net_uart_port + 1, 0);
    outp(net_uart_port + 2, 0);
    outp(net_uart_port + 4, 0);
    net_serial_unhook_irq();
}

/* 0x13d062: prints the UART's first 7 registers, with the divisor's latch
 * both ways. No call of it was found. */
void net_serial_dump_regs(void)
{
    unsigned int i;

    printf(net_text_two_newlines);
    for (i = 0; i < 7; i++) {
        printf(net_uart_register_fmt, i, inp(net_uart_port + i));
    }
    outp(net_uart_port + 3, inp(net_uart_port + 3) ^ 0x80);
    printf(net_text_newline);
    for (i = 0; i < 7; i++) {
        printf(net_uart_register_fmt, i, inp(net_uart_port + i));
    }
    outp(net_uart_port + 3, inp(net_uart_port + 3) ^ 0x80);
    printf(net_text_two_newlines);
}

/* 0x172800: how many tick counts are saved at 0x37efe8. */
extern int32_t net_tick_stack_depth;
extern int32_t net_saved_ticks[8];
/* 0x172808: the tick at which 0x13d4d3 sets 0x172804, 0 when it is not
 * waiting. */
extern int32_t net_waiting, net_wait_until;
/* 0x37fcf8: the DOS memory of the buffers, as 0x1397f2 gave it. */
extern uint32_t net_dos_block;
extern char net_frame_save_error_text[], net_frame_restore_error_text[], net_send_fmt[], net_send_error_fmt[];
extern char net_listen_error_fmt[], net_get_fmt[], net_players_full_text[], net_dos_alloc_error_text[];
extern char net_dos_alloc_text[], net_dos_free_error_text[], net_dos_free_text[], net_sockets_full_text[];
extern char net_socket_open_text[], net_open_error_fmt[];

/* 0x13d102: saves the tick count. */
void input_tick_save(void)
{
    if (net_tick_stack_depth > 7) {
        printf(net_frame_save_error_text);
        exit(1);
    }
    net_saved_ticks[net_tick_stack_depth++] = input_timer_ticks;
}

/* 0x13d13e: sets the tick count back to the last one saved. */
void input_tick_restore(void)
{
    if (net_tick_stack_depth == 0) {
        printf(net_frame_restore_error_text);
        exit(1);
    }
    input_timer_ticks = net_saved_ticks[--net_tick_stack_depth];
}

/* 0x13d17a: clears the keys and the two flags that come with them. */
void input_clear_keys(void)
{
    int i;

    for (i = 0; i < 0x100; i += 4) {
        *(uint32_t *)(input_keys + i) = 0;
    }
    input_mouse_left = 0;
    input_mouse_right = 0;
}

/* 0x13d19d: sets the keys, by scan code, and the two flags, of the bits set in
 * keys. */
void net_keys_unpack(uint32_t keys)
{
    if (keys & 1) {
        input_keys[0x19] = 1;
    }
    if (keys & 2) {
        input_keys[0x02] = 1;
    }
    if (keys & 4) {
        input_keys[0x03] = 1;
    }
    if (keys & 8) {
        input_keys[0x04] = 1;
    }
    if (keys & 0x10) {
        input_keys[0x05] = 1;
    }
    if (keys & 0x20) {
        input_keys[0x06] = 1;
    }
    if (keys & 0x40) {
        input_keys[0x0c] = 1;
    }
    if (keys & 0x80) {
        input_keys[0x0d] = 1;
    }
    if (keys & 0x100) {
        input_keys[0x2a] = input_keys[0x36] = 1;
    }
    if (keys & 0x200) {
        input_keys[0x4b] = 1;
    }
    if (keys & 0x400) {
        input_keys[0x4d] = 1;
    }
    if (keys & 0x800) {
        input_keys[0x48] = 1;
    }
    if (keys & 0x1000) {
        input_keys[0x50] = 1;
    }
    if (keys & 0x2000) {
        input_keys[0x1c] = 1;
    }
    if (keys & 0x4000) {
        input_keys[0x39] = 1;
    }
    if (keys & 0x8000) {
        input_keys[0x3b] = 1;
    }
    if (keys & 0x10000) {
        input_keys[0x3c] = 1;
    }
    if (keys & 0x20000) {
        input_keys[0x3d] = 1;
    }
    if (keys & 0x40000) {
        input_keys[0x3e] = 1;
    }
    if (keys & 0x80000) {
        input_keys[0x3f] = 1;
    }
    if (keys & 0x100000) {
        input_keys[0x40] = 1;
    }
    if (keys & 0x200000) {
        input_keys[0x41] = 1;
    }
    if (keys & 0x400000) {
        input_keys[0x42] = 1;
    }
    if (keys & 0x800000) {
        input_keys[0x43] = 1;
    }
    if (keys & 0x1000000) {
        input_keys[0x44] = 1;
    }
    if (keys & 0x2000000) {
        input_keys[0x57] = 1;
    }
    if (keys & 0x4000000) {
        input_keys[0x32] = 1;
    }
    if (keys & 0x8000000) {
        input_keys[0x38] = 1;
    }
    if (keys & 0x10000000) {
        input_keys[0x01] = 1;
    }
    if (keys & 0x20000000) {
        input_mouse_left = 1;
    }
    if (keys & 0x40000000) {
        input_mouse_right = 1;
    }
}

/* 0x13d337: the keys and the two flags as 0x13d19d's bits. */
uint32_t net_keys_pack(void)
{
    uint32_t keys;

    keys = 0;
    if (input_keys[0x19]) {
        keys |= 1;
    }
    if (input_keys[0x02]) {
        keys |= 2;
    }
    if (input_keys[0x03]) {
        keys |= 4;
    }
    if (input_keys[0x04]) {
        keys |= 8;
    }
    if (input_keys[0x05]) {
        keys |= 0x10;
    }
    if (input_keys[0x06]) {
        keys |= 0x20;
    }
    if (input_keys[0x0c]) {
        keys |= 0x40;
    }
    if (input_keys[0x0d]) {
        keys |= 0x80;
    }
    if (input_keys[0x36] || input_keys[0x2a]) {
        keys |= 0x100;
    }
    if (input_keys[0x4b]) {
        keys |= 0x200;
    }
    if (input_keys[0x4d]) {
        keys |= 0x400;
    }
    if (input_keys[0x48]) {
        keys |= 0x800;
    }
    if (input_keys[0x50]) {
        keys |= 0x1000;
    }
    if (input_keys[0x1c]) {
        keys |= 0x2000;
    }
    if (input_keys[0x39]) {
        keys |= 0x4000;
    }
    if (input_keys[0x3b]) {
        keys |= 0x8000;
    }
    if (input_keys[0x3c]) {
        keys |= 0x10000;
    }
    if (input_keys[0x3d]) {
        keys |= 0x20000;
    }
    if (input_keys[0x3e]) {
        keys |= 0x40000;
    }
    if (input_keys[0x3f]) {
        keys |= 0x80000;
    }
    if (input_keys[0x40]) {
        keys |= 0x100000;
    }
    if (input_keys[0x41]) {
        keys |= 0x200000;
    }
    if (input_keys[0x42]) {
        keys |= 0x400000;
    }
    if (input_keys[0x43]) {
        keys |= 0x800000;
    }
    if (input_keys[0x44]) {
        keys |= 0x1000000;
    }
    if (input_keys[0x57]) {
        keys |= 0x2000000;
    }
    if (input_keys[0x32]) {
        keys |= 0x4000000;
    }
    if (input_keys[0x38]) {
        keys |= 0x8000000;
    }
    if (input_keys[0x01]) {
        keys |= 0x10000000;
    }
    if (input_mouse_left) {
        keys |= 0x20000000;
    }
    if (input_mouse_right) {
        keys |= 0x40000000;
    }
    return keys;
}

/* 0x13d4d3: sets 0x172804 once 50 ticks have passed since the first call. Its
 * three parameters are not used: the callers pass (0, 63, 0) and (63, 0, 0),
 * which may be a colour. */
void net_wait_start(int a, int b, int c)
{
    if (net_wait_until) {
        if (net_wait_until > input_timer_ticks) {
            return;
        }
    } else {
        net_wait_until = input_timer_ticks + 50;
        return;
    }
    if (!net_waiting) {
        net_waiting = 1;
    }
}

/* 0x13d509: ends that wait. */
void net_wait_end(void)
{
    net_wait_until = 0;
    if (net_waiting) {
        net_waiting = 0;
    }
}

/* 0x13d526: the time of day in seconds. No call of it was found. It ends in a
 * jump into 0x13d062's end. */
int net_time_seconds(void)
{
    struct dostime_t time;

    _dos_gettime(&time);
    return time.hour * 3600 + time.minute * 60 + time.second;
}

/* 0x13d566: the time of day in hundredths of a second. */
int net_time_hundredths(void)
{
    struct dostime_t time;

    _dos_gettime(&time);
    return time.hour * 360000 + time.minute * 6000 + time.second * 100
        + time.hsecond;
}

/* 0x13d5b0: calls real-mode interrupt number with the registers at real
 * (DPMI function 0x300, through intr). */
void dpmi_real_int(int number, dpmiregs_t *real)
{
    union REGPACK regs;
    struct SREGS segments;

    memset(&regs, 0, sizeof regs);
    segread(&segments);
    regs.x.eax = 0x300;
    regs.x.ebx = number;
    regs.x.ecx = 0;
    regs.x.es = segments.es;
    regs.x.edi = (uint32_t)real;
    intr(0x31, &regs);
}

/* 0x13d603: is machine's address the sender's of the packet in buffer? */
int net_ipx_is_sender(int buffer, int machine)
{
    long i;

    for (i = 0; i < 10; i++) {
        if (net_addresses[machine][i] != net_ipx_buffers[buffer]->source[i]) {
            return 0;
        }
    }
    return 1;
}

/* 0x13d640: compares the addresses of two machines: -1, 0 or 1. */
int net_address_compare(int a, int b)
{
    long i;

    for (i = 0; i < 10; i++) {
        if (net_addresses[a][i] < net_addresses[b][i]) {
            return -1;
        }
        if (net_addresses[a][i] > net_addresses[b][i]) {
            return 1;
        }
    }
    return 0;
}

/* 0x13d68f: puts the machines in the order of their addresses, with each one's
 * place and who is first. */
void net_sort_machines(void)
{
    int i, j, swapped, machine;

    for (i = 0; i < 16; i++) {
        net_machine_order[i] = i;
    }
    swapped = 1;
    while (swapped) {
        swapped = 0;
        for (i = 1; i < net_machine_count; i++) {
            if (net_address_compare(net_machine_order[i - 1], net_machine_order[i]) < 0) {
                machine = net_machine_order[i - 1];
                net_machine_order[i - 1] = net_machine_order[i];
                net_machine_order[i] = machine;
                swapped = 1;
            }
        }
    }
    for (i = 0; i < net_machine_count; i++) {
        for (j = 0; j < net_machine_count; j++) {
            if (i == net_machine_order[j]) {
                net_machine_places[i] = j;
            }
        }
    }
    net_first_machine = net_machine_order[0];
    net_machine0_first = net_machine_order[0] == 0;
}

/* 0x13d74d: sends frame to machine, or to all of them (a negative number),
 * from buffer 0; a number past the count sends nothing, the count itself does
 * send, to what the table holds there. The driver only reads packet. */
void net_ipx_send_frame(int machine, netframe_t frame)
{
    dpmiregs_t real;
    volatile netbuffer_t *packet;
    int buffer, i, j;

    if (machine < 0 || machine <= net_machine_count) {
        buffer = 0;
        memset(&real, 0, sizeof real);
        real.es = (int)net_ipx_buffers[buffer] >> 4;
        real.esi = (int)net_ipx_buffers[buffer] & 0xf;
        real.ebx = 3;
        while (net_ipx_buffers[buffer]->in_use) {
        }
        if (net_ipx_buffers[buffer]->completion) {
            printf(net_send_fmt, net_ipx_buffers[buffer]->completion);
            exit(1);
        }
        memset(net_ipx_buffers[buffer], 0, sizeof(netbuffer_t));
        for (i = 0; i < 4; i++) {
            net_ipx_buffers[buffer]->source[i] =
                net_ipx_buffers[buffer]->destination[i] = net_addresses[0][i];
        }
        j = 0;
        while (j < 6) {
            net_ipx_buffers[buffer]->source[4 + j] = net_addresses[0][4 + j];
            if (machine < 0) {
                net_ipx_buffers[buffer]->immediate[j] =
                    net_ipx_buffers[buffer]->destination[4 + j] = 0xff;
            } else {
                net_ipx_buffers[buffer]->immediate[j] =
                    net_ipx_buffers[buffer]->destination[4 + j] =
                        net_addresses[machine][4 + j];
            }
            j++;
        }
        packet = net_ipx_buffers[buffer];
        packet->type = 4;
        packet->socket = net_socket;
        packet->fragment_segment = (int)&packet->checksum >> 4;
        packet->fragment_offset = (int)&net_ipx_buffers[buffer]->checksum & 0xf;
        packet->fragment_size = 0x2b;
        packet->fragments = 1;
        packet->source_socket = net_socket;
        packet->destination_socket = net_socket;
        net_ipx_buffers[buffer]->frame = frame;
        dpmi_real_int(0x7a, &real);
        if (real.eax & 0xff) {
            printf(net_send_error_fmt, real.eax & 0xff);
            exit(1);
        }
    }
}

/* 0x13d8f9: gives buffer to the driver to receive a packet into. */
void net_ipx_listen(int buffer)
{
    dpmiregs_t real;
    /* volatile keeps the stores in order; the driver only reads these. */
    volatile netbuffer_t *packet;

    memset(net_ipx_buffers[buffer], 0, sizeof(netbuffer_t));
    packet = net_ipx_buffers[buffer];
    packet->type = 4;
    packet->socket = net_socket;
    packet->fragment_segment = (int)&packet->checksum >> 4;
    packet->fragment_offset = (int)&net_ipx_buffers[buffer]->checksum & 0xf;
    packet->fragment_size = 0x2b;
    packet->fragments = 1;
    memset(&real, 0, sizeof real);
    real.es = (int)net_ipx_buffers[buffer] >> 4;
    real.ebx = 4;
    real.esi = (int)net_ipx_buffers[buffer] & 0xf;
    dpmi_real_int(0x7a, &real);
    if (real.eax & 0xff) {
        printf(net_listen_error_fmt, real.eax & 0xff);
        exit(1);
    }
}

/* 0x13d9c1: takes the frames that have come over the serial port, keeping the
 * newest that is not 0x13d9f9's. */
void net_serial_poll_frames(void)
{
    netframe_t frame;

    while (net_serial_recv_frame(&frame)) {
        if (frame.keys != 0xd72b524d && frame.number >= net_frames[1].number) {
            net_frames[1] = frame;
        }
    }
}

/* 0x13d9f9: takes the same frames, keeping those whose keys are 0xd72b524d,
 * and says whether one came. */
int net_serial_poll_search(void)
{
    netframe_t frame;
    int found;

    found = 0;
    while (net_serial_recv_frame(&frame)) {
        if (frame.keys == 0xd72b524d) {
            net_frames[1] = frame;
            found = 1;
        }
    }
    return found;
}

/* 0x13da2b: takes the packets received, keeping each machine's newest frame
 * whose keys are not 0xd72b524d. */
void net_ipx_poll_frames(void)
{
    unsigned int i, j;

    for (i = 1; i < 32; i++) {
        if (!net_ipx_buffers[i]->in_use) {
            if (net_ipx_buffers[i]->completion) {
                printf(net_get_fmt, net_ipx_buffers[i]->completion);
                exit(1);
            }
            if (net_ipx_buffers[i]->frame.keys != 0xd72b524d) {
                for (j = 1; j < net_machine_count; j++) {
                    if (net_ipx_is_sender(i, j)
                        && net_ipx_buffers[i]->frame.number
                            >= net_frames[j].number) {
                        net_frames[j] = net_ipx_buffers[i]->frame;
                    }
                }
            }
            net_ipx_listen(i);
        }
    }
}

/* 0x13daf9: takes the packets received while machines are looked for: of
 * those whose keys are 0xd72b524d, a new sender is added to the table, and a
 * known one's frame, but not machine 0's, is replaced if its mouse_dx is less
 * than the one kept. Returns how many machines there are. */
int net_ipx_poll_search(void)
{
    unsigned int i, j;
    int found;
    long k;

    for (i = 1; i < 32; i++) {
        if (!net_ipx_buffers[i]->in_use) {
            if (net_ipx_buffers[i]->completion) {
                printf(net_get_fmt, net_ipx_buffers[i]->completion);
                exit(1);
            }
            if (net_ipx_buffers[i]->frame.keys == 0xd72b524d) {
                found = 0;
                for (j = 0; j < net_machine_count; j++) {
                    if (net_ipx_is_sender(i, j)) {
                        if (j && net_frames[j].mouse_dx
                                > net_ipx_buffers[i]->frame.mouse_dx) {
                            net_frames[j] = net_ipx_buffers[i]->frame;
                        }
                        found = 1;
                    }
                }
                if (!found) {
                    if (net_machine_count < 16) {
                        k = 0;
                        for (; k < 10; k++) {
                            net_addresses[net_machine_count][k] =
                                net_ipx_buffers[i]->source[k];
                        }
                        net_frames[net_machine_count] = net_ipx_buffers[i]->frame;
                        net_machine_count++;
                    } else {
                        printf(net_players_full_text);
                    }
                }
            }
            net_ipx_listen(i);
        }
    }
    return net_machine_count;
}

/* 0x13dc31: makes the 32 buffers in DOS memory and has all but the first
 * receive. */
void net_ipx_alloc_buffers(void)
{
    netbuffer_t *buffers;
    int i;

    net_dos_block = dpmi_dos_alloc(32 * sizeof(netbuffer_t));
    buffers = (netbuffer_t *)((net_dos_block & 0xffff) << 4);
    memset(buffers, 0, 32 * sizeof(netbuffer_t));
    for (i = 0; i < 32; i++) {
        net_ipx_buffers[i] = &buffers[i];
    }
    for (i = 1; i < 32; i++) {
        net_ipx_listen(i);
    }
}

/* 0x13dc89: frees them. */
int net_ipx_free_buffers(void)
{
    return dpmi_dos_free(net_dos_block);
}

/* 0x13dc93: asks IPX for this machine's address (function 9) and puts it first
 * in the table. */
void net_ipx_get_address(void)
{
    dpmiregs_t real;
    uint32_t block;

    block = dpmi_dos_alloc(0x20);
    if (!block) {
        printf(net_dos_alloc_error_text);
        exit(1);
    } else {
        printf(net_dos_alloc_text);
    }
    memset(&real, 0, sizeof real);
    real.ebx = 9;
    real.es = block;
    real.esi = 0;
    dpmi_real_int(0x7a, &real);
    memcpy(net_addresses[0], (void *)((block & 0xffff) << 4),
           sizeof net_addresses[0]);
    if (dpmi_dos_free(block)) {
        printf(net_dos_free_error_text);
        exit(1);
    } else {
        printf(net_dos_free_text);
    }
}

/* 0x13dd67: opens the socket (function 0). */
void net_ipx_open_socket(void)
{
    dpmiregs_t real;

    memset(&real, 0, sizeof real);
    real.eax = 0;
    real.ebx = 0;
    real.edx = net_socket;
    dpmi_real_int(0x7a, &real);
    switch (real.eax & 0xff) {
    case 0:
        break;
    case 0xfe:
        printf(net_sockets_full_text);
        exit(1);
        break;
    case 0xff:
        printf(net_socket_open_text);
        exit(1);
        break;
    default:
        printf(net_open_error_fmt, real.eax & 0xff);
        exit(1);
        break;
    }
}

/* 0x13ddf7: closes it (function 1). It ends in a jump into 0x13dd67's
 * end. */
void net_ipx_close_socket(void)
{
    dpmiregs_t real;

    memset(&real, 0, sizeof real);
    real.ebx = 1;
    real.edx = net_socket;
    dpmi_real_int(0x7a, &real);
}

/* 0x13de2a: clears the machines' frames. */
void net_clear_frames(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        net_frames[i].number = 0;
        net_frames[i].keys = 0;
        net_frames[i].mouse_dx = 0;
        net_frames[i].mouse_dy = 0;
        net_frames[i].queued_key = 0;
        net_frames[i].team_slots = 0;
    }
}

/* 0x13de64: a copy, from malloc, of what follows key in text up to a space,
 * or 0 if key is not there or ends the text. */
char *net_info_get_value(const char *text, const char *key)
{
    int length;
    int i;
    char *at, *copy;

    at = strstr(text, key);
    if (!at) {
        return 0;
    }
    at += strlen(key);
    length = strlen(at);
    if (!length) {
        return 0;
    }
    for (i = 0; i < length && at[i] != ' '; i++) {
    }
    length = i;
    copy = malloc(length + 1);
    for (i = 0; i < length; i++) {
        copy[i] = at[i];
    }
    copy[i] = '\0';
    return copy;
}


/* The settings, by NETINFO's letters. 0x1727c8: -C, the net configuration
 * file's name (inferred from its messages), 0 for none. 0x1727cc: -W, the
 * seconds to wait for machines. 0x1727d0: -T, 0x1727d4: -P, 0x1727e8: -S, the
 * socket. The -M_ ones are the serial port's: 0x1727e0: -M_P, 0x1727dc: -M_I,
 * 0x1727d8: -M_B, 0x1727e4: -M_T; any of the four sets 0x1727fc. 0x37f008:
 * -M_D's text in capitals; its size is inferred from what follows it. */
extern char *net_config_file;
extern int32_t net_wait_seconds, net_resend_ticks, net_option_p, net_serial_baud, net_serial_irq;
extern int32_t net_serial_port, net_serial_fifo;
extern char net_modem_text[256];
/* 0x37fcc8: the number in the first machine's frame ("Netseed"). */
extern int32_t net_seed;
extern char net_cfg_no_com_text[], net_cfg_com_fmt[], net_cfg_settings_fmt[], net_cfg_modem_fmt[];
extern char net_env_netinfo[], net_key_c[], net_key_w[], net_key_s[];
extern char net_key_t[], net_key_p[], net_key_modem_port[], net_key_modem_irq[];
extern char net_key_modem_baud[], net_key_modem_type[], net_key_modem_dial[], net_cfg_no_memory_text[];
extern char net_cfg_checking_text[], net_cfg_missing_text[], net_cfg_different_fmt[], net_cfg_none_fmt[];
extern char net_cfg_same_fmt[], net_node_id_fmt[], net_hex_digit_fmt[], net_terminal_fmt[];
extern char net_waiting_players_fmt[], net_master_text[], net_seed_fmt[], net_dial_dot_text[];
extern char net_dial_cr_text[], net_dial_spinner_fmt[], net_dial_char_fmt[], net_dial_backslash_text[];
extern char net_dial_equals_text[], net_dial_newline_text[], net_dial_return_text[], net_dial_countdown_fmt[];
extern char net_com_id_each_fmt[], net_com_id_own_fmt[], net_same_id_text[], net_env_wormscfg[];
extern char net_no_network_text[], net_no_com_text[], net_com_installed_text[], net_version_text[];
extern char net_ipx_installed_text[], net_ipx_entry_fmt[], net_ipx_version_fmt[], net_no_ipx_text[];
extern char net_socket_fmt[], net_address_text[], net_address_colon_text[], net_no_players_text[];
extern char net_com_stats_fmt[], net_com_closed_text[], net_stats_fmt[], net_closed_text[];
/* 0x37efe0: over the serial port, the two machines' numbers, a byte each. */
extern uint32_t net_serial_numbers[2];
/* 0x17280c, 0x1727ec, 0x1727f0, 0x1727c4: counts that 0x13ed16 prints as O, R,
 * C and E, R and E also as percentages of C. 0x13cc00, which is not in C,
 * counts in 0x1727c4. */
extern int32_t net_overruns, net_resends, net_waits;
extern char net_exited_text[];
/* 0x37f9a8: a text printed as it stands when the game ends; its size is
 * inferred from what follows it. */
extern char net_exit_text[256];
/* 0x172810: set outside what 0x13efe5 does on the 10th screen of menu_screen.
 * 0x172814: how many more of that screen's calls it takes. 0x172818: the
 * machines whose keys and mouse 0x13f8b9 adds up, a bit each. */
extern int32_t net_input_free, net_screen_calls_left, net_input_machines;
/* 0x17281c: for each of 4 teams, the machine that takes it. */
extern int32_t net_team_machines[4];
/* 0x37efa0: for each machine, a bit for each team it chose. 0x37fcc4:
 * menu_teams_chosen_mask as 0x13efe5 last saw it. */
extern uint32_t net_machine_teams[16], net_teams_seen;
/* 0x1728dc: the characters a message may have. */
extern char net_talk_charset[53];
extern char net_talking_text[], net_received_text[];
/* 0x172915: how much of the message at 0x37fd0c has come. 0x172919 and
 * 0x17291d: the two of the sender's slots that 0x13f225 compares with this
 * machine's place. 0x172921: set while a message comes in. 0x172925: set
 * until the one that came is shown as the weapon's name again. */
extern int32_t net_msg_length, net_msg_to_slot, net_msg_from_slot, net_msg_receiving, net_msg_shown;
extern char net_msg_text[41];
/* 0x17292d: game_state.tick_count when the strip was last drawn. */
extern uint32_t net_strip_tick;
/* The message being typed. 0x17282c: how far it is (the cases of 0x13f3e3).
 * 0x172830: the line, the team's name and then up to column 40 what is typed;
 * 0x1728d4: where the next character goes. 0x1728d8: the team it is for, 4
 * for all. 0x37fc98: the bytes 0x1163e2 is given, one a call, 0x172911 how
 * many of them it has had. */
extern uint32_t net_talk_step;
extern char net_talk_line[41];
extern int32_t net_talk_cursor, net_talk_target, net_talk_sent;
extern uint8_t net_talk_bytes[44];
extern char net_talk_prompt[41];
extern char net_message_sent_text[], net_message_aborted_text[], net_frame_error_text[];
/* 0x172931: the first machine's number as 0x13fcba last took its frame.
 * 0x1727f4: the keys of that frame. */
extern int32_t net_frame_number_taken;
extern uint32_t net_remote_keys;

/* 0x13ded3: prints the settings. */
void net_print_settings(void)
{
    if (!net_config_file) {
        printf(net_cfg_no_com_text);
    } else {
        printf(net_cfg_com_fmt, net_config_file);
    }
    printf(net_cfg_settings_fmt, net_wait_seconds, net_socket, net_resend_ticks, net_option_p);
    if (net_serial) {
        printf(net_cfg_modem_fmt, net_serial_port, net_serial_irq, net_serial_baud, net_serial_fifo,
               net_modem_text);
    }
}

/* 0x13df69: takes the settings from NETINFO and prints them; 0 if there is no
 * such variable. */
int net_read_netinfo(void)
{
    char *value;
    int i;

    net_modem_text[0] = '\0';
    if (!getenv(net_env_netinfo)) {
        return 0;
    }
    net_config_file = net_info_get_value(getenv(net_env_netinfo), net_key_c);
    value = net_info_get_value(getenv(net_env_netinfo), net_key_w);
    if (value) {
        net_wait_seconds = strtol(value, 0, 10);
        free(value);
    }
    value = net_info_get_value(getenv(net_env_netinfo), net_key_s);
    if (value) {
        net_socket = strtol(value, 0, 16);
        free(value);
    }
    value = net_info_get_value(getenv(net_env_netinfo), net_key_t);
    if (value) {
        net_resend_ticks = strtol(value, 0, 10);
        free(value);
    }
    value = net_info_get_value(getenv(net_env_netinfo), net_key_p);
    if (value) {
        net_option_p = strtol(value, 0, 10);
        free(value);
    }
    value = net_info_get_value(getenv(net_env_netinfo), net_key_modem_port);
    if (value) {
        net_serial_port = strtol(value, 0, 16);
        free(value);
        net_serial = 1;
    }
    value = net_info_get_value(getenv(net_env_netinfo), net_key_modem_irq);
    if (value) {
        net_serial_irq = strtol(value, 0, 10);
        free(value);
        net_serial = 1;
    }
    value = net_info_get_value(getenv(net_env_netinfo), net_key_modem_baud);
    if (value) {
        net_serial_baud = strtol(value, 0, 10);
        free(value);
        net_serial = 1;
    }
    value = net_info_get_value(getenv(net_env_netinfo), net_key_modem_type);
    if (value) {
        net_serial_fifo = strtol(value, 0, 10);
        free(value);
        net_serial = 1;
    }
    value = net_info_get_value(getenv(net_env_netinfo), net_key_modem_dial);
    if (value) {
        i = 0;
        do {
            net_modem_text[i] = value[i];
            if (net_modem_text[i] >= 'a' && net_modem_text[i] <= 'z') {
                net_modem_text[i] -= 'a' - 'A';
            }
        } while (value[i++]);
        free(value);
        net_serial = 1;
    }
    net_print_settings();
    return 1;
}

/* 0x13e1ca: a check byte of the net configuration file: 0 when none is named
 * or there is no memory for it, 1 when it cannot be opened, else 2 or more. */
int net_config_checksum(void)
{
    uint8_t *data;
    int i, size, crc;

    crc = 0;
    if (net_config_file) {
        if (file_exists(net_config_file)) {
            size = file_length_or_exit(net_config_file);
            data = malloc(size);
            if (!data) {
                printf(net_cfg_no_memory_text);
                net_config_file = 0;
            } else {
                printf(net_cfg_checking_text);
                file_load(net_config_file, data);
                crc = 0;
                for (i = 0; i < size; i++) {
                    crc = ((crc & 1) ? (crc >> 1) | 0x80 : crc >> 1) ^ data[i];
                }
                free(data);
                if (crc < 2) {
                    crc += 2;
                }
            }
        } else {
            crc = 1;
        }
    } else {
        printf(net_cfg_missing_text);
    }
    return crc;
}

/* 0x13e283: compares the machines' check bytes (mouse_dy of their frames) and
 * drops the configuration file if one differs from machine 0's. */
void net_compare_config(void)
{
    int i;

    for (i = 1; i < net_machine_count; i++) {
        if (net_frames[i].mouse_dy != net_frames[0].mouse_dy) {
            net_config_file = 0;
            printf(net_cfg_different_fmt, net_frames[0].mouse_dy);
            return;
        }
    }
    if (!net_frames[0].mouse_dy) {
        printf(net_cfg_none_fmt, net_frames[0].mouse_dy);
    } else {
        printf(net_cfg_same_fmt, net_frames[0].mouse_dy);
    }
}

/* 0x13e2fd: prints a machine's address, a hex digit at a time, and its place
 * in the order. */
void net_print_machine(int machine)
{
    int i;

    printf(net_node_id_fmt, machine);
    for (i = 0; i < 10; i++) {
        printf(net_hex_digit_fmt, net_addresses[machine][i] >> 4);
        printf(net_hex_digit_fmt, net_addresses[machine][i] & 0xf);
    }
    printf(net_terminal_fmt, net_machine_places[machine]);
}

/* 0x13e372: sends and takes frames with the keys 0xd72b524d until -W's seconds
 * are over. Each carries a random number in number, the seconds left in
 * mouse_dx and the configuration file's check byte in mouse_dy; the least
 * seconds heard are taken, and a key pressed leaves 1. Then orders the
 * machines, takes the first one's number as the seed and compares the check
 * bytes. */
void net_ipx_find_machines(void)
{
    int last_seconds;
    int seconds;
    int send;
    int i;
    int players;
    uint32_t second;
    int last_players;

    last_seconds = last_players = -1;
    net_clear_frames();
    net_frames[0].keys = 0xd72b524d;
    net_frames[0].mouse_dy = net_config_checksum();
    net_frames[0].number = net_time_hundredths() * 0xb731137b;
    input_timer_ticks = 0;
    second = input_timer_ticks;
    net_machine_count = 1;
    seconds = net_wait_seconds;
    send = input_timer_ticks + 10;
    while (seconds > 0) {
        if (send <= input_timer_ticks) {
            net_frames[0].mouse_dx = seconds;
            if (net_serial) {
                net_serial_send_frame(&net_frames[0]);
            } else {
                net_ipx_send_frame(-1, net_frames[0]);
            }
            send = input_timer_ticks + 10;
        }
        while (second <= input_timer_ticks) {
            seconds--;
            second += 50;
        }
        players = net_ipx_poll_search();
        for (i = 1; i < net_machine_count; i++) {
            if (net_frames[i].mouse_dx < seconds) {
                second = input_timer_ticks + 50;
                seconds = net_frames[i].mouse_dx;
            }
        }
        if (seconds > 1 && kbhit()) {
            while (kbhit()) {
                getch();
            }
            seconds = 1;
            second = input_timer_ticks + 50;
        }
        if (seconds < 0) {
            seconds = 0;
        }
        if (seconds != last_seconds || players != last_players) {
            printf(net_waiting_players_fmt, net_machine_count, seconds);
        }
        last_players = players;
        last_seconds = seconds;
        fflush(stdout);
    }
    net_sort_machines();
    printf(net_text_newline);
    for (i = 0; i < net_machine_count; i++) {
        net_print_machine(i);
    }
    printf(net_master_text);
    net_print_machine(net_first_machine);
    net_seed = net_frames[net_first_machine].number;
    printf(net_seed_fmt, net_seed);
    net_compare_config();
    net_clear_frames();
}

/* 0x13e555: sends -M_D's text, if any, by the serial port, printing it, then
 * waits for the ring to send to empty. A backslash starts a command: '.'
 * prints a message; '0' turns a spinner until a key is pressed and prints what
 * has come in; '1' to '9' wait that many seconds, or until a key, and print
 * what has come in; '\\', 'E', 'N' and 'R' send a backslash, '=', a line feed
 * and a carriage return. */
void net_modem_dial(void)
{
    int i, c, until, received;

    if (!net_modem_text[0]) {
        return;
    }
    while (kbhit()) {
        getch();
    }
    i = 0;
    while (net_modem_text[i]) {
        c = net_modem_text[i++];
        if (c == '\\') {
            if (net_modem_text[i]) {
                c = net_modem_text[i++];
                if (c == '.') {
                    printf(net_dial_dot_text);
                }
                if (c == '0') {
                    while (net_tx_head != net_tx_tail) {
                    }
                    printf(net_dial_cr_text);
                    while (!kbhit()) {
                        switch (c) {
                        case '|':
                            c = '/';
                            break;
                        case '/':
                            c = '-';
                            break;
                        case '-':
                            c = '\\';
                            break;
                        default:
                            c = '|';
                            break;
                        }
                        printf(net_dial_spinner_fmt, c);
                        fflush(stdout);
                    }
                    while ((c = net_serial_get_byte()) >= 0) {
                        printf(net_dial_char_fmt, c);
                    }
                    while (kbhit()) {
                        getch();
                    }
                }
                if (c == '\\') {
                    net_serial_put_byte('\\');
                    printf(net_dial_backslash_text);
                }
                if (c == 'E') {
                    net_serial_put_byte('=');
                    printf(net_dial_equals_text);
                }
                if (c == 'N') {
                    net_serial_put_byte('\n');
                    printf(net_dial_newline_text);
                }
                if (c == 'R') {
                    net_serial_put_byte('\r');
                    printf(net_dial_return_text);
                }
                if (c >= '1' && c <= '9') {
                    while (net_tx_head != net_tx_tail) {
                    }
                    c = (c - '0') * 50;
                    printf(net_dial_cr_text);
                    until = input_timer_ticks + c;
                    while (until > input_timer_ticks) {
                        if (kbhit()) {
                            until = input_timer_ticks;
                        }
                        printf(net_dial_countdown_fmt, (until - input_timer_ticks) / 50);
                        fflush(stdout);
                    }
                    while ((received = net_serial_get_byte()) >= 0) {
                        printf(net_dial_char_fmt, received);
                    }
                    while (kbhit()) {
                        getch();
                    }
                }
            }
        } else {
            net_serial_put_byte(c);
            printf(net_dial_char_fmt, c);
        }
    }
    while (net_tx_head != net_tx_tail) {
    }
    printf(net_text_newline);
}

/* 0x13e7b1: 0x13e372's wait over the serial port, with one other machine. Each
 * takes a number of a byte, again if the other's frame has the same one; the
 * higher comes first, and the seed is made from both frames' numbers. players,
 * which the count printed is redrawn for, is set only when a frame with
 * another number comes: until then the original compares what EDI holds. */
void net_serial_find_machine(void)
{
    int send;
    int last_players;
    int i;
    int last_seconds;
    int seconds;
    uint32_t second;
    int players;

    last_seconds = last_players = -1;
    while (kbhit()) {
        getch();
    }
    net_clear_frames();
    net_frames[0].keys = 0xd72b524d;
    net_frames[0].mouse_dy = net_config_checksum();
    net_frames[0].number = net_serial_numbers[0] =
        (net_time_hundredths() * 0xb731137b) & 0xff;
    input_timer_ticks = 0;
    second = input_timer_ticks;
    net_machine_count = 1;
    seconds = net_wait_seconds;
    send = input_timer_ticks + 10;
    while (seconds > 0) {
        if (send <= input_timer_ticks) {
            net_frames[0].mouse_dx = seconds;
            net_serial_send_frame(&net_frames[0]);
            send = input_timer_ticks + 5;
        }
        while (second <= input_timer_ticks) {
            seconds--;
            second += 50;
        }
        if (net_serial_poll_search()) {
            if (net_serial_numbers[0] != net_frames[1].number) {
                net_machine_count = 2;
                players = 2;
                net_serial_numbers[1] = net_frames[1].number & 0xff;
            } else {
                net_frames[0].number = net_serial_numbers[0] =
                    (net_time_hundredths() * 0xb731137b) & 0xff;
            }
        }
        for (i = 1; i < net_machine_count; i++) {
            if (net_frames[i].mouse_dx < seconds) {
                second = input_timer_ticks + 50;
                seconds = net_frames[i].mouse_dx;
            }
        }
        if (seconds > 1 && kbhit()) {
            while (kbhit()) {
                getch();
            }
            seconds = 1;
            second = input_timer_ticks + 50;
        }
        if (seconds < 0) {
            seconds = 0;
        }
        if (seconds != last_seconds || players != last_players) {
            printf(net_waiting_players_fmt, net_machine_count, seconds);
        }
        last_players = players;
        last_seconds = seconds;
        fflush(stdout);
    }
    if (net_serial_numbers[0] > net_serial_numbers[1]) {
        net_machine_order[0] = 0;
        net_machine_order[1] = 1;
        net_machine_places[0] = 0;
        net_machine_places[1] = 1;
    } else {
        net_machine_order[0] = 1;
        net_machine_order[1] = 0;
        net_machine_places[0] = 1;
        net_machine_places[1] = 0;
    }
    net_first_machine = net_machine_order[0];
    net_machine0_first = net_first_machine == 0;
    printf(net_text_newline);
    for (i = 0; i < net_machine_count; i++) {
        printf(net_com_id_each_fmt, i, net_serial_numbers[i]);
    }
    printf(net_master_text);
    printf(net_com_id_own_fmt, net_first_machine, net_serial_numbers[net_first_machine]);
    net_seed = net_frames[0].number * net_frames[1].number * 0xb731137b;
    printf(net_seed_fmt, net_seed);
    net_compare_config();
    if (net_serial_numbers[0] == net_serial_numbers[1]) {
        printf(net_same_id_text);
        net_machine_count = 1;
    }
    net_clear_frames();
}

/* 0x13ea65: starts the network game, over the serial port if NETINFO has a
 * setting of it, else over IPX. 0x1727f8 is left set while it is open. With
 * machines found, the file of settings becomes the net configuration file. */
void net_start(void)
{
    dpmiregs_t real;
    const uint8_t *version;
    int i;

    net_game = 0;
    net_serial = 0;
    file_settings_path = getenv(net_env_wormscfg);
    if (!net_read_netinfo()) {
        printf(net_no_network_text);
        return;
    }
    net_game = 1;
    net_machine0_first = 0;
    if (net_serial) {
        if (net_serial_open(net_serial_port, 8, 1, 0x4e4f4e45, net_serial_baud, 0x1c2000,
                       net_serial_irq, net_serial_fifo)) {
            printf(net_no_com_text);
            net_serial = 0;
            net_game = 0;
            return;
        }
        gfx_set_bios_mode(3);
        printf(net_com_installed_text);
        printf(net_version_text);
        net_modem_dial();
        net_serial_find_machine();
    } else {
        gfx_set_bios_mode(3);
        printf(net_version_text);
        memset(&real, 0, sizeof real);
        real.eax = 0x7a00;
        dpmi_real_int(0x2f, &real);
        if (!((real.eax & 0xff) == 0xff)) {
            printf(net_no_ipx_text);
            net_game = 0;
            return;
        }
        printf(net_ipx_installed_text);
        printf(net_ipx_entry_fmt, (real.es << 4) + real.edi);
        version = (const uint8_t *)((real.es << 4) + real.ebx);
        printf(net_ipx_version_fmt, version[0], version[1]);
        net_ipx_open_socket();
        net_ipx_get_address();
        printf(net_socket_fmt, net_socket);
        printf(net_address_text);
        for (i = 0; i < 4; i++) {
            printf(net_hex_digit_fmt, (net_addresses[0][i] >> 4) & 0xf);
            printf(net_hex_digit_fmt, net_addresses[0][i] & 0xf);
        }
        printf(net_address_colon_text);
        for (i = 4; i < 10; i++) {
            printf(net_hex_digit_fmt, (net_addresses[0][i] >> 4) & 0xf);
            printf(net_hex_digit_fmt, net_addresses[0][i] & 0xf);
        }
        printf(net_text_newline);
        net_ipx_alloc_buffers();
        net_ipx_find_machines();
    }
    input_timer_ticks = 0;
    net_frames[0].number = game_state.tick_count = input_timer_ticks;
    if (net_machine_count > 1) {
        file_settings_path = net_config_file;
    } else {
        printf(net_no_players_text);
        net_stop();
    }
}

/* 0x13ed16: ends the network game, if one is open, and prints its counts. */
void net_stop(void)
{
    if (net_game) {
        if (net_serial) {
            net_serial_close();
            if (net_waits) {
                printf(net_com_stats_fmt, net_overruns, net_resends, net_waits,
                       net_resends * 100 / net_waits, net_bad_checksums,
                       net_bad_checksums * 100 / net_waits);
            }
            printf(net_com_closed_text);
        } else {
            net_ipx_close_socket();
            net_ipx_free_buffers();
            if (net_waits) {
                printf(net_stats_fmt, net_overruns, net_resends, net_waits,
                       net_resends * 100 / net_waits);
            }
            printf(net_closed_text);
        }
    }
    net_game = 0;
}

/* 0x13ee11: takes what has come and returns the least number in the others'
 * frames. */
uint32_t net_least_frame_number(void)
{
    uint32_t i, least;

    least = 0xffffffff;
    if (net_serial) {
        net_serial_poll_frames();
    } else {
        net_ipx_poll_frames();
    }
    for (i = 1; i < net_machine_count; i++) {
        if (least > net_frames[i].number) {
            least = net_frames[i].number;
        }
    }
    return least;
}

/* 0x13ee5d: with the keys at 0x342d10 and 0x342ceb (Alt and R) down, leaves
 * the game. It runs on into 0x13ee81, and returns through 0x13ee11's end. */
void net_check_abort_keys(void)
{
    if (input_keys_held[0x38] && input_keys_held[0x13]) {
        sprintf(net_exit_text, net_exited_text);
        game_abort_exit();
    }
}

/* 0x13ee81: shuts the game down, prints the text at 0x37f9a8 and exits. */
void game_abort_exit(void)
{
    gfx_set_bios_mode(3);
    input_remove_keyboard();
    input_remove_timer();
    snd_shutdown();
    cd_fade_volume(cd_get_volume(), 0);
    cd_stop();
    net_stop();
    printf(net_exit_text);
    exit(1);
}

/* 0x13eeca: on the first machine, waits until every other's number has reached
 * its own, sending its frame again every -T ticks. The tick count is set back
 * if more than 50 have passed. */
void net_wait_for_others(void)
{
    uint32_t send, start;

    if (!net_machine0_first) {
        return;
    }
    send = input_timer_ticks + net_resend_ticks;
    start = input_timer_ticks;
    while (net_least_frame_number() < net_frames[0].number) {
        net_wait_start(0, 0x3f, 0);
        if (send <= input_timer_ticks) {
            if (net_serial) {
                net_serial_send_frame(&net_frames[0]);
            } else {
                net_ipx_send_frame(-1, net_frames[0]);
            }
            net_resends++;
            send = input_timer_ticks + net_resend_ticks;
        }
        net_check_abort_keys();
    }
    net_wait_end();
    if (start + 50 < input_timer_ticks) {
        input_timer_ticks = start;
    }
    net_waits++;
}

/* 0x13ef86: sets one of the four nibbles of a machine's team_slots. */
void net_set_team_slot(int machine, int slot, int team)
{
    net_frames[machine].team_slots =
        (net_frames[machine].team_slots & ~(0xf << (slot * 4)))
        | ((team & 0xf) << (slot * 4));
}

/* 0x13efc4: reads one. */
int net_get_team_slot(int machine, int slot)
{
    return (net_frames[machine].team_slots >> (slot * 4)) & 0xf;
}

/* 0x13efe5: on the first machine, sets 0x172818. On the 10th screen, for
 * 0x172814 calls it also notes which machine chose each team (a bit of
 * menu_teams_chosen_mask), and gives the machines' places for the first four chosen in
 * machine 0's team_slots. The second test of menu_screen is the original's. With
 * more than 4 bits set in menu_teams_chosen_mask, the original writes past the four of
 * 0x17281c, as this does. The last loop counts in team. */
void net_assign_teams(void)
{
    uint32_t changed;
    int i;
    int team;
    int chosen;

    if (!net_machine0_first) {
        return;
    }
    net_input_machines = 0xffffffff;
    if (!menu_overlay_open && !demo_running) {
        if (match_preview_ticks) {
            net_input_machines = (1 << net_team_machines[0]) | (1 << net_team_machines[1])
                | (1 << net_team_machines[2]) | (1 << net_team_machines[3]);
        } else {
            net_input_machines = 1 << net_team_machines[game_state.current_worm / 4];
        }
        net_input_free = 1;
        if (!net_option_p) {
            net_input_machines = 0xffffffff;
        }
    } else if (!menu_overlay_open || menu_screen != 10) {
        net_input_free = 1;
    } else if (net_screen_calls_left) {
        net_screen_calls_left--;
        if (net_input_free && menu_screen == 10) {
            for (i = 0; i < net_machine_count; i++) {
                net_machine_teams[i] = 0;
            }
            net_teams_seen = 0;
        }
        changed = net_teams_seen ^ menu_teams_chosen_mask;
        if (changed) {
            if (changed & menu_teams_chosen_mask) {
                net_machine_teams[net_screen_calls_left] |= changed;
            } else {
                changed = ~changed;
                for (i = 0; i < net_machine_count; i++) {
                    net_machine_teams[i] &= changed;
                }
            }
        }
        net_teams_seen = menu_teams_chosen_mask;
        for (i = 0; i < 4;) {
            net_team_machines[i++] = 31;
        }
        chosen = 0;
        team = 0;
        while (team < 16) {
            if ((1 << team) & menu_teams_chosen_mask) {
                for (i = 0; i < net_machine_count; i++) {
                    if (net_machine_teams[i] & (1 << team)) {
                        net_team_machines[chosen] = i;
                    }
                }
                chosen++;
            }
            team++;
        }
        for (team = 0; team < 4; team++) {
            net_set_team_slot(0, team, net_machine_places[net_team_machines[team]]);
        }
        net_input_free = 0;
    }
}

/* 0x13f201: whether a message may have this character. */
int msg_char_allowed(char c)
{
    unsigned int i;

    if (c) {
        for (i = 0; i < sizeof net_talk_charset; i++) {
            if (c == net_talk_charset[i]) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x13f225: takes what 0x11634e returns into the message. A byte from 0xf0 on
 * starts one and names a slot; up to 40 characters follow, with bit 7 set, and
 * one of 0x80 to 0x84 names a second slot and fills the rest with spaces. The
 * message is shown if either slot holds this machine's place, or the first is
 * 4. */
void msg_net_receive(void)
{
    uint8_t c;
    const char *text;

    if (menu_overlay_open || match_preview_ticks) {
        return;
    }
    c = input_get_key();
    if (c & 0x80) {
        if ((c & 0xf0) == 0xf0) {
            net_msg_length = 0;
            net_msg_to_slot = c & 0xf;
            net_msg_receiving = 1;
        } else if (net_msg_receiving) {
            if ((c & 0x7f) < 5) {
                net_msg_from_slot = c & 3;
                while (net_msg_length < 40) {
                    net_msg_text[net_msg_length++] = ' ';
                }
            }
            if (net_msg_length < 40) {
                net_msg_text[net_msg_length++] = c & 0x7f;
            } else {
                net_msg_text[39] = ' ';
                net_msg_text[40] = '\0';
                if (net_get_team_slot(net_first_machine, net_msg_from_slot) == net_machine_places[0]) {
                    text = net_received_text;
                } else if (net_msg_to_slot == 4) {
                    text = net_msg_text;
                } else if (net_get_team_slot(net_first_machine, net_msg_to_slot)
                           == net_machine_places[0]) {
                    text = net_msg_text;
                } else {
                    text = net_talking_text;
                }
                msg_show(text);
                net_msg_shown = 1;
                net_msg_receiving = 0;
            }
        }
    }
    if (net_msg_shown && msg_state == 2) {
        msg_queue(game_state.weapon_line, 0, -1);
        net_msg_shown = 0;
    }
}

/* 0x13f38f: draws 40 characters into the strip and shows it from its start. */
void msg_strip_draw(const char *text)
{
    int i;
    int c;

    for (i = 0; i < 40; i++) {
        c = (uint8_t)text[i];
        if (c == 0)
            c = ' ';
        gfx_copy_glyph8(gfx_font8 + (c - 32) * 8, net_talk_strip + 0x1900 + i * 8);
    }
    net_strip_shown = net_talk_strip;
    net_strip_tick = game_state.tick_count;
}

/* 0x13f3e3: scrolls the strip, a row a tick, up to where the text is, and runs
 * the message being typed: T when it is this machine's turn, the team it is
 * for (1 to 4, or A for all), the text, Enter to send and Esc to give up. i
 * and n each also count loops, three of each: the bytes need that sharing. */
void msg_net_compose(void)
{
    int i;
    int n;
    uint8_t *shown;

    if (net_strip_shown && net_strip_shown != net_talk_strip + 0x1900) {
        i = game_state.tick_count - net_strip_tick;
        net_strip_tick = game_state.tick_count;
        if (net_strip_shown < net_talk_strip + 0x1900) {
            net_strip_shown += i * 640;
        }
        if (net_strip_shown > net_talk_strip + 0x1900) {
            net_strip_shown = net_talk_strip + 0x1900;
        }
    }
    if (menu_overlay_open || match_preview_ticks || !game_state.turn_ticks_left
        || !game_state.turn_actions_left) {
        net_strip_shown = 0;
        net_talk_step = 0;
        return;
    }
    switch (net_talk_step) {
    case 0:
        if (net_get_team_slot(net_first_machine, (game_state.current_worm / 4) & 3)
                == net_machine_places[0]
            && input_keys[0x14]) {
            for (n = 0; n < 0x3200; n += 4) {
                *(uint32_t *)&net_talk_strip[n] = 0x80808080;
            }
            net_talk_step = 10;
        }
        break;
    case 10:
        net_talk_prompt[22] = menu_teams_chosen + '0';
        msg_strip_draw(net_talk_prompt);
        net_talk_step = 20;
        break;
    case 20:
        if (input_keys[1]) {
            net_talk_step = 70;
        } else {
            for (i = 0; i < menu_teams_chosen; i++) {
                if (net_get_team_slot(net_first_machine, i) != net_machine_places[0]
                    && input_keys[2 + i]) {
                    net_talk_target = i;
                    net_talk_step = 30;
                }
            }
            if (input_keys[0x1e]) {
                net_talk_target = 4;
                net_talk_step = 30;
            }
        }
        break;
    case 30:
        net_talk_cursor = 9;
        for (n = 9; n < 40; n++) {
            net_talk_line[n] = ' ';
        }
        if (net_talk_target < 4) {
            for (i = 0; i < 8; i++) {
                net_talk_line[i] = team_names[net_talk_target * 16 + i];
            }
        } else {
            net_talk_line[0] = 'A';
            net_talk_line[1] = 'L';
            net_talk_line[2] = 'L';
            net_talk_line[3] = ' ';
            net_talk_line[4] = ' ';
            net_talk_line[5] = ' ';
            net_talk_line[6] = ' ';
            net_talk_line[7] = ' ';
        }
        msg_strip_draw(net_talk_line);
        net_talk_step = 40;
        break;
    case 40:
        net_talk_line[net_talk_cursor] = ' ';
        n = input_get_kbd_key();
        if (input_keys[0x2a] || input_keys[0x36]) {
            switch (n) {
            case ';':
                n = ':';
                break;
            case '1':
                n = '!';
                break;
            case '5':
                n = '%';
                break;
            case '8':
                n = '*';
                break;
            case '9':
                n = '(';
                break;
            case '0':
                n = ')';
                break;
            }
        }
        if (msg_char_allowed(n) && net_talk_cursor < 39) {
            net_talk_line[net_talk_cursor++] = n;
        }
        if (n == '\b' && net_talk_cursor > 9) {
            net_talk_line[--net_talk_cursor] = ' ';
        }
        if (n == '\n') {
            net_talk_step = 60;
        }
        if (n == 1 || input_keys[1]) {
            net_talk_step = 70;
        }
        if (input_timer_ticks & 0x10) {
            net_talk_line[net_talk_cursor] = '.';
        }
        shown = net_strip_shown;
        msg_strip_draw(net_talk_line);
        net_strip_shown = shown;
        break;
    case 60:
        if (!net_keys_pack()) {
            net_talk_line[net_talk_cursor] = ' ';
            for (n = 0; n < 8; n++) {
                net_talk_bytes[2 + n] =
                    team_names[game_state.current_worm / 4 * 16 + n] | 0x80;
            }
            for (i = 8; i < 40; i++) {
                net_talk_bytes[2 + i] = net_talk_line[i] | 0x80;
            }
            net_talk_bytes[0] = net_talk_bytes[1] = net_talk_target | 0xf0;
            net_talk_bytes[41] = net_talk_bytes[42] = net_talk_bytes[43] =
                (game_state.current_worm / 4) | 0x80;
            net_talk_sent = 0;
            msg_strip_draw(net_message_sent_text);
            net_talk_step = 80;
        }
        break;
    case 70:
        if (!net_keys_pack()) {
            msg_strip_draw(net_message_aborted_text);
            net_talk_step = 80;
        }
        break;
    case 80:
        if (net_strip_tick + 50 <= game_state.tick_count) {
            net_talk_step = 0;
        }
        break;
    default:
        net_talk_step = 0;
        break;
    }
    if (net_talk_step) {
        input_clear_keys();
    } else {
        if (net_talk_sent < 44) {
            input_put_kbd_key(net_talk_bytes[net_talk_sent++]);
        }
        net_strip_shown = 0;
    }
}

/* 0x13f8b9: a tick of the network game. With none open it only hands the keys
 * queued on. The first machine waits for the others, adds up the keys and the
 * mouse's movement of those 0x172818 has a bit for, and sends the sum in its
 * frame, with one key typed; bit 29 or 30 of a machine's keys (those that set
 * input_mouse_left and input_mouse_right) has 0x13efe5 take more calls. The others send
 * theirs to it until its next frame comes. */
void net_tick(void)
{
    int dy;
    uint32_t time;
    int dx;
    int key;
    uint32_t send;
    uint32_t keys;
    uint32_t i;

    dx = input_mouse_x - input_mouse_prev_x;
    dy = input_mouse_y - input_mouse_prev_y;
    if (!net_game) {
        while ((keys = input_get_kbd_key()) != 0) {
            input_put_key(keys);
        }
        return;
    }
    if (game_state.tick_count > net_frames[net_first_machine].number) {
        sprintf(net_exit_text, net_frame_error_text);
        game_abort_exit();
    }
    net_assign_teams();
    msg_net_compose();
    if (net_serial) {
        net_serial_poll_frames();
    } else {
        net_ipx_poll_frames();
    }
    keys = net_keys_pack();
    if (net_machine0_first) {
        net_wait_for_others();
        while (game_state.tick_count == input_timer_ticks) {
            if (net_serial) {
                net_serial_poll_frames();
            } else {
                net_ipx_poll_frames();
            }
        }
        if (!(net_input_machines & 1)) {
            dy = dx = keys = 0;
        }
        net_screen_calls_left = (keys & 0x60000000) != 0;
        for (i = 1; i < net_machine_count; i++) {
            input_put_kbd_key(net_frames[i].queued_key);
            if (net_input_machines & (1 << i)) {
                keys |= net_frames[i].keys;
                dx += net_frames[i].mouse_dx;
                dy += net_frames[i].mouse_dy;
            }
            net_frames[i].mouse_dx = 0;
            net_frames[i].mouse_dy = 0;
            net_frames[i].queued_key = 0;
            if (net_frames[i].keys & 0x60000000) {
                net_screen_calls_left = i + 1;
            }
        }
        if (net_talk_step == 40) {
            key = 0;
        } else {
            key = input_get_kbd_key();
        }
        if (dx > 127) {
            dx = 127;
        }
        if (dx < -128) {
            dx = -128;
        }
        if (dy > 127) {
            dy = 127;
        }
        if (dy < -128) {
            dy = -128;
        }
        time = input_timer_ticks;
        if (time > net_frames[0].number + 255) {
            time = net_frames[0].number + 255;
            input_timer_ticks = time;
            net_overruns++;
        }
        net_frames[0].number = time;
        net_frames[0].mouse_dx = dx;
        net_frames[0].mouse_dy = dy;
        net_frames[0].queued_key = key;
        net_frames[0].keys = keys;
        if (net_serial) {
            net_serial_send_frame(&net_frames[0]);
        } else {
            net_ipx_send_frame(-1, net_frames[0]);
        }
    } else {
        send = input_timer_ticks + net_resend_ticks;
        while (game_state.tick_count == net_frames[net_first_machine].number) {
            net_wait_start(0x3f, 0, 0);
            if (send <= input_timer_ticks) {
                if (net_serial) {
                    net_serial_send_frame(&net_frames[0]);
                } else {
                    net_ipx_send_frame(net_first_machine, net_frames[0]);
                }
                net_resends++;
                send = input_timer_ticks + net_resend_ticks;
            }
            net_check_abort_keys();
            if (net_serial) {
                net_serial_poll_frames();
            } else {
                net_ipx_poll_frames();
            }
        }
        net_waits++;
        net_wait_end();
        if (dx > 127) {
            dx = 127;
        }
        if (dx < -128) {
            dx = -128;
        }
        if (dy > 127) {
            dy = 127;
        }
        if (dy < -128) {
            dy = -128;
        }
        input_timer_ticks = net_frames[0].number = net_frames[net_first_machine].number;
        if (net_talk_step == 40) {
            net_frames[0].queued_key = 0;
        } else {
            net_frames[0].queued_key = input_get_kbd_key();
        }
        net_frames[0].keys = keys;
        net_frames[0].mouse_dx = dx;
        net_frames[0].mouse_dy = dy;
        if (net_serial) {
            net_serial_send_frame(&net_frames[0]);
        } else {
            net_ipx_send_frame(net_first_machine, net_frames[0]);
        }
    }
}

/* 0x13fcba: with a network game open, takes the first machine's frame once its
 * number is due: its keys, its key typed and its mouse's movement. Both of the
 * mouse's positions are set from input_mouse_prev_x, as the original sets them. The
 * test of the tick against 0x172931 is signed. */
void net_apply_frame(void)
{
    int dx, dy;

    dx = 0;
    dy = 0;
    if (net_game) {
        if ((int32_t)game_state.tick_count >= net_frame_number_taken) {
            net_frame_number_taken = net_frames[net_first_machine].number;
            net_remote_keys = net_frames[net_first_machine].keys;
            input_put_key(net_frames[net_first_machine].queued_key);
            dx = net_frames[net_first_machine].mouse_dx;
            dy = net_frames[net_first_machine].mouse_dy;
        }
        input_clear_keys();
        net_keys_unpack(net_remote_keys);
        input_mouse_x = input_mouse_prev_x + dx;
        input_mouse_y = input_mouse_prev_x + dy;
        msg_net_receive();
    }
}

/* 0x13fd6a: the network game's seed if one is open, else value. */
int net_seed_or(int value)
{
    if (net_game) {
        value = net_seed;
    }
    return value;
}
