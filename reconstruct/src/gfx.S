/* WRMS.EXE (Worms, Team17, 1995), hand-written assembly, 0x1402cc-0x14a28a:
 * the screen composers, copies, sprite and glyph blits. GNU as, Intel syntax,
 * linked at the address of the first routine; tools/bytematch.py compares each
 * global label with the original from its address to the next label.
 *
 * Targets of stores into code and the early exits are named; every other
 * branch target is a numeric local label (1f, 2b). Where gas has two encodings of an
 * instruction, {load}, {disp32} and {disp8} select the original's, and three
 * instructions are written as bytes: an address-size prefix on lea (0x14030a),
 * a cs-prefixed mov eax, eax (filler) and an add with a 32-bit immediate.
 * The routines at 0x1402cc and 0x142cf0 store into their own instructions;
 * the stores name the instruction as label+2, the displacement.
 * Stack parameters and locals are the .equ names, prefixed by their routine; the
 * other routines take their parameters in registers, named in their comments.
 * Three pieces, 0x146e20, 0x1474d9 and 0x147555, lie inside the span of the routine
 * before them in the code map and nothing refers to them.
 */
	.intel_syntax noprefix
	.equ three_layer0, 0x8
	.equ three_layer1, 0xc
	.equ three_layer2, 0x10
	.equ three_dst, 0x14
	.equ three_pitch0, 0x18
	.equ three_pitch1, 0x1c
	.equ three_pitch2, 0x20
	.equ three_dst_pitch, 0x24
	.equ three_rows, 0x28
	.equ three_x0, 0x2c
	.equ three_x1, 0x30
	.equ three_x2, 0x34
	.equ scaled_layer0, 0x8
	.equ scaled_layer1, 0xc
	.equ scaled_layer2, 0x10
	.equ scaled_dst, 0x14
	.equ scaled_pitch0, 0x18
	.equ scaled_pitch1, 0x1c
	.equ scaled_pitch2, 0x20
	.equ scaled_dst_pitch, 0x24
	.equ scaled_rows, 0x28
	.equ scaled_zoom, 0x2c
	.equ scaled_x0, 0x30
	.equ scaled_x1, 0x34
	.equ scaled_x2, 0x38
	.equ scaled_row_phase, -0x4
	.equ rows_planar_count, -0x4
	.equ rect_rows, -0x4
	.equ rect_width, -0x8
	.equ rect_dst_skip, -0x10
	.equ rect_src_skip, -0xc
	.equ rect_dst_back, -0x18
	.equ rect_src_back, -0x14
	.equ sprite_src, 0x8
	.equ sprite_dst, 0xc
	.equ sprite_width, 0x10
	.equ sprite_height, 0x14
	.equ sprite_zoom, 0x18
	.equ sprite_columns, -0x4
	.equ sprite_rows_to_skip, -0x8
	.equ sprite_dst_skip, -0xc
	.equ sprite_step_fraction, -0x10
	.equ sprite_step_whole, -0x14
	.text

/* 0x1402cc: Composes three layers into dst, layer0 in front: a byte with its top bit set
 * shows the layer behind. cdecl, as in view.c. A layer whose pitch is not 960 wraps. */
.globl gfx_compose_three_layers
gfx_compose_three_layers:
	push ebp
	{load} mov ebp, esp
	pushad
	cmp dword ptr [ebp + three_rows], 0
	jle three_done
	cmp dword ptr [ebp + three_pitch0], 0x3c0
	je 1f
	sub dword ptr [ebp + three_pitch0], 4
1:
	cmp dword ptr [ebp + three_pitch1], 0x3c0
	je 1f
	sub dword ptr [ebp + three_pitch1], 4
1:
	cmp dword ptr [ebp + three_pitch2], 0x3c0
	je 1f
	sub dword ptr [ebp + three_pitch2], 4
1:
	/* Each 0x84-byte group of the body below, ending at its store, takes its
	 * three source offsets and its destination offset as displacements, stored
	 * into the code here. A source offset wraps at its layer's pitch. */
	mov ebx, dword ptr [ebp + three_x0]
	mov ecx, dword ptr [ebp + three_x1]
	mov edx, dword ptr [ebp + three_x2]
	.byte 0x67,0x8d,0x3e,0x98,0x03	/* lea edi, [0x398] */
	{load} xor eax, eax
	{load} xor edi, edi
1:
	mov dword ptr [edi + three_layer0_load+2], ebx
	add ebx, 4
	cmp ebx, dword ptr [ebp + three_pitch0]
	jle 2f
	sub ebx, dword ptr [ebp + three_pitch0]
2:
	mov dword ptr [edi + three_layer1_load+2], ecx
	add ecx, 4
	cmp ecx, dword ptr [ebp + three_pitch1]
	jle 2f
	sub ecx, dword ptr [ebp + three_pitch1]
2:
	mov dword ptr [edi + three_layer2_load+2], edx
	add edx, 4
	cmp edx, dword ptr [ebp + three_pitch2]
	jle 2f
	sub edx, dword ptr [ebp + three_pitch2]
2:
	mov dword ptr [edi + three_store+2], eax
	add edi, 0x84
	add eax, 4
	cmp eax, 0x140
	jne 1b
	cmp dword ptr [ebp + three_pitch0], 0x3c0
	je 1f
	add dword ptr [ebp + three_pitch0], 4
1:
	cmp dword ptr [ebp + three_pitch1], 0x3c0
	je 1f
	add dword ptr [ebp + three_pitch1], 4
1:
	cmp dword ptr [ebp + three_pitch2], 0x3c0
	je 1f
	add dword ptr [ebp + three_pitch2], 4
1:
	mov ecx, dword ptr [ebp + three_layer0]
	mov ebx, dword ptr [ebp + three_layer1]
	mov esi, dword ptr [ebp + three_layer2]
	mov edi, dword ptr [ebp + three_dst]
	/* jumps to the next instruction: the prefetch queue still holds the code before the stores */
	jmp 1f
1:
	jmp 1f
1:
	jmp three_layer0_load
	.byte 0x2e,0x8b,0xc0	/* mov eax, eax */
three_layer0_load:
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je three_store
	{load} mov edx, eax
three_layer1_load:
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je three_store
	{load} mov edx, eax
three_layer2_load:
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je three_store
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
three_store:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
2:
	test eax, 0x80808080
	je 3f
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 1f
	{load} mov ah, dh
1:
	rol eax, 0x10
3:
	mov dword ptr [edi + 0x7fffffff], eax
	add ecx, dword ptr [ebp + three_pitch0]
	add ebx, dword ptr [ebp + three_pitch1]
	add esi, dword ptr [ebp + three_pitch2]
	add edi, dword ptr [ebp + three_dst_pitch]
	dec dword ptr [ebp + three_rows]
	jne three_layer0_load
three_done:
	popad
	leave
	ret

/* 0x142cf0: As 0x1402cc, scaled: zoom is 16.16, 65536 to one. cdecl, as in view.c. */
.globl gfx_compose_layers_scaled
gfx_compose_layers_scaled:
	push ebp
	{load} mov ebp, esp
	add esp, -4
	pushad
	cmp dword ptr [ebp + scaled_pitch0], 0x3c0
	je 1f
	sub dword ptr [ebp + scaled_pitch0], 4
1:
	cmp dword ptr [ebp + scaled_pitch1], 0x3c0
	je 1f
	sub dword ptr [ebp + scaled_pitch1], 4
1:
	cmp dword ptr [ebp + scaled_pitch2], 0x3c0
	je 1f
	sub dword ptr [ebp + scaled_pitch2], 4
1:
	{load} xor eax, eax
	{load} xor ebx, ebx
	{load} xor ecx, ecx
	{load} xor edx, edx
	{load} xor esi, esi
	{load} xor edi, edi
1:
	/* Each 0x66-byte group of the body below, two pixels, takes its source offsets as
	 * displacements, stored into the code here: a pixel's offset in each layer
	 * advances by a 16.16 step, wrapping at the layer's pitch. */
	mov eax, dword ptr [ebp + scaled_x0]
	mov dword ptr [esi + scaled_layer0_lo+2], eax
	mov eax, dword ptr [ebp + scaled_x1]
	mov dword ptr [esi + scaled_layer1_lo+2], eax
	mov eax, dword ptr [ebp + scaled_x2]
	mov dword ptr [esi + scaled_layer2_lo+2], eax
	add bx, word ptr [ebp + scaled_zoom]
	adc dx, word ptr [ebp + scaled_zoom+2]
	and edx, 0x3ff
	add dword ptr [ebp + scaled_x0], edx
	mov eax, dword ptr [ebp + scaled_pitch0]
	cmp dword ptr [ebp + scaled_x0], eax
	jle 2f
	sub dword ptr [ebp + scaled_x0], eax
2:
	add dword ptr [ebp + scaled_x1], edx
	mov eax, dword ptr [ebp + scaled_pitch1]
	cmp dword ptr [ebp + scaled_x1], eax
	jle 2f
	sub dword ptr [ebp + scaled_x1], eax
