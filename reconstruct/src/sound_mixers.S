/* WRMS.EXE (Worms, Team17, 1995), hand-written assembly, 0x13c470-0x13c675:
 * the sound mixers and the marks of the block 0x13b7f1 locks. GNU as, Intel
 * syntax, linked at 0x13c470; tools/bytematch.py compares each global label
 * with the original from its address to the next label.
 *
 * A mixer stores a voice's parameters into the immediates of its own loop
 * (the names with +n are the displacement or immediate patched). The opcode
 * byte of each store is patched too: 0x89 (mov) overwrites the buffer, 1 (add)
 * mixes into it, as edx says; when overwriting, the buffer past the end of the
 * sample is zeroed. The jumps to the next instruction flush the prefetch queue.
 */
	.intel_syntax noprefix
	.equ snd_volume_table, 0x35ba5c
	.equ snd_voice_volumes, 0x37ba64
	.equ snd_voice_fractions, 0x37ba84
	.equ snd_voice_loops, 0x37baa4
	.equ snd_voice_ends, 0x37bac4
	.equ snd_voice_steps, 0x37bae4
	.equ snd_voice_first_volumes, 0x37bb04
	.equ snd_voice_second_volumes, 0x37bb44
	.equ snd_voice_positions, 0x37bb84
	.text

/* 0x13c470 */
.globl snd_mixer_code_start
snd_mixer_code_start:
	pushfd
	popfd
	ret

/* 0x13c473 */
.globl snd_mix_voice_stereo
snd_mix_voice_stereo:
	pushfd
	pushad
	{load} mov edi, ebx
	mov dword ptr [stereo_buffer_end+2], ecx
	mov ebx, 0x89
	{load} or edx, edx
	je 1f
	mov ebx, 1
1:
	mov byte ptr [stereo_left_store+1], bl
	mov byte ptr [stereo_right_store+1], bl
	{load} mov edx, eax
	mov eax, dword ptr [edx*4 + snd_voice_first_volumes]
	shl eax, 9
	lea eax, [eax + snd_volume_table]
	mov dword ptr [stereo_left_lookup+4], eax
	mov eax, dword ptr [edx*4 + snd_voice_second_volumes]
	shl eax, 9
	lea eax, [eax + snd_volume_table]
	mov dword ptr [stereo_right_lookup+4], eax
	mov eax, dword ptr [edx*4 + snd_voice_steps]
	shl eax, 0x10
	mov dword ptr [stereo_step_fraction+2], eax
	mov eax, dword ptr [edx*4 + snd_voice_steps]
	shr eax, 0x10
	mov dword ptr [stereo_step_whole+2], eax
	mov eax, dword ptr [edx*4 + snd_voice_ends]
	mov dword ptr [stereo_end_test+2], eax
	mov eax, dword ptr [edx*4 + snd_voice_loops]
	mov dword ptr [stereo_loop_start+1], eax
	mov ecx, dword ptr [edx*4 + snd_voice_fractions]
	mov esi, dword ptr [edx*4 + snd_voice_positions]
	{load} xor eax, eax
	jmp 1f
1:
	jmp 1f
1:
	jmp 1f
1:
	jmp 1f
1:
	jmp 1f
	nop
1:
	mov al, byte ptr [esi]
stereo_left_lookup:
	mov bx, word ptr [eax*2 + 0x7fffffff]
stereo_left_store:
	add word ptr [edi], bx
stereo_right_lookup:
	mov bx, word ptr [eax*2 + 0x7fffffff]
stereo_right_store:
	add word ptr [edi + 2], bx
stereo_step_fraction:
	add ecx, 0x7fffffff
stereo_step_whole:
	adc esi, 0x7fffffff
stereo_end_test:
	cmp esi, 0x7fffffff
	jae stereo_loop_start
2:
	add edi, 4
stereo_buffer_end:
	cmp edi, 0x7fffffff
	jb 1b
	jmp 2f
stereo_loop_start:
	mov esi, 0x7fffffff
	{load} or esi, esi
	jne 2b
	cmp byte ptr [stereo_left_store+1], 0x89
	jne 2f
	add edi, 4
	mov eax, dword ptr [stereo_buffer_end+2]
1:
	mov dword ptr [edi], 0
	add edi, 4
	{load} cmp edi, eax
	jb 1b
2:
	mov dword ptr [edx*4 + snd_voice_positions], esi
	mov dword ptr [edx*4 + snd_voice_fractions], ecx
	popad
	popfd
	ret

/* 0x13c586 */
.globl snd_mix_voice_mono
snd_mix_voice_mono:
	pushfd
	pushad
	{load} mov edi, ebx
	mov dword ptr [mono_buffer_end+2], ecx
	mov ebx, 0x89
	{load} or edx, edx
	je 1f
	mov ebx, 1
1:
	mov byte ptr [mono_store+1], bl
	{load} mov edx, eax
	mov eax, dword ptr [edx*4 + snd_voice_volumes]
	shl eax, 9
	lea eax, [eax + snd_volume_table]
	mov dword ptr [mono_lookup+4], eax
	mov eax, dword ptr [edx*4 + snd_voice_steps]
	shl eax, 0x10
	mov dword ptr [mono_step_fraction+2], eax
	mov eax, dword ptr [edx*4 + snd_voice_steps]
	shr eax, 0x10
	mov dword ptr [mono_step_whole+2], eax
	mov eax, dword ptr [edx*4 + snd_voice_ends]
	mov dword ptr [mono_end_test+2], eax
	mov eax, dword ptr [edx*4 + snd_voice_loops]
	mov dword ptr [mono_loop_start+1], eax
	mov ecx, dword ptr [edx*4 + snd_voice_fractions]
	mov esi, dword ptr [edx*4 + snd_voice_positions]
	{load} xor eax, eax
	jmp 1f
1:
	jmp 1f
1:
	jmp 1f
1:
	jmp 1f
1:
	jmp 1f
	nop
1:
	mov al, byte ptr [esi]
mono_lookup:
	mov bx, word ptr [eax*2 + 0x7fffffff]
mono_store:
	add word ptr [edi], bx
mono_step_fraction:
	add ecx, 0x7fffffff
mono_step_whole:
	adc esi, 0x7fffffff
mono_end_test:
	cmp esi, 0x7fffffff
	jae mono_loop_start
2:
	add edi, 2
mono_buffer_end:
	cmp edi, 0x7fffffff
	jb 1b
	jmp 2f
mono_loop_start:
	mov esi, 0x7fffffff
	{load} or esi, esi
	jne 2b
	cmp byte ptr [mono_store+1], 0x89
	jne 2f
	add edi, 2
	mov eax, dword ptr [mono_buffer_end+2]
1:
	mov dword ptr [edi], 0
	add edi, 4
	{load} cmp edi, eax
	jb 1b
2:
	mov dword ptr [edx*4 + snd_voice_positions], esi
	mov dword ptr [edx*4 + snd_voice_fractions], ecx
	popad
	popfd
	ret

/* 0x13c672 */
.globl snd_mixer_code_end
snd_mixer_code_end:
	pushfd
	popfd
	ret