2:
	add dword ptr [ebp + scaled_x2], edx
	mov eax, dword ptr [ebp + scaled_pitch2]
	cmp dword ptr [ebp + scaled_x2], eax
	jle 2f
	sub dword ptr [ebp + scaled_x2], eax
2:
	{load} xor edx, edx
	mov eax, dword ptr [ebp + scaled_x0]
	mov dword ptr [esi + scaled_layer0_hi+2], eax
	mov eax, dword ptr [ebp + scaled_x1]
	mov dword ptr [esi + scaled_layer1_hi+2], eax
	mov eax, dword ptr [ebp + scaled_x2]
	mov dword ptr [esi + scaled_layer2_hi+2], eax
	add bx, word ptr [ebp + scaled_zoom]
	adc dx, word ptr [ebp + scaled_zoom+2]
	and edx, 0x3ff
	add dword ptr [ebp + scaled_x0], edx
	mov eax, dword ptr [ebp + scaled_pitch0]
	cmp dword ptr [ebp + scaled_x0], eax
	jle 2f
	sub dword ptr [ebp + scaled_x0], eax
2:
	add dword ptr [ebp + scaled_x1], edx
	mov eax, dword ptr [ebp + scaled_pitch1]
	cmp dword ptr [ebp + scaled_x1], eax
	jle 2f
	sub dword ptr [ebp + scaled_x1], eax
2:
	add dword ptr [ebp + scaled_x2], edx
	mov eax, dword ptr [ebp + scaled_pitch2]
	cmp dword ptr [ebp + scaled_x2], eax
	jle 2f
	sub dword ptr [ebp + scaled_x2], eax
2:
	{load} xor edx, edx
	.byte 0x81,0xc6,0x66,0x00,0x00,0x00	/* add esi, 0x66 */
	add ecx, 2
	cmp ecx, 0x140
	jne 1b
	cmp dword ptr [ebp + scaled_pitch0], 0x3c0
	je 1f
	add dword ptr [ebp + scaled_pitch0], 4
1:
	cmp dword ptr [ebp + scaled_pitch1], 0x3c0
	je 1f
	add dword ptr [ebp + scaled_pitch1], 4
1:
	cmp dword ptr [ebp + scaled_pitch2], 0x3c0
	je 1f
	add dword ptr [ebp + scaled_pitch2], 4
1:
	mov ecx, dword ptr [ebp + scaled_layer0]
	mov ebx, dword ptr [ebp + scaled_layer1]
	mov esi, dword ptr [ebp + scaled_layer2]
	mov edi, dword ptr [ebp + scaled_dst]
	mov dword ptr [ebp + scaled_row_phase], 0
	cmp dword ptr [ebp + scaled_rows], 0
	jle scaled_done
	/* jumps to the next instruction: the prefetch queue still holds the code before the stores */
	jmp 1f
1:
	jmp 1f
1:
	jmp scaled_layer0_lo
	nop
scaled_layer0_lo:
	mov al, byte ptr [ecx + 0x7fffffff]
scaled_layer0_hi:
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
scaled_layer1_lo:
	mov al, byte ptr [ebx + 0x7fffffff]
scaled_layer1_hi:
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
scaled_layer2_lo:
	mov al, byte ptr [esi + 0x7fffffff]
scaled_layer2_hi:
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0xa], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0xc], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0xe], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x10], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x12], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x14], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x16], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x18], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x1a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x1c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x1e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x20], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x22], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x24], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x26], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x28], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x2a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x2c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x2e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x30], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x32], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x34], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x36], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x38], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x3a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x3c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x3e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x40], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x42], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x44], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x46], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x48], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x4a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x4c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x4e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x50], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x52], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x54], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x56], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x58], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x5a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x5c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x5e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x60], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x62], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x64], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x66], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x68], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x6a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x6c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x6e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x70], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x72], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x74], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x76], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x78], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x7a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x7c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	{disp32} mov word ptr [edi + 0x7e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x80], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x82], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x84], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x86], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x88], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x8a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x8c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x8e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x90], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x92], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x94], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x96], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x98], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x9a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x9c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x9e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xa0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xa2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xa4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xa6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xa8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xaa], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xac], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xae], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xb0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xb2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xb4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xb6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xb8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xba], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xbc], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xbe], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xc0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xc2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xc4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xc6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xc8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xca], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xcc], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xce], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xd0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xd2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xd4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xd6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xd8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xda], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xdc], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xde], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xe0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xe2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xe4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xe6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xe8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xea], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xec], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xee], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xf0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xf2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xf4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xf6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xf8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xfa], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xfc], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0xfe], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x100], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x102], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x104], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x106], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x108], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x10a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x10c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x10e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x110], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x112], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x114], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x116], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x118], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x11a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x11c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x11e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x120], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x122], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x124], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x126], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x128], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x12a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x12c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x12e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x130], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x132], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x134], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x136], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x138], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x13a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x13c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je 2f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 2f
	{load} mov ah, dh
2:
	test ax, 0x8080
	je 3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je 3f
	test dl, 0x80
	jne 1f
	{load} mov al, dl
1:
	test dh, 0x80
	jne 3f
	{load} mov ah, dh
3:
	mov word ptr [edi + 0x13e], ax
	mov eax, dword ptr [ebp + scaled_zoom]
	add dword ptr [ebp + scaled_row_phase], eax
1:
	cmp word ptr [ebp + scaled_row_phase+2], 0
	je 1f
	sub word ptr [ebp + scaled_row_phase+2], 1
	add ecx, dword ptr [ebp + scaled_pitch0]
	add ebx, dword ptr [ebp + scaled_pitch1]
	add esi, dword ptr [ebp + scaled_pitch2]
	jmp 1b
1:
	add edi, dword ptr [ebp + scaled_dst_pitch]
	dec dword ptr [ebp + scaled_rows]
	jne scaled_layer0_lo
scaled_done:
	popad
	leave
	ret

/* 0x146e20: not in the code map, nothing refers to it. Copies ebx rows of 16 bytes,
	 * each reversed, pitch 320 both: src = eax, dst = edx. */
mirror_rows16:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
1:
	mov al, byte ptr [esi + 0xf]
	mov ah, byte ptr [esi + 0xe]
	mov word ptr [edi], ax
	mov al, byte ptr [esi + 0xd]
	mov ah, byte ptr [esi + 0xc]
	mov word ptr [edi + 2], ax
	mov al, byte ptr [esi + 0xb]
	mov ah, byte ptr [esi + 0xa]
	mov word ptr [edi + 4], ax
	mov al, byte ptr [esi + 9]
	mov ah, byte ptr [esi + 8]
	mov word ptr [edi + 6], ax
	mov al, byte ptr [esi + 7]
	mov ah, byte ptr [esi + 6]
	mov word ptr [edi + 8], ax
	mov al, byte ptr [esi + 5]
	mov ah, byte ptr [esi + 4]
	mov word ptr [edi + 0xa], ax
	mov al, byte ptr [esi + 3]
	mov ah, byte ptr [esi + 2]
	mov word ptr [edi + 0xc], ax
	mov al, byte ptr [esi + 1]
	mov ah, byte ptr [esi]
	mov word ptr [edi + 0xe], ax
	add esi, 0x140
	add edi, 0x140
	dec ebx
	jne 1b
	popad
	ret

/* 0x146e84: Copies 168 rows of 320 bytes: src = eax, dst = edx. */
.globl gfx_copy_view_linear
gfx_copy_view_linear:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov ecx, 0xa8
	/* jumps to the next instruction: the prefetch queue still holds the code before the stores */
	jmp 1f
1:
	jmp 1f
1:
	jmp 1f
1:
	mov eax, dword ptr [esi]
	mov dword ptr [edi], eax
	mov eax, dword ptr [esi + 4]
	mov dword ptr [edi + 4], eax
	mov eax, dword ptr [esi + 8]
	mov dword ptr [edi + 8], eax
	mov eax, dword ptr [esi + 0xc]
	mov dword ptr [edi + 0xc], eax
	mov eax, dword ptr [esi + 0x10]
	mov dword ptr [edi + 0x10], eax
	mov eax, dword ptr [esi + 0x14]
	mov dword ptr [edi + 0x14], eax
	mov eax, dword ptr [esi + 0x18]
	mov dword ptr [edi + 0x18], eax
	mov eax, dword ptr [esi + 0x1c]
	mov dword ptr [edi + 0x1c], eax
	mov eax, dword ptr [esi + 0x20]
	mov dword ptr [edi + 0x20], eax
	mov eax, dword ptr [esi + 0x24]
	mov dword ptr [edi + 0x24], eax
	mov eax, dword ptr [esi + 0x28]
	mov dword ptr [edi + 0x28], eax
	mov eax, dword ptr [esi + 0x2c]
	mov dword ptr [edi + 0x2c], eax
	mov eax, dword ptr [esi + 0x30]
	mov dword ptr [edi + 0x30], eax
	mov eax, dword ptr [esi + 0x34]
	mov dword ptr [edi + 0x34], eax
	mov eax, dword ptr [esi + 0x38]
	mov dword ptr [edi + 0x38], eax
	mov eax, dword ptr [esi + 0x3c]
	mov dword ptr [edi + 0x3c], eax
	mov eax, dword ptr [esi + 0x40]
	mov dword ptr [edi + 0x40], eax
	mov eax, dword ptr [esi + 0x44]
	mov dword ptr [edi + 0x44], eax
	mov eax, dword ptr [esi + 0x48]
	mov dword ptr [edi + 0x48], eax
	mov eax, dword ptr [esi + 0x4c]
	mov dword ptr [edi + 0x4c], eax
	mov eax, dword ptr [esi + 0x50]
	mov dword ptr [edi + 0x50], eax
	mov eax, dword ptr [esi + 0x54]
	mov dword ptr [edi + 0x54], eax
	mov eax, dword ptr [esi + 0x58]
	mov dword ptr [edi + 0x58], eax
	mov eax, dword ptr [esi + 0x5c]
	mov dword ptr [edi + 0x5c], eax
	mov eax, dword ptr [esi + 0x60]
	mov dword ptr [edi + 0x60], eax
	mov eax, dword ptr [esi + 0x64]
	mov dword ptr [edi + 0x64], eax
	mov eax, dword ptr [esi + 0x68]
	mov dword ptr [edi + 0x68], eax
	mov eax, dword ptr [esi + 0x6c]
	mov dword ptr [edi + 0x6c], eax
	mov eax, dword ptr [esi + 0x70]
	mov dword ptr [edi + 0x70], eax
	mov eax, dword ptr [esi + 0x74]
	mov dword ptr [edi + 0x74], eax
	mov eax, dword ptr [esi + 0x78]
	mov dword ptr [edi + 0x78], eax
	mov eax, dword ptr [esi + 0x7c]
	mov dword ptr [edi + 0x7c], eax
	mov eax, dword ptr [esi + 0x80]
	mov dword ptr [edi + 0x80], eax
	mov eax, dword ptr [esi + 0x84]
	mov dword ptr [edi + 0x84], eax
	mov eax, dword ptr [esi + 0x88]
	mov dword ptr [edi + 0x88], eax
	mov eax, dword ptr [esi + 0x8c]
	mov dword ptr [edi + 0x8c], eax
	mov eax, dword ptr [esi + 0x90]
	mov dword ptr [edi + 0x90], eax
	mov eax, dword ptr [esi + 0x94]
	mov dword ptr [edi + 0x94], eax
	mov eax, dword ptr [esi + 0x98]
	mov dword ptr [edi + 0x98], eax
	mov eax, dword ptr [esi + 0x9c]
	mov dword ptr [edi + 0x9c], eax
	mov eax, dword ptr [esi + 0xa0]
	mov dword ptr [edi + 0xa0], eax
	mov eax, dword ptr [esi + 0xa4]
	mov dword ptr [edi + 0xa4], eax
	mov eax, dword ptr [esi + 0xa8]
	mov dword ptr [edi + 0xa8], eax
	mov eax, dword ptr [esi + 0xac]
	mov dword ptr [edi + 0xac], eax
	mov eax, dword ptr [esi + 0xb0]
	mov dword ptr [edi + 0xb0], eax
	mov eax, dword ptr [esi + 0xb4]
	mov dword ptr [edi + 0xb4], eax
	mov eax, dword ptr [esi + 0xb8]
	mov dword ptr [edi + 0xb8], eax
	mov eax, dword ptr [esi + 0xbc]
	mov dword ptr [edi + 0xbc], eax
	mov eax, dword ptr [esi + 0xc0]
	mov dword ptr [edi + 0xc0], eax
	mov eax, dword ptr [esi + 0xc4]
	mov dword ptr [edi + 0xc4], eax
	mov eax, dword ptr [esi + 0xc8]
	mov dword ptr [edi + 0xc8], eax
	mov eax, dword ptr [esi + 0xcc]
	mov dword ptr [edi + 0xcc], eax
	mov eax, dword ptr [esi + 0xd0]
	mov dword ptr [edi + 0xd0], eax
	mov eax, dword ptr [esi + 0xd4]
	mov dword ptr [edi + 0xd4], eax
	mov eax, dword ptr [esi + 0xd8]
	mov dword ptr [edi + 0xd8], eax
	mov eax, dword ptr [esi + 0xdc]
	mov dword ptr [edi + 0xdc], eax
	mov eax, dword ptr [esi + 0xe0]
	mov dword ptr [edi + 0xe0], eax
	mov eax, dword ptr [esi + 0xe4]
	mov dword ptr [edi + 0xe4], eax
	mov eax, dword ptr [esi + 0xe8]
	mov dword ptr [edi + 0xe8], eax
	mov eax, dword ptr [esi + 0xec]
	mov dword ptr [edi + 0xec], eax
	mov eax, dword ptr [esi + 0xf0]
	mov dword ptr [edi + 0xf0], eax
	mov eax, dword ptr [esi + 0xf4]
	mov dword ptr [edi + 0xf4], eax
	mov eax, dword ptr [esi + 0xf8]
	mov dword ptr [edi + 0xf8], eax
	mov eax, dword ptr [esi + 0xfc]
	mov dword ptr [edi + 0xfc], eax
	mov eax, dword ptr [esi + 0x100]
	mov dword ptr [edi + 0x100], eax
	mov eax, dword ptr [esi + 0x104]
	mov dword ptr [edi + 0x104], eax
	mov eax, dword ptr [esi + 0x108]
	mov dword ptr [edi + 0x108], eax
	mov eax, dword ptr [esi + 0x10c]
	mov dword ptr [edi + 0x10c], eax
	mov eax, dword ptr [esi + 0x110]
	mov dword ptr [edi + 0x110], eax
	mov eax, dword ptr [esi + 0x114]
	mov dword ptr [edi + 0x114], eax
	mov eax, dword ptr [esi + 0x118]
	mov dword ptr [edi + 0x118], eax
	mov eax, dword ptr [esi + 0x11c]
	mov dword ptr [edi + 0x11c], eax
	mov eax, dword ptr [esi + 0x120]
	mov dword ptr [edi + 0x120], eax
	mov eax, dword ptr [esi + 0x124]
	mov dword ptr [edi + 0x124], eax
	mov eax, dword ptr [esi + 0x128]
	mov dword ptr [edi + 0x128], eax
	mov eax, dword ptr [esi + 0x12c]
	mov dword ptr [edi + 0x12c], eax
	mov eax, dword ptr [esi + 0x130]
	mov dword ptr [edi + 0x130], eax
	mov eax, dword ptr [esi + 0x134]
	mov dword ptr [edi + 0x134], eax
	mov eax, dword ptr [esi + 0x138]
	mov dword ptr [edi + 0x138], eax
	mov eax, dword ptr [esi + 0x13c]
	mov dword ptr [edi + 0x13c], eax
	add esi, 0x140
	add edi, 0x140
	dec ecx
	jne 1b
	popad
	ret

/* 0x1471a7: Copies 168 rows of 320 bytes into the four planes of mode X, 80 bytes a plane
 * a row: src = eax, dst = edx. */
.globl gfx_copy_view_planar
gfx_copy_view_planar:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov ch, 0xa8
	mov edx, 0x3c4
	{load} xor ebx, ebx
1:
	mov al, 2
	mov ah, 1
	{load} mov cl, bl
	shl ah, cl
	out dx, ax
	mov eax, dword ptr [ebx + esi]
	mov ah, byte ptr [ebx + esi + 4]
	mov word ptr [edi], ax
	mov eax, dword ptr [ebx + esi + 8]
	mov ah, byte ptr [ebx + esi + 0xc]
	mov word ptr [edi + 2], ax
	mov eax, dword ptr [ebx + esi + 0x10]
	mov ah, byte ptr [ebx + esi + 0x14]
	mov word ptr [edi + 4], ax
	mov eax, dword ptr [ebx + esi + 0x18]
	mov ah, byte ptr [ebx + esi + 0x1c]
	mov word ptr [edi + 6], ax
	mov eax, dword ptr [ebx + esi + 0x20]
	mov ah, byte ptr [ebx + esi + 0x24]
	mov word ptr [edi + 8], ax
	mov eax, dword ptr [ebx + esi + 0x28]
	mov ah, byte ptr [ebx + esi + 0x2c]
	mov word ptr [edi + 0xa], ax
	mov eax, dword ptr [ebx + esi + 0x30]
	mov ah, byte ptr [ebx + esi + 0x34]
	mov word ptr [edi + 0xc], ax
	mov eax, dword ptr [ebx + esi + 0x38]
	mov ah, byte ptr [ebx + esi + 0x3c]
	mov word ptr [edi + 0xe], ax
	mov eax, dword ptr [ebx + esi + 0x40]
	mov ah, byte ptr [ebx + esi + 0x44]
	mov word ptr [edi + 0x10], ax
	mov eax, dword ptr [ebx + esi + 0x48]
	mov ah, byte ptr [ebx + esi + 0x4c]
	mov word ptr [edi + 0x12], ax
	mov eax, dword ptr [ebx + esi + 0x50]
	mov ah, byte ptr [ebx + esi + 0x54]
	mov word ptr [edi + 0x14], ax
	mov eax, dword ptr [ebx + esi + 0x58]
	mov ah, byte ptr [ebx + esi + 0x5c]
	mov word ptr [edi + 0x16], ax
	mov eax, dword ptr [ebx + esi + 0x60]
	mov ah, byte ptr [ebx + esi + 0x64]
	mov word ptr [edi + 0x18], ax
	mov eax, dword ptr [ebx + esi + 0x68]
	mov ah, byte ptr [ebx + esi + 0x6c]
	mov word ptr [edi + 0x1a], ax
	mov eax, dword ptr [ebx + esi + 0x70]
	mov ah, byte ptr [ebx + esi + 0x74]
	mov word ptr [edi + 0x1c], ax
	mov eax, dword ptr [ebx + esi + 0x78]
	mov ah, byte ptr [ebx + esi + 0x7c]
	mov word ptr [edi + 0x1e], ax
	mov eax, dword ptr [ebx + esi + 0x80]
	mov ah, byte ptr [ebx + esi + 0x84]
	mov word ptr [edi + 0x20], ax
	mov eax, dword ptr [ebx + esi + 0x88]
	mov ah, byte ptr [ebx + esi + 0x8c]
	mov word ptr [edi + 0x22], ax
	mov eax, dword ptr [ebx + esi + 0x90]
	mov ah, byte ptr [ebx + esi + 0x94]
	mov word ptr [edi + 0x24], ax
	mov eax, dword ptr [ebx + esi + 0x98]
	mov ah, byte ptr [ebx + esi + 0x9c]
	mov word ptr [edi + 0x26], ax
	mov eax, dword ptr [ebx + esi + 0xa0]
	mov ah, byte ptr [ebx + esi + 0xa4]
	mov word ptr [edi + 0x28], ax
	mov eax, dword ptr [ebx + esi + 0xa8]
	mov ah, byte ptr [ebx + esi + 0xac]
	mov word ptr [edi + 0x2a], ax
	mov eax, dword ptr [ebx + esi + 0xb0]
	mov ah, byte ptr [ebx + esi + 0xb4]
	mov word ptr [edi + 0x2c], ax
	mov eax, dword ptr [ebx + esi + 0xb8]
	mov ah, byte ptr [ebx + esi + 0xbc]
	mov word ptr [edi + 0x2e], ax
	mov eax, dword ptr [ebx + esi + 0xc0]
	mov ah, byte ptr [ebx + esi + 0xc4]
	mov word ptr [edi + 0x30], ax
	mov eax, dword ptr [ebx + esi + 0xc8]
	mov ah, byte ptr [ebx + esi + 0xcc]
	mov word ptr [edi + 0x32], ax
	mov eax, dword ptr [ebx + esi + 0xd0]
	mov ah, byte ptr [ebx + esi + 0xd4]
	mov word ptr [edi + 0x34], ax
	mov eax, dword ptr [ebx + esi + 0xd8]
	mov ah, byte ptr [ebx + esi + 0xdc]
	mov word ptr [edi + 0x36], ax
	mov eax, dword ptr [ebx + esi + 0xe0]
	mov ah, byte ptr [ebx + esi + 0xe4]
	mov word ptr [edi + 0x38], ax
	mov eax, dword ptr [ebx + esi + 0xe8]
	mov ah, byte ptr [ebx + esi + 0xec]
	mov word ptr [edi + 0x3a], ax
	mov eax, dword ptr [ebx + esi + 0xf0]
	mov ah, byte ptr [ebx + esi + 0xf4]
	mov word ptr [edi + 0x3c], ax
	mov eax, dword ptr [ebx + esi + 0xf8]
	mov ah, byte ptr [ebx + esi + 0xfc]
	mov word ptr [edi + 0x3e], ax
	mov eax, dword ptr [ebx + esi + 0x100]
	mov ah, byte ptr [ebx + esi + 0x104]
	mov word ptr [edi + 0x40], ax
	mov eax, dword ptr [ebx + esi + 0x108]
	mov ah, byte ptr [ebx + esi + 0x10c]
	mov word ptr [edi + 0x42], ax
	mov eax, dword ptr [ebx + esi + 0x110]
	mov ah, byte ptr [ebx + esi + 0x114]
	mov word ptr [edi + 0x44], ax
	mov eax, dword ptr [ebx + esi + 0x118]
	mov ah, byte ptr [ebx + esi + 0x11c]
	mov word ptr [edi + 0x46], ax
	mov eax, dword ptr [ebx + esi + 0x120]
	mov ah, byte ptr [ebx + esi + 0x124]
	mov word ptr [edi + 0x48], ax
	mov eax, dword ptr [ebx + esi + 0x128]
	mov ah, byte ptr [ebx + esi + 0x12c]
	mov word ptr [edi + 0x4a], ax
	mov eax, dword ptr [ebx + esi + 0x130]
	mov ah, byte ptr [ebx + esi + 0x134]
	mov word ptr [edi + 0x4c], ax
	mov eax, dword ptr [ebx + esi + 0x138]
	mov ah, byte ptr [ebx + esi + 0x13c]
	mov word ptr [edi + 0x4e], ax
	inc ebx
	and ebx, 3
	jne 1b
	add esi, 0x140
	add edi, 0x50
	dec ch
	jne 1b
	popad
	ret

/* 0x14744a: Copies 64000 bytes into the four planes of mode X, plane n taking every fourth
 * pixel: src = eax, dst = edx. */
.globl gfx_copy_screen_planar
gfx_copy_screen_planar:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov ebx, 0
1:
	{load} mov ecx, ebx
	mov ah, 1
	shl ah, cl
	mov al, 2
	mov edx, 0x3c4
	out dx, ax
	mov ecx, 0x1f40
2:
	mov eax, dword ptr [esi]
	mov ah, byte ptr [esi + 4]
	mov word ptr [edi], ax
	add esi, 8
	add edi, 2
	dec ecx
	jne 2b
	sub esi, 0xf9ff
	sub edi, 0x3e80
	inc ebx
	cmp ebx, 4
	jne 1b
	popad
	ret

/* 0x14748d: As 0x14744a for count groups of eight source bytes a plane: src = eax,
 * dst = edx, count = ebx. */
.globl gfx_copy_rows_planar
gfx_copy_rows_planar:
	push ebp
	{load} mov ebp, esp
	add esp, -4
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov dword ptr [ebp + rows_planar_count], ebx
	mov ebx, 0
1:
	{load} mov ecx, ebx
	mov ah, 1
	shl ah, cl
	mov al, 2
	mov edx, 0x3c4
	out dx, ax
	mov ecx, dword ptr [ebp + rows_planar_count]
2:
	mov eax, dword ptr [esi]
	mov ah, byte ptr [esi + 4]
	mov word ptr [edi], ax
	add esi, 8
	add edi, 2
	dec ecx
	jne 2b
	mov eax, dword ptr [ebp + rows_planar_count]
	{load} add eax, eax
	{load} sub edi, eax
	shl eax, 2
	dec eax
	{load} sub esi, eax
	inc ebx
	cmp ebx, 4
	jne 1b
	popad
	leave
	ret

/* 0x1474d9: not in the code map, nothing refers to it. The same copy for a rectangle:
	 * src = eax, dst = edx, rows = ebx, width = ecx in groups of eight source bytes,
	 * 40 to a row of 320 bytes. */
copy_rect_planar:
	push ebp
	{load} mov ebp, esp
	add esp, -0x18
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov dword ptr [ebp + rect_rows], ebx
	mov dword ptr [ebp + rect_width], ecx
	mov ecx, 0x28
	sub ecx, dword ptr [ebp + rect_width]
	{load} add ecx, ecx
	mov dword ptr [ebp + rect_dst_skip], ecx
	shl ecx, 2
	mov dword ptr [ebp + rect_src_skip], ecx
	mov eax, 0x50
	mul dword ptr [ebp + rect_rows]
	mov dword ptr [ebp + rect_dst_back], eax
	mov eax, dword ptr [ebp + rect_width]
	mul dword ptr [ebp + rect_rows]
	shl eax, 3
	dec eax
	mov dword ptr [ebp + rect_src_back], eax
	mov ebx, 0
1:
	{load} mov ecx, ebx
	mov ah, 1
	shl ah, cl
	mov al, 2
	mov edx, 0x3c4
	out dx, ax
	mov edx, dword ptr [ebp + rect_rows]
2:
	mov ecx, dword ptr [ebp + rect_width]
3:
	mov eax, dword ptr [esi]
	mov ah, byte ptr [esi + 4]
	mov word ptr [edi], ax
	add esi, 8
	add edi, 2
	dec ecx
	jne 3b
	add edi, dword ptr [ebp + rect_dst_skip]
	dec edx
	jne 2b
	sub esi, dword ptr [ebp + rect_src_back]
	sub edi, dword ptr [ebp + rect_dst_back]
	inc ebx
	cmp ebx, 4
	jne 1b
	popad
	leave
	ret

/* 0x147555: after the ret, not in the code map, nothing refers to it. The end of a copy
	 * that skips a constant 0x1f8 words, jumping back into the plane loop above. */
copy_rect_planar_tail:
	mov eax, 0x1f8
	{load} add eax, eax
	{load} sub edi, eax
	mov eax, 0x3f0
	shl eax, 2
	dec eax
	{load} sub esi, eax
	inc ebx
	cmp ebx, 4
	jne 1b
	popad
	leave
	ret

/* 0x147572: Copies width by height bytes whose top bit is clear, pitch 320 both: src = eax,
 * dst = edx, width = ebx, height = ecx. Nothing for either of them zero. */
.globl gfx_blit_sprite
gfx_blit_sprite:
	pushad
	{load} or ebx, ebx
	je 4f
	{load} or ecx, ecx
	je 4f
	{load} mov esi, eax
	{load} mov edi, edx
	dec esi
	dec edi
1:
	{load} mov edx, ebx
2:
	mov al, byte ptr [edx + esi]
	test al, 0x80
	jne 3f
	mov byte ptr [edx + edi], al
3:
	dec edx
	jne 2b
	add esi, 0x140
	add edi, 0x140
	dec ecx
	jne 1b
4:
	popad
	ret

/* 0x1475a1: As 0x147572, stepping zoom (16.16, 65536 to one) in both directions. cdecl, as
 * in view.c. */
.globl gfx_blit_sprite_scaled
gfx_blit_sprite_scaled:
	push ebp
	{load} mov ebp, esp
	add esp, -0x14
	pushad
	mov eax, dword ptr [ebp + sprite_zoom]
	shl eax, 0x10
	mov dword ptr [ebp + sprite_step_fraction], eax
	mov eax, dword ptr [ebp + sprite_zoom]
	shr eax, 0x10
	mov dword ptr [ebp + sprite_step_whole], eax
	cmp dword ptr [ebp + sprite_width], 0
	je 4f
	cmp dword ptr [ebp + sprite_height], 0
	je 4f
	mov esi, dword ptr [ebp + sprite_src]
	mov edi, dword ptr [ebp + sprite_dst]
	mov eax, 0x140
	sub eax, dword ptr [ebp + sprite_width]
	mov dword ptr [ebp + sprite_dst_skip], eax
	mov dword ptr [ebp + sprite_rows_to_skip], 0
	{load} xor ecx, ecx
1:
	{load} xor edx, edx
	mov eax, dword ptr [ebp + sprite_width]
	mov dword ptr [ebp + sprite_columns], eax
	push esi
2:
	mov al, byte ptr [esi]
	test al, 0x80
	jne 3f
	mov byte ptr [edi], al
3:
	inc edi
	add edx, dword ptr [ebp + sprite_step_fraction]
	adc esi, dword ptr [ebp + sprite_step_whole]
	dec dword ptr [ebp + sprite_columns]
	jne 2b
	pop esi
	mov eax, dword ptr [ebp + sprite_step_whole]
	add ecx, dword ptr [ebp + sprite_step_fraction]
	adc dword ptr [ebp + sprite_rows_to_skip], eax
	je 3f
2:
	add esi, 0x140
	dec dword ptr [ebp + sprite_rows_to_skip]
	jne 2b
3:
	add edi, dword ptr [ebp + sprite_dst_skip]
	dec dword ptr [ebp + sprite_height]
	jne 1b
4:
	popad
	leave
	ret

/* 0x14761f: Nine rows of 320 bytes, source pitch 640, destination pitch 320: a source byte
 * with its top bit set shows dst. src = eax, dst = edx. */
.globl gfx_overlay_msg_line
gfx_overlay_msg_line:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov ecx, 9
	/* jumps to the next instruction: the prefetch queue still holds the code before the stores */
	jmp 1f
1:
	jmp 1f
1:
	jmp 1f
	nop
1:
	mov eax, dword ptr [esi]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi], edx
	mov eax, dword ptr [esi + 4]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 4]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 4], edx
	mov eax, dword ptr [esi + 8]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 8]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 8], edx
	mov eax, dword ptr [esi + 0xc]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xc]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xc], edx
	mov eax, dword ptr [esi + 0x10]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x10]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x10], edx
	mov eax, dword ptr [esi + 0x14]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x14]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x14], edx
	mov eax, dword ptr [esi + 0x18]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x18]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x18], edx
	mov eax, dword ptr [esi + 0x1c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x1c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x1c], edx
	mov eax, dword ptr [esi + 0x20]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x20]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x20], edx
	mov eax, dword ptr [esi + 0x24]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x24]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x24], edx
	mov eax, dword ptr [esi + 0x28]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x28]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x28], edx
	mov eax, dword ptr [esi + 0x2c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x2c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x2c], edx
	mov eax, dword ptr [esi + 0x30]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x30]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x30], edx
	mov eax, dword ptr [esi + 0x34]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x34]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x34], edx
	mov eax, dword ptr [esi + 0x38]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x38]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x38], edx
	mov eax, dword ptr [esi + 0x3c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x3c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x3c], edx
	mov eax, dword ptr [esi + 0x40]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x40]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x40], edx
	mov eax, dword ptr [esi + 0x44]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x44]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x44], edx
	mov eax, dword ptr [esi + 0x48]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x48]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x48], edx
	mov eax, dword ptr [esi + 0x4c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x4c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x4c], edx
	mov eax, dword ptr [esi + 0x50]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x50]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x50], edx
	mov eax, dword ptr [esi + 0x54]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x54]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x54], edx
	mov eax, dword ptr [esi + 0x58]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x58]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x58], edx
	mov eax, dword ptr [esi + 0x5c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x5c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x5c], edx
	mov eax, dword ptr [esi + 0x60]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x60]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x60], edx
	mov eax, dword ptr [esi + 0x64]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x64]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x64], edx
	mov eax, dword ptr [esi + 0x68]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x68]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x68], edx
	mov eax, dword ptr [esi + 0x6c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x6c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x6c], edx
	mov eax, dword ptr [esi + 0x70]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x70]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x70], edx
	mov eax, dword ptr [esi + 0x74]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x74]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x74], edx
	mov eax, dword ptr [esi + 0x78]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x78]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x78], edx
	mov eax, dword ptr [esi + 0x7c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x7c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x7c], edx
	mov eax, dword ptr [esi + 0x80]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x80]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x80], edx
	mov eax, dword ptr [esi + 0x84]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x84]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x84], edx
	mov eax, dword ptr [esi + 0x88]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x88]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x88], edx
	mov eax, dword ptr [esi + 0x8c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x8c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x8c], edx
	mov eax, dword ptr [esi + 0x90]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x90]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x90], edx
	mov eax, dword ptr [esi + 0x94]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x94]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x94], edx
	mov eax, dword ptr [esi + 0x98]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x98]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x98], edx
	mov eax, dword ptr [esi + 0x9c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x9c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x9c], edx
	mov eax, dword ptr [esi + 0xa0]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xa0]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xa0], edx
	mov eax, dword ptr [esi + 0xa4]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xa4]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xa4], edx
	mov eax, dword ptr [esi + 0xa8]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xa8]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xa8], edx
	mov eax, dword ptr [esi + 0xac]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xac]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xac], edx
	mov eax, dword ptr [esi + 0xb0]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xb0]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xb0], edx
	mov eax, dword ptr [esi + 0xb4]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xb4]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xb4], edx
	mov eax, dword ptr [esi + 0xb8]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xb8]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xb8], edx
	mov eax, dword ptr [esi + 0xbc]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xbc]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xbc], edx
	mov eax, dword ptr [esi + 0xc0]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xc0]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xc0], edx
	mov eax, dword ptr [esi + 0xc4]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xc4]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xc4], edx
	mov eax, dword ptr [esi + 0xc8]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xc8]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xc8], edx
	mov eax, dword ptr [esi + 0xcc]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xcc]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xcc], edx
	mov eax, dword ptr [esi + 0xd0]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xd0]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xd0], edx
	mov eax, dword ptr [esi + 0xd4]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xd4]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xd4], edx
	mov eax, dword ptr [esi + 0xd8]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xd8]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xd8], edx
	mov eax, dword ptr [esi + 0xdc]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xdc]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xdc], edx
	mov eax, dword ptr [esi + 0xe0]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xe0]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xe0], edx
	mov eax, dword ptr [esi + 0xe4]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xe4]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xe4], edx
	mov eax, dword ptr [esi + 0xe8]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xe8]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xe8], edx
	mov eax, dword ptr [esi + 0xec]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xec]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xec], edx
	mov eax, dword ptr [esi + 0xf0]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xf0]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xf0], edx
	mov eax, dword ptr [esi + 0xf4]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xf4]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xf4], edx
	mov eax, dword ptr [esi + 0xf8]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xf8]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xf8], edx
	mov eax, dword ptr [esi + 0xfc]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0xfc]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0xfc], edx
	mov eax, dword ptr [esi + 0x100]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x100]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x100], edx
	mov eax, dword ptr [esi + 0x104]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x104]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x104], edx
	mov eax, dword ptr [esi + 0x108]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x108]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x108], edx
	mov eax, dword ptr [esi + 0x10c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x10c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x10c], edx
	mov eax, dword ptr [esi + 0x110]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x110]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x110], edx
	mov eax, dword ptr [esi + 0x114]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x114]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x114], edx
	mov eax, dword ptr [esi + 0x118]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x118]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x118], edx
	mov eax, dword ptr [esi + 0x11c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x11c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x11c], edx
	mov eax, dword ptr [esi + 0x120]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x120]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x120], edx
	mov eax, dword ptr [esi + 0x124]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x124]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x124], edx
	mov eax, dword ptr [esi + 0x128]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x128]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x128], edx
	mov eax, dword ptr [esi + 0x12c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x12c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x12c], edx
	mov eax, dword ptr [esi + 0x130]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x130]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x130], edx
	mov eax, dword ptr [esi + 0x134]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x134]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x134], edx
	mov eax, dword ptr [esi + 0x138]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x138]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x138], edx
	mov eax, dword ptr [esi + 0x13c]
	{load} mov edx, eax
	test eax, 0x80808080
	je 3f
	mov edx, dword ptr [edi + 0x13c]
	cmp eax, 0x80808080
	je 3f
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne 2f
	{load} mov dl, al
2:
	test ah, 0x80
	jne 2f
	{load} mov dh, ah
2:
	rol edx, 0x10
3:
	mov dword ptr [edi + 0x13c], edx
	add esi, 0x280
	add edi, 0x140
	dec ecx
	jne 1b
	popad
	ret

/* 0x148ab2: Rows of 320 bytes, pitch 320 both: a zero source byte shows dst. src = eax,
 * dst = edx, rows = ebx. */
.globl gfx_overlay_rows
gfx_overlay_rows:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	{load} mov ecx, ebx
	/* jumps to the next instruction: the prefetch queue still holds the code before the stores */
	jmp 1f
1:
	jmp 1f
1:
	jmp 1f
	nop
1:
	mov eax, dword ptr [esi]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 1]
2:
	mov word ptr [edi], ax
3:
	mov ax, word ptr [esi + 2]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 2]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 3]
2:
	mov word ptr [edi + 2], ax
4:
	mov eax, dword ptr [esi + 4]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 4]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 5]
2:
	mov word ptr [edi + 4], ax
3:
	mov ax, word ptr [esi + 6]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 6]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 7]
2:
	mov word ptr [edi + 6], ax
4:
	mov eax, dword ptr [esi + 8]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 8]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 9]
2:
	mov word ptr [edi + 8], ax
3:
	mov ax, word ptr [esi + 0xa]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xa]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xb]
2:
	mov word ptr [edi + 0xa], ax
4:
	mov eax, dword ptr [esi + 0xc]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xc]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xd]
2:
	mov word ptr [edi + 0xc], ax
3:
	mov ax, word ptr [esi + 0xe]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xe]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xf]
2:
	mov word ptr [edi + 0xe], ax
4:
	mov eax, dword ptr [esi + 0x10]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x10]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x11]
2:
	mov word ptr [edi + 0x10], ax
3:
	mov ax, word ptr [esi + 0x12]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x12]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x13]
2:
	mov word ptr [edi + 0x12], ax
4:
	mov eax, dword ptr [esi + 0x14]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x14]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x15]
2:
	mov word ptr [edi + 0x14], ax
3:
	mov ax, word ptr [esi + 0x16]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x16]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x17]
2:
	mov word ptr [edi + 0x16], ax
4:
	mov eax, dword ptr [esi + 0x18]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x18]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x19]
2:
	mov word ptr [edi + 0x18], ax
3:
	mov ax, word ptr [esi + 0x1a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x1a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x1b]
2:
	mov word ptr [edi + 0x1a], ax
4:
	mov eax, dword ptr [esi + 0x1c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x1c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x1d]
2:
	mov word ptr [edi + 0x1c], ax
3:
	mov ax, word ptr [esi + 0x1e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x1e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x1f]
2:
	mov word ptr [edi + 0x1e], ax
4:
	mov eax, dword ptr [esi + 0x20]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x20]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x21]
2:
	mov word ptr [edi + 0x20], ax
3:
	mov ax, word ptr [esi + 0x22]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x22]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x23]
2:
	mov word ptr [edi + 0x22], ax
4:
	mov eax, dword ptr [esi + 0x24]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x24]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x25]
2:
	mov word ptr [edi + 0x24], ax
3:
	mov ax, word ptr [esi + 0x26]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x26]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x27]
2:
	mov word ptr [edi + 0x26], ax
4:
	mov eax, dword ptr [esi + 0x28]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x28]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x29]
2:
	mov word ptr [edi + 0x28], ax
3:
	mov ax, word ptr [esi + 0x2a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x2a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x2b]
2:
	mov word ptr [edi + 0x2a], ax
4:
	mov eax, dword ptr [esi + 0x2c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x2c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x2d]
2:
	mov word ptr [edi + 0x2c], ax
3:
	mov ax, word ptr [esi + 0x2e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x2e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x2f]
2:
	mov word ptr [edi + 0x2e], ax
4:
	mov eax, dword ptr [esi + 0x30]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x30]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x31]
2:
	mov word ptr [edi + 0x30], ax
3:
	mov ax, word ptr [esi + 0x32]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x32]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x33]
2:
	mov word ptr [edi + 0x32], ax
4:
	mov eax, dword ptr [esi + 0x34]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x34]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x35]
2:
	mov word ptr [edi + 0x34], ax
3:
	mov ax, word ptr [esi + 0x36]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x36]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x37]
2:
	mov word ptr [edi + 0x36], ax
4:
	mov eax, dword ptr [esi + 0x38]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x38]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x39]
2:
	mov word ptr [edi + 0x38], ax
3:
	mov ax, word ptr [esi + 0x3a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x3a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x3b]
2:
	mov word ptr [edi + 0x3a], ax
4:
	mov eax, dword ptr [esi + 0x3c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x3c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x3d]
2:
	mov word ptr [edi + 0x3c], ax
3:
	mov ax, word ptr [esi + 0x3e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x3e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x3f]
2:
	mov word ptr [edi + 0x3e], ax
4:
	mov eax, dword ptr [esi + 0x40]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x40]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x41]
2:
	mov word ptr [edi + 0x40], ax
3:
	mov ax, word ptr [esi + 0x42]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x42]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x43]
2:
	mov word ptr [edi + 0x42], ax
4:
	mov eax, dword ptr [esi + 0x44]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x44]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x45]
2:
	mov word ptr [edi + 0x44], ax
3:
	mov ax, word ptr [esi + 0x46]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x46]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x47]
2:
	mov word ptr [edi + 0x46], ax
4:
	mov eax, dword ptr [esi + 0x48]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x48]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x49]
2:
	mov word ptr [edi + 0x48], ax
3:
	mov ax, word ptr [esi + 0x4a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x4a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x4b]
2:
	mov word ptr [edi + 0x4a], ax
4:
	mov eax, dword ptr [esi + 0x4c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x4c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x4d]
2:
	mov word ptr [edi + 0x4c], ax
3:
	mov ax, word ptr [esi + 0x4e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x4e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x4f]
2:
	mov word ptr [edi + 0x4e], ax
4:
	mov eax, dword ptr [esi + 0x50]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x50]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x51]
2:
	mov word ptr [edi + 0x50], ax
3:
	mov ax, word ptr [esi + 0x52]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x52]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x53]
2:
	mov word ptr [edi + 0x52], ax
4:
	mov eax, dword ptr [esi + 0x54]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x54]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x55]
2:
	mov word ptr [edi + 0x54], ax
3:
	mov ax, word ptr [esi + 0x56]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x56]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x57]
2:
	mov word ptr [edi + 0x56], ax
4:
	mov eax, dword ptr [esi + 0x58]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x58]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x59]
2:
	mov word ptr [edi + 0x58], ax
3:
	mov ax, word ptr [esi + 0x5a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x5a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x5b]
2:
	mov word ptr [edi + 0x5a], ax
4:
	mov eax, dword ptr [esi + 0x5c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x5c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x5d]
2:
	mov word ptr [edi + 0x5c], ax
3:
	mov ax, word ptr [esi + 0x5e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x5e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x5f]
2:
	mov word ptr [edi + 0x5e], ax
4:
	mov eax, dword ptr [esi + 0x60]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x60]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x61]
2:
	mov word ptr [edi + 0x60], ax
3:
	mov ax, word ptr [esi + 0x62]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x62]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x63]
2:
	mov word ptr [edi + 0x62], ax
4:
	mov eax, dword ptr [esi + 0x64]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x64]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x65]
2:
	mov word ptr [edi + 0x64], ax
3:
	mov ax, word ptr [esi + 0x66]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x66]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x67]
2:
	mov word ptr [edi + 0x66], ax
4:
	mov eax, dword ptr [esi + 0x68]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x68]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x69]
2:
	mov word ptr [edi + 0x68], ax
3:
	mov ax, word ptr [esi + 0x6a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x6a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x6b]
2:
	mov word ptr [edi + 0x6a], ax
4:
	mov eax, dword ptr [esi + 0x6c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x6c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x6d]
2:
	mov word ptr [edi + 0x6c], ax
3:
	mov ax, word ptr [esi + 0x6e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x6e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x6f]
2:
	mov word ptr [edi + 0x6e], ax
4:
	mov eax, dword ptr [esi + 0x70]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x70]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x71]
2:
	mov word ptr [edi + 0x70], ax
3:
	mov ax, word ptr [esi + 0x72]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x72]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x73]
2:
	mov word ptr [edi + 0x72], ax
4:
	mov eax, dword ptr [esi + 0x74]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x74]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x75]
2:
	mov word ptr [edi + 0x74], ax
3:
	mov ax, word ptr [esi + 0x76]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x76]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x77]
2:
	mov word ptr [edi + 0x76], ax
4:
	mov eax, dword ptr [esi + 0x78]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x78]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x79]
2:
	mov word ptr [edi + 0x78], ax
3:
	mov ax, word ptr [esi + 0x7a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x7a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x7b]
2:
	mov word ptr [edi + 0x7a], ax
4:
	mov eax, dword ptr [esi + 0x7c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x7c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x7d]
2:
	mov word ptr [edi + 0x7c], ax
3:
	mov ax, word ptr [esi + 0x7e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x7e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x7f]
2:
	mov word ptr [edi + 0x7e], ax
4:
	mov eax, dword ptr [esi + 0x80]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x80]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x81]
2:
	mov word ptr [edi + 0x80], ax
3:
	mov ax, word ptr [esi + 0x82]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x82]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x83]
2:
	mov word ptr [edi + 0x82], ax
4:
	mov eax, dword ptr [esi + 0x84]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x84]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x85]
2:
	mov word ptr [edi + 0x84], ax
3:
	mov ax, word ptr [esi + 0x86]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x86]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x87]
2:
	mov word ptr [edi + 0x86], ax
4:
	mov eax, dword ptr [esi + 0x88]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x88]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x89]
2:
	mov word ptr [edi + 0x88], ax
3:
	mov ax, word ptr [esi + 0x8a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x8a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x8b]
2:
	mov word ptr [edi + 0x8a], ax
4:
	mov eax, dword ptr [esi + 0x8c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x8c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x8d]
2:
	mov word ptr [edi + 0x8c], ax
3:
	mov ax, word ptr [esi + 0x8e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x8e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x8f]
2:
	mov word ptr [edi + 0x8e], ax
4:
	mov eax, dword ptr [esi + 0x90]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x90]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x91]
2:
	mov word ptr [edi + 0x90], ax
3:
	mov ax, word ptr [esi + 0x92]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x92]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x93]
2:
	mov word ptr [edi + 0x92], ax
4:
	mov eax, dword ptr [esi + 0x94]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x94]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x95]
2:
	mov word ptr [edi + 0x94], ax
3:
	mov ax, word ptr [esi + 0x96]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x96]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x97]
2:
	mov word ptr [edi + 0x96], ax
4:
	mov eax, dword ptr [esi + 0x98]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x98]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x99]
2:
	mov word ptr [edi + 0x98], ax
3:
	mov ax, word ptr [esi + 0x9a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x9a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x9b]
2:
	mov word ptr [edi + 0x9a], ax
4:
	mov eax, dword ptr [esi + 0x9c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x9c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x9d]
2:
	mov word ptr [edi + 0x9c], ax
3:
	mov ax, word ptr [esi + 0x9e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x9e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x9f]
2:
	mov word ptr [edi + 0x9e], ax
4:
	mov eax, dword ptr [esi + 0xa0]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xa0]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xa1]
2:
	mov word ptr [edi + 0xa0], ax
3:
	mov ax, word ptr [esi + 0xa2]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xa2]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xa3]
2:
	mov word ptr [edi + 0xa2], ax
4:
	mov eax, dword ptr [esi + 0xa4]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xa4]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xa5]
2:
	mov word ptr [edi + 0xa4], ax
3:
	mov ax, word ptr [esi + 0xa6]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xa6]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xa7]
2:
	mov word ptr [edi + 0xa6], ax
4:
	mov eax, dword ptr [esi + 0xa8]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xa8]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xa9]
2:
	mov word ptr [edi + 0xa8], ax
3:
	mov ax, word ptr [esi + 0xaa]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xaa]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xab]
2:
	mov word ptr [edi + 0xaa], ax
4:
	mov eax, dword ptr [esi + 0xac]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xac]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xad]
2:
	mov word ptr [edi + 0xac], ax
3:
	mov ax, word ptr [esi + 0xae]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xae]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xaf]
2:
	mov word ptr [edi + 0xae], ax
4:
	mov eax, dword ptr [esi + 0xb0]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xb0]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xb1]
2:
	mov word ptr [edi + 0xb0], ax
3:
	mov ax, word ptr [esi + 0xb2]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xb2]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xb3]
2:
	mov word ptr [edi + 0xb2], ax
4:
	mov eax, dword ptr [esi + 0xb4]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xb4]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xb5]
2:
	mov word ptr [edi + 0xb4], ax
3:
	mov ax, word ptr [esi + 0xb6]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xb6]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xb7]
2:
	mov word ptr [edi + 0xb6], ax
4:
	mov eax, dword ptr [esi + 0xb8]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xb8]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xb9]
2:
	mov word ptr [edi + 0xb8], ax
3:
	mov ax, word ptr [esi + 0xba]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xba]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xbb]
2:
	mov word ptr [edi + 0xba], ax
4:
	mov eax, dword ptr [esi + 0xbc]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xbc]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xbd]
2:
	mov word ptr [edi + 0xbc], ax
3:
	mov ax, word ptr [esi + 0xbe]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xbe]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xbf]
2:
	mov word ptr [edi + 0xbe], ax
4:
	mov eax, dword ptr [esi + 0xc0]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xc0]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xc1]
2:
	mov word ptr [edi + 0xc0], ax
3:
	mov ax, word ptr [esi + 0xc2]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xc2]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xc3]
2:
	mov word ptr [edi + 0xc2], ax
4:
	mov eax, dword ptr [esi + 0xc4]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xc4]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xc5]
2:
	mov word ptr [edi + 0xc4], ax
3:
	mov ax, word ptr [esi + 0xc6]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xc6]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xc7]
2:
	mov word ptr [edi + 0xc6], ax
4:
	mov eax, dword ptr [esi + 0xc8]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xc8]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xc9]
2:
	mov word ptr [edi + 0xc8], ax
3:
	mov ax, word ptr [esi + 0xca]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xca]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xcb]
2:
	mov word ptr [edi + 0xca], ax
4:
	mov eax, dword ptr [esi + 0xcc]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xcc]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xcd]
2:
	mov word ptr [edi + 0xcc], ax
3:
	mov ax, word ptr [esi + 0xce]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xce]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xcf]
2:
	mov word ptr [edi + 0xce], ax
4:
	mov eax, dword ptr [esi + 0xd0]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xd0]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xd1]
2:
	mov word ptr [edi + 0xd0], ax
3:
	mov ax, word ptr [esi + 0xd2]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xd2]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xd3]
2:
	mov word ptr [edi + 0xd2], ax
4:
	mov eax, dword ptr [esi + 0xd4]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xd4]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xd5]
2:
	mov word ptr [edi + 0xd4], ax
3:
	mov ax, word ptr [esi + 0xd6]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xd6]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xd7]
2:
	mov word ptr [edi + 0xd6], ax
4:
	mov eax, dword ptr [esi + 0xd8]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xd8]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xd9]
2:
	mov word ptr [edi + 0xd8], ax
3:
	mov ax, word ptr [esi + 0xda]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xda]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xdb]
2:
	mov word ptr [edi + 0xda], ax
4:
	mov eax, dword ptr [esi + 0xdc]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xdc]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xdd]
2:
	mov word ptr [edi + 0xdc], ax
3:
	mov ax, word ptr [esi + 0xde]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xde]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xdf]
2:
	mov word ptr [edi + 0xde], ax
4:
	mov eax, dword ptr [esi + 0xe0]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xe0]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xe1]
2:
	mov word ptr [edi + 0xe0], ax
3:
	mov ax, word ptr [esi + 0xe2]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xe2]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xe3]
2:
	mov word ptr [edi + 0xe2], ax
4:
	mov eax, dword ptr [esi + 0xe4]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xe4]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xe5]
2:
	mov word ptr [edi + 0xe4], ax
3:
	mov ax, word ptr [esi + 0xe6]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xe6]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xe7]
2:
	mov word ptr [edi + 0xe6], ax
4:
	mov eax, dword ptr [esi + 0xe8]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xe8]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xe9]
2:
	mov word ptr [edi + 0xe8], ax
3:
	mov ax, word ptr [esi + 0xea]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xea]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xeb]
2:
	mov word ptr [edi + 0xea], ax
4:
	mov eax, dword ptr [esi + 0xec]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xec]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xed]
2:
	mov word ptr [edi + 0xec], ax
3:
	mov ax, word ptr [esi + 0xee]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xee]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xef]
2:
	mov word ptr [edi + 0xee], ax
4:
	mov eax, dword ptr [esi + 0xf0]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xf0]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xf1]
2:
	mov word ptr [edi + 0xf0], ax
3:
	mov ax, word ptr [esi + 0xf2]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xf2]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xf3]
2:
	mov word ptr [edi + 0xf2], ax
4:
	mov eax, dword ptr [esi + 0xf4]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xf4]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xf5]
2:
	mov word ptr [edi + 0xf4], ax
3:
	mov ax, word ptr [esi + 0xf6]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xf6]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xf7]
2:
	mov word ptr [edi + 0xf6], ax
4:
	mov eax, dword ptr [esi + 0xf8]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xf8]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xf9]
2:
	mov word ptr [edi + 0xf8], ax
3:
	mov ax, word ptr [esi + 0xfa]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xfa]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xfb]
2:
	mov word ptr [edi + 0xfa], ax
4:
	mov eax, dword ptr [esi + 0xfc]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xfc]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xfd]
2:
	mov word ptr [edi + 0xfc], ax
3:
	mov ax, word ptr [esi + 0xfe]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0xfe]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0xff]
2:
	mov word ptr [edi + 0xfe], ax
4:
	mov eax, dword ptr [esi + 0x100]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x100]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x101]
2:
	mov word ptr [edi + 0x100], ax
3:
	mov ax, word ptr [esi + 0x102]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x102]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x103]
2:
	mov word ptr [edi + 0x102], ax
4:
	mov eax, dword ptr [esi + 0x104]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x104]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x105]
2:
	mov word ptr [edi + 0x104], ax
3:
	mov ax, word ptr [esi + 0x106]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x106]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x107]
2:
	mov word ptr [edi + 0x106], ax
4:
	mov eax, dword ptr [esi + 0x108]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x108]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x109]
2:
	mov word ptr [edi + 0x108], ax
3:
	mov ax, word ptr [esi + 0x10a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x10a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x10b]
2:
	mov word ptr [edi + 0x10a], ax
4:
	mov eax, dword ptr [esi + 0x10c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x10c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x10d]
2:
	mov word ptr [edi + 0x10c], ax
3:
	mov ax, word ptr [esi + 0x10e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x10e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x10f]
2:
	mov word ptr [edi + 0x10e], ax
4:
	mov eax, dword ptr [esi + 0x110]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x110]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x111]
2:
	mov word ptr [edi + 0x110], ax
3:
	mov ax, word ptr [esi + 0x112]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x112]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x113]
2:
	mov word ptr [edi + 0x112], ax
4:
	mov eax, dword ptr [esi + 0x114]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x114]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x115]
2:
	mov word ptr [edi + 0x114], ax
3:
	mov ax, word ptr [esi + 0x116]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x116]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x117]
2:
	mov word ptr [edi + 0x116], ax
4:
	mov eax, dword ptr [esi + 0x118]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x118]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x119]
2:
	mov word ptr [edi + 0x118], ax
3:
	mov ax, word ptr [esi + 0x11a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x11a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x11b]
2:
	mov word ptr [edi + 0x11a], ax
4:
	mov eax, dword ptr [esi + 0x11c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x11c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x11d]
2:
	mov word ptr [edi + 0x11c], ax
3:
	mov ax, word ptr [esi + 0x11e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x11e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x11f]
2:
	mov word ptr [edi + 0x11e], ax
4:
	mov eax, dword ptr [esi + 0x120]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x120]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x121]
2:
	mov word ptr [edi + 0x120], ax
3:
	mov ax, word ptr [esi + 0x122]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x122]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x123]
2:
	mov word ptr [edi + 0x122], ax
4:
	mov eax, dword ptr [esi + 0x124]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x124]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x125]
2:
	mov word ptr [edi + 0x124], ax
3:
	mov ax, word ptr [esi + 0x126]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x126]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x127]
2:
	mov word ptr [edi + 0x126], ax
4:
	mov eax, dword ptr [esi + 0x128]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x128]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x129]
2:
	mov word ptr [edi + 0x128], ax
3:
	mov ax, word ptr [esi + 0x12a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x12a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x12b]
2:
	mov word ptr [edi + 0x12a], ax
4:
	mov eax, dword ptr [esi + 0x12c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x12c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x12d]
2:
	mov word ptr [edi + 0x12c], ax
3:
	mov ax, word ptr [esi + 0x12e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x12e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x12f]
2:
	mov word ptr [edi + 0x12e], ax
4:
	mov eax, dword ptr [esi + 0x130]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x130]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x131]
2:
	mov word ptr [edi + 0x130], ax
3:
	mov ax, word ptr [esi + 0x132]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x132]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x133]
2:
	mov word ptr [edi + 0x132], ax
4:
	mov eax, dword ptr [esi + 0x134]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x134]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x135]
2:
	mov word ptr [edi + 0x134], ax
3:
	mov ax, word ptr [esi + 0x136]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x136]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x137]
2:
	mov word ptr [edi + 0x136], ax
4:
	mov eax, dword ptr [esi + 0x138]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x138]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x139]
2:
	mov word ptr [edi + 0x138], ax
3:
	mov ax, word ptr [esi + 0x13a]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x13a]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x13b]
2:
	mov word ptr [edi + 0x13a], ax
4:
	mov eax, dword ptr [esi + 0x13c]
	{load} or eax, eax
	je 4f
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x13c]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x13d]
2:
	mov word ptr [edi + 0x13c], ax
3:
	mov ax, word ptr [esi + 0x13e]
	{load} or ax, ax
	je 4f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 0x13e]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 0x13f]
2:
	mov word ptr [edi + 0x13e], ax
4:
	add esi, 0x140
	add edi, 0x140
	dec ecx
	jne 1b
	popad
	ret

/* 0x14a122: Copies a glyph of 8 by 8 bytes, source pitch 480, destination pitch 640:
 * src = eax, dst = edx. */
.globl gfx_copy_glyph8
gfx_copy_glyph8:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov eax, dword ptr [esi]
	mov dword ptr [edi], eax
	mov eax, dword ptr [esi + 4]
	mov dword ptr [edi + 4], eax
	mov eax, dword ptr [esi + 0x1e0]
	mov dword ptr [edi + 0x280], eax
	mov eax, dword ptr [esi + 0x1e4]
	mov dword ptr [edi + 0x284], eax
	mov eax, dword ptr [esi + 0x3c0]
	mov dword ptr [edi + 0x500], eax
	mov eax, dword ptr [esi + 0x3c4]
	mov dword ptr [edi + 0x504], eax
	mov eax, dword ptr [esi + 0x5a0]
	mov dword ptr [edi + 0x780], eax
	mov eax, dword ptr [esi + 0x5a4]
	mov dword ptr [edi + 0x784], eax
	mov eax, dword ptr [esi + 0x780]
	mov dword ptr [edi + 0xa00], eax
	mov eax, dword ptr [esi + 0x784]
	mov dword ptr [edi + 0xa04], eax
	mov eax, dword ptr [esi + 0x960]
	mov dword ptr [edi + 0xc80], eax
	mov eax, dword ptr [esi + 0x964]
	mov dword ptr [edi + 0xc84], eax
	mov eax, dword ptr [esi + 0xb40]
	mov dword ptr [edi + 0xf00], eax
	mov eax, dword ptr [esi + 0xb44]
	mov dword ptr [edi + 0xf04], eax
	mov eax, dword ptr [esi + 0xd20]
	mov dword ptr [edi + 0x1180], eax
	mov eax, dword ptr [esi + 0xd24]
	mov dword ptr [edi + 0x1184], eax
	popad
	ret

/* 0x14a1db: Rows of 10 bytes, pitch 320 both: a zero source byte shows dst. src = eax,
 * dst = edx, rows = ebx, skip = ecx; nothing unless rows is above 0 and skip is 0. */
.globl gfx_blit_glyph10
gfx_blit_glyph10:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	cmp ebx, 0
	jle 4f
	{load} or ecx, ecx
	jne 4f
1:
	mov ax, word ptr [esi]
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 1]
2:
	mov word ptr [edi], ax
3:
	mov ax, word ptr [esi + 2]
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 2]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 3]
2:
	mov word ptr [edi + 2], ax
3:
	mov ax, word ptr [esi + 4]
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 4]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 5]
2:
	mov word ptr [edi + 4], ax
3:
	mov ax, word ptr [esi + 6]
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 6]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 7]
2:
	mov word ptr [edi + 6], ax
3:
	mov ax, word ptr [esi + 8]
	{load} or ax, ax
	je 3f
	{load} or al, al
	jne 2f
	mov al, byte ptr [edi + 8]
2:
	{load} or ah, ah
	jne 2f
	mov ah, byte ptr [edi + 9]
2:
	mov word ptr [edi + 8], ax
3:
	add esi, 0x140
	add edi, 0x140
	dec ebx
	jne 1b
4:
	popad
	ret
