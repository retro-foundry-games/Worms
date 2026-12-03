/* WRMS.EXE (Worms, Team17, 1995), hand-written assembly, 0x1402cc-0x14a28a:
 * the screen composers, copies, sprite and glyph blits. GNU as, Intel syntax,
 * linked at the address of the first routine; tools/bytematch.py compares each
 * global label with the original from its address to the next label.
 *
 * Only labels and their uses are named. Where gas has two encodings of an
 * instruction, {load}, {disp32} and {disp8} select the original's, and three
 * instructions are written as bytes: an address-size prefix on lea (0x14030a),
 * a cs-prefixed mov eax, eax (filler) and an add with a 32-bit immediate.
 * The routines at 0x1402cc and 0x142cf0 store into their own instructions;
 * the stores name the instruction as Lxxxxxx+offset.
 */
	.intel_syntax noprefix
	.text

/* 0x1402cc */
.globl gfx_compose_three_layers
gfx_compose_three_layers:
	push ebp
	{load} mov ebp, esp
	pushad
	cmp dword ptr [ebp + 0x28], 0
	jle L142ced
	cmp dword ptr [ebp + 0x18], 0x3c0
	je L1402e7
	sub dword ptr [ebp + 0x18], 4
L1402e7:
	cmp dword ptr [ebp + 0x1c], 0x3c0
	je L1402f4
	sub dword ptr [ebp + 0x1c], 4
L1402f4:
	cmp dword ptr [ebp + 0x20], 0x3c0
	je L140301
	sub dword ptr [ebp + 0x20], 4
L140301:
	mov ebx, dword ptr [ebp + 0x2c]
	mov ecx, dword ptr [ebp + 0x30]
	mov edx, dword ptr [ebp + 0x34]
	.byte 0x67,0x8d,0x3e,0x98,0x03	/* lea edi, [0x398] */
	{load} xor eax, eax
	{load} xor edi, edi
L140313:
	mov dword ptr [edi + L140398+2], ebx
	add ebx, 4
	cmp ebx, dword ptr [ebp + 0x18]
	jle L140324
	sub ebx, dword ptr [ebp + 0x18]
L140324:
	mov dword ptr [edi + L1403a7+2], ecx
	add ecx, 4
	cmp ecx, dword ptr [ebp + 0x1c]
	jle L140335
	sub ecx, dword ptr [ebp + 0x1c]
L140335:
	mov dword ptr [edi + L1403e3+2], edx
	add edx, 4
	cmp edx, dword ptr [ebp + 0x20]
	jle L140346
	sub edx, dword ptr [ebp + 0x20]
L140346:
	mov dword ptr [edi + L140416+2], eax
	add edi, 0x84
	add eax, 4
	cmp eax, 0x140
	jne L140313
	cmp dword ptr [ebp + 0x18], 0x3c0
	je L140369
	add dword ptr [ebp + 0x18], 4
L140369:
	cmp dword ptr [ebp + 0x1c], 0x3c0
	je L140376
	add dword ptr [ebp + 0x1c], 4
L140376:
	cmp dword ptr [ebp + 0x20], 0x3c0
	je L140383
	add dword ptr [ebp + 0x20], 4
L140383:
	mov ecx, dword ptr [ebp + 8]
	mov ebx, dword ptr [ebp + 0xc]
	mov esi, dword ptr [ebp + 0x10]
	mov edi, dword ptr [ebp + 0x14]
	jmp L140391
L140391:
	jmp L140393
L140393:
	jmp L140398
	.byte 0x2e,0x8b,0xc0	/* mov eax, eax */
L140398:
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140416
	{load} mov edx, eax
L1403a7:
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1403da
	test dl, 0x80
	jne L1403bc
	{load} mov al, dl
L1403bc:
	test dh, 0x80
	jne L1403c3
	{load} mov ah, dh
L1403c3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1403d0
	{load} mov al, dl
L1403d0:
	test dh, 0x80
	jne L1403d7
	{load} mov ah, dh
L1403d7:
	rol eax, 0x10
L1403da:
	test eax, 0x80808080
	je L140416
	{load} mov edx, eax
L1403e3:
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140416
	test dl, 0x80
	jne L1403f8
	{load} mov al, dl
L1403f8:
	test dh, 0x80
	jne L1403ff
	{load} mov ah, dh
L1403ff:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14040c
	{load} mov al, dl
L14040c:
	test dh, 0x80
	jne L140413
	{load} mov ah, dh
L140413:
	rol eax, 0x10
L140416:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14049a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14045e
	test dl, 0x80
	jne L140440
	{load} mov al, dl
L140440:
	test dh, 0x80
	jne L140447
	{load} mov ah, dh
L140447:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140454
	{load} mov al, dl
L140454:
	test dh, 0x80
	jne L14045b
	{load} mov ah, dh
L14045b:
	rol eax, 0x10
L14045e:
	test eax, 0x80808080
	je L14049a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14049a
	test dl, 0x80
	jne L14047c
	{load} mov al, dl
L14047c:
	test dh, 0x80
	jne L140483
	{load} mov ah, dh
L140483:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140490
	{load} mov al, dl
L140490:
	test dh, 0x80
	jne L140497
	{load} mov ah, dh
L140497:
	rol eax, 0x10
L14049a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14051e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1404e2
	test dl, 0x80
	jne L1404c4
	{load} mov al, dl
L1404c4:
	test dh, 0x80
	jne L1404cb
	{load} mov ah, dh
L1404cb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1404d8
	{load} mov al, dl
L1404d8:
	test dh, 0x80
	jne L1404df
	{load} mov ah, dh
L1404df:
	rol eax, 0x10
L1404e2:
	test eax, 0x80808080
	je L14051e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14051e
	test dl, 0x80
	jne L140500
	{load} mov al, dl
L140500:
	test dh, 0x80
	jne L140507
	{load} mov ah, dh
L140507:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140514
	{load} mov al, dl
L140514:
	test dh, 0x80
	jne L14051b
	{load} mov ah, dh
L14051b:
	rol eax, 0x10
L14051e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1405a2
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140566
	test dl, 0x80
	jne L140548
	{load} mov al, dl
L140548:
	test dh, 0x80
	jne L14054f
	{load} mov ah, dh
L14054f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14055c
	{load} mov al, dl
L14055c:
	test dh, 0x80
	jne L140563
	{load} mov ah, dh
L140563:
	rol eax, 0x10
L140566:
	test eax, 0x80808080
	je L1405a2
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1405a2
	test dl, 0x80
	jne L140584
	{load} mov al, dl
L140584:
	test dh, 0x80
	jne L14058b
	{load} mov ah, dh
L14058b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140598
	{load} mov al, dl
L140598:
	test dh, 0x80
	jne L14059f
	{load} mov ah, dh
L14059f:
	rol eax, 0x10
L1405a2:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140626
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1405ea
	test dl, 0x80
	jne L1405cc
	{load} mov al, dl
L1405cc:
	test dh, 0x80
	jne L1405d3
	{load} mov ah, dh
L1405d3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1405e0
	{load} mov al, dl
L1405e0:
	test dh, 0x80
	jne L1405e7
	{load} mov ah, dh
L1405e7:
	rol eax, 0x10
L1405ea:
	test eax, 0x80808080
	je L140626
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140626
	test dl, 0x80
	jne L140608
	{load} mov al, dl
L140608:
	test dh, 0x80
	jne L14060f
	{load} mov ah, dh
L14060f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14061c
	{load} mov al, dl
L14061c:
	test dh, 0x80
	jne L140623
	{load} mov ah, dh
L140623:
	rol eax, 0x10
L140626:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1406aa
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14066e
	test dl, 0x80
	jne L140650
	{load} mov al, dl
L140650:
	test dh, 0x80
	jne L140657
	{load} mov ah, dh
L140657:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140664
	{load} mov al, dl
L140664:
	test dh, 0x80
	jne L14066b
	{load} mov ah, dh
L14066b:
	rol eax, 0x10
L14066e:
	test eax, 0x80808080
	je L1406aa
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1406aa
	test dl, 0x80
	jne L14068c
	{load} mov al, dl
L14068c:
	test dh, 0x80
	jne L140693
	{load} mov ah, dh
L140693:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1406a0
	{load} mov al, dl
L1406a0:
	test dh, 0x80
	jne L1406a7
	{load} mov ah, dh
L1406a7:
	rol eax, 0x10
L1406aa:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14072e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1406f2
	test dl, 0x80
	jne L1406d4
	{load} mov al, dl
L1406d4:
	test dh, 0x80
	jne L1406db
	{load} mov ah, dh
L1406db:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1406e8
	{load} mov al, dl
L1406e8:
	test dh, 0x80
	jne L1406ef
	{load} mov ah, dh
L1406ef:
	rol eax, 0x10
L1406f2:
	test eax, 0x80808080
	je L14072e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14072e
	test dl, 0x80
	jne L140710
	{load} mov al, dl
L140710:
	test dh, 0x80
	jne L140717
	{load} mov ah, dh
L140717:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140724
	{load} mov al, dl
L140724:
	test dh, 0x80
	jne L14072b
	{load} mov ah, dh
L14072b:
	rol eax, 0x10
L14072e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1407b2
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140776
	test dl, 0x80
	jne L140758
	{load} mov al, dl
L140758:
	test dh, 0x80
	jne L14075f
	{load} mov ah, dh
L14075f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14076c
	{load} mov al, dl
L14076c:
	test dh, 0x80
	jne L140773
	{load} mov ah, dh
L140773:
	rol eax, 0x10
L140776:
	test eax, 0x80808080
	je L1407b2
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1407b2
	test dl, 0x80
	jne L140794
	{load} mov al, dl
L140794:
	test dh, 0x80
	jne L14079b
	{load} mov ah, dh
L14079b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1407a8
	{load} mov al, dl
L1407a8:
	test dh, 0x80
	jne L1407af
	{load} mov ah, dh
L1407af:
	rol eax, 0x10
L1407b2:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140836
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1407fa
	test dl, 0x80
	jne L1407dc
	{load} mov al, dl
L1407dc:
	test dh, 0x80
	jne L1407e3
	{load} mov ah, dh
L1407e3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1407f0
	{load} mov al, dl
L1407f0:
	test dh, 0x80
	jne L1407f7
	{load} mov ah, dh
L1407f7:
	rol eax, 0x10
L1407fa:
	test eax, 0x80808080
	je L140836
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140836
	test dl, 0x80
	jne L140818
	{load} mov al, dl
L140818:
	test dh, 0x80
	jne L14081f
	{load} mov ah, dh
L14081f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14082c
	{load} mov al, dl
L14082c:
	test dh, 0x80
	jne L140833
	{load} mov ah, dh
L140833:
	rol eax, 0x10
L140836:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1408ba
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14087e
	test dl, 0x80
	jne L140860
	{load} mov al, dl
L140860:
	test dh, 0x80
	jne L140867
	{load} mov ah, dh
L140867:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140874
	{load} mov al, dl
L140874:
	test dh, 0x80
	jne L14087b
	{load} mov ah, dh
L14087b:
	rol eax, 0x10
L14087e:
	test eax, 0x80808080
	je L1408ba
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1408ba
	test dl, 0x80
	jne L14089c
	{load} mov al, dl
L14089c:
	test dh, 0x80
	jne L1408a3
	{load} mov ah, dh
L1408a3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1408b0
	{load} mov al, dl
L1408b0:
	test dh, 0x80
	jne L1408b7
	{load} mov ah, dh
L1408b7:
	rol eax, 0x10
L1408ba:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14093e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140902
	test dl, 0x80
	jne L1408e4
	{load} mov al, dl
L1408e4:
	test dh, 0x80
	jne L1408eb
	{load} mov ah, dh
L1408eb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1408f8
	{load} mov al, dl
L1408f8:
	test dh, 0x80
	jne L1408ff
	{load} mov ah, dh
L1408ff:
	rol eax, 0x10
L140902:
	test eax, 0x80808080
	je L14093e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14093e
	test dl, 0x80
	jne L140920
	{load} mov al, dl
L140920:
	test dh, 0x80
	jne L140927
	{load} mov ah, dh
L140927:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140934
	{load} mov al, dl
L140934:
	test dh, 0x80
	jne L14093b
	{load} mov ah, dh
L14093b:
	rol eax, 0x10
L14093e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1409c2
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140986
	test dl, 0x80
	jne L140968
	{load} mov al, dl
L140968:
	test dh, 0x80
	jne L14096f
	{load} mov ah, dh
L14096f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14097c
	{load} mov al, dl
L14097c:
	test dh, 0x80
	jne L140983
	{load} mov ah, dh
L140983:
	rol eax, 0x10
L140986:
	test eax, 0x80808080
	je L1409c2
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1409c2
	test dl, 0x80
	jne L1409a4
	{load} mov al, dl
L1409a4:
	test dh, 0x80
	jne L1409ab
	{load} mov ah, dh
L1409ab:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1409b8
	{load} mov al, dl
L1409b8:
	test dh, 0x80
	jne L1409bf
	{load} mov ah, dh
L1409bf:
	rol eax, 0x10
L1409c2:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140a46
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140a0a
	test dl, 0x80
	jne L1409ec
	{load} mov al, dl
L1409ec:
	test dh, 0x80
	jne L1409f3
	{load} mov ah, dh
L1409f3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140a00
	{load} mov al, dl
L140a00:
	test dh, 0x80
	jne L140a07
	{load} mov ah, dh
L140a07:
	rol eax, 0x10
L140a0a:
	test eax, 0x80808080
	je L140a46
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140a46
	test dl, 0x80
	jne L140a28
	{load} mov al, dl
L140a28:
	test dh, 0x80
	jne L140a2f
	{load} mov ah, dh
L140a2f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140a3c
	{load} mov al, dl
L140a3c:
	test dh, 0x80
	jne L140a43
	{load} mov ah, dh
L140a43:
	rol eax, 0x10
L140a46:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140aca
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140a8e
	test dl, 0x80
	jne L140a70
	{load} mov al, dl
L140a70:
	test dh, 0x80
	jne L140a77
	{load} mov ah, dh
L140a77:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140a84
	{load} mov al, dl
L140a84:
	test dh, 0x80
	jne L140a8b
	{load} mov ah, dh
L140a8b:
	rol eax, 0x10
L140a8e:
	test eax, 0x80808080
	je L140aca
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140aca
	test dl, 0x80
	jne L140aac
	{load} mov al, dl
L140aac:
	test dh, 0x80
	jne L140ab3
	{load} mov ah, dh
L140ab3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140ac0
	{load} mov al, dl
L140ac0:
	test dh, 0x80
	jne L140ac7
	{load} mov ah, dh
L140ac7:
	rol eax, 0x10
L140aca:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140b4e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140b12
	test dl, 0x80
	jne L140af4
	{load} mov al, dl
L140af4:
	test dh, 0x80
	jne L140afb
	{load} mov ah, dh
L140afb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140b08
	{load} mov al, dl
L140b08:
	test dh, 0x80
	jne L140b0f
	{load} mov ah, dh
L140b0f:
	rol eax, 0x10
L140b12:
	test eax, 0x80808080
	je L140b4e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140b4e
	test dl, 0x80
	jne L140b30
	{load} mov al, dl
L140b30:
	test dh, 0x80
	jne L140b37
	{load} mov ah, dh
L140b37:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140b44
	{load} mov al, dl
L140b44:
	test dh, 0x80
	jne L140b4b
	{load} mov ah, dh
L140b4b:
	rol eax, 0x10
L140b4e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140bd2
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140b96
	test dl, 0x80
	jne L140b78
	{load} mov al, dl
L140b78:
	test dh, 0x80
	jne L140b7f
	{load} mov ah, dh
L140b7f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140b8c
	{load} mov al, dl
L140b8c:
	test dh, 0x80
	jne L140b93
	{load} mov ah, dh
L140b93:
	rol eax, 0x10
L140b96:
	test eax, 0x80808080
	je L140bd2
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140bd2
	test dl, 0x80
	jne L140bb4
	{load} mov al, dl
L140bb4:
	test dh, 0x80
	jne L140bbb
	{load} mov ah, dh
L140bbb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140bc8
	{load} mov al, dl
L140bc8:
	test dh, 0x80
	jne L140bcf
	{load} mov ah, dh
L140bcf:
	rol eax, 0x10
L140bd2:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140c56
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140c1a
	test dl, 0x80
	jne L140bfc
	{load} mov al, dl
L140bfc:
	test dh, 0x80
	jne L140c03
	{load} mov ah, dh
L140c03:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140c10
	{load} mov al, dl
L140c10:
	test dh, 0x80
	jne L140c17
	{load} mov ah, dh
L140c17:
	rol eax, 0x10
L140c1a:
	test eax, 0x80808080
	je L140c56
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140c56
	test dl, 0x80
	jne L140c38
	{load} mov al, dl
L140c38:
	test dh, 0x80
	jne L140c3f
	{load} mov ah, dh
L140c3f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140c4c
	{load} mov al, dl
L140c4c:
	test dh, 0x80
	jne L140c53
	{load} mov ah, dh
L140c53:
	rol eax, 0x10
L140c56:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140cda
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140c9e
	test dl, 0x80
	jne L140c80
	{load} mov al, dl
L140c80:
	test dh, 0x80
	jne L140c87
	{load} mov ah, dh
L140c87:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140c94
	{load} mov al, dl
L140c94:
	test dh, 0x80
	jne L140c9b
	{load} mov ah, dh
L140c9b:
	rol eax, 0x10
L140c9e:
	test eax, 0x80808080
	je L140cda
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140cda
	test dl, 0x80
	jne L140cbc
	{load} mov al, dl
L140cbc:
	test dh, 0x80
	jne L140cc3
	{load} mov ah, dh
L140cc3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140cd0
	{load} mov al, dl
L140cd0:
	test dh, 0x80
	jne L140cd7
	{load} mov ah, dh
L140cd7:
	rol eax, 0x10
L140cda:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140d5e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140d22
	test dl, 0x80
	jne L140d04
	{load} mov al, dl
L140d04:
	test dh, 0x80
	jne L140d0b
	{load} mov ah, dh
L140d0b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140d18
	{load} mov al, dl
L140d18:
	test dh, 0x80
	jne L140d1f
	{load} mov ah, dh
L140d1f:
	rol eax, 0x10
L140d22:
	test eax, 0x80808080
	je L140d5e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140d5e
	test dl, 0x80
	jne L140d40
	{load} mov al, dl
L140d40:
	test dh, 0x80
	jne L140d47
	{load} mov ah, dh
L140d47:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140d54
	{load} mov al, dl
L140d54:
	test dh, 0x80
	jne L140d5b
	{load} mov ah, dh
L140d5b:
	rol eax, 0x10
L140d5e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140de2
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140da6
	test dl, 0x80
	jne L140d88
	{load} mov al, dl
L140d88:
	test dh, 0x80
	jne L140d8f
	{load} mov ah, dh
L140d8f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140d9c
	{load} mov al, dl
L140d9c:
	test dh, 0x80
	jne L140da3
	{load} mov ah, dh
L140da3:
	rol eax, 0x10
L140da6:
	test eax, 0x80808080
	je L140de2
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140de2
	test dl, 0x80
	jne L140dc4
	{load} mov al, dl
L140dc4:
	test dh, 0x80
	jne L140dcb
	{load} mov ah, dh
L140dcb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140dd8
	{load} mov al, dl
L140dd8:
	test dh, 0x80
	jne L140ddf
	{load} mov ah, dh
L140ddf:
	rol eax, 0x10
L140de2:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140e66
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140e2a
	test dl, 0x80
	jne L140e0c
	{load} mov al, dl
L140e0c:
	test dh, 0x80
	jne L140e13
	{load} mov ah, dh
L140e13:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140e20
	{load} mov al, dl
L140e20:
	test dh, 0x80
	jne L140e27
	{load} mov ah, dh
L140e27:
	rol eax, 0x10
L140e2a:
	test eax, 0x80808080
	je L140e66
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140e66
	test dl, 0x80
	jne L140e48
	{load} mov al, dl
L140e48:
	test dh, 0x80
	jne L140e4f
	{load} mov ah, dh
L140e4f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140e5c
	{load} mov al, dl
L140e5c:
	test dh, 0x80
	jne L140e63
	{load} mov ah, dh
L140e63:
	rol eax, 0x10
L140e66:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140eea
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140eae
	test dl, 0x80
	jne L140e90
	{load} mov al, dl
L140e90:
	test dh, 0x80
	jne L140e97
	{load} mov ah, dh
L140e97:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140ea4
	{load} mov al, dl
L140ea4:
	test dh, 0x80
	jne L140eab
	{load} mov ah, dh
L140eab:
	rol eax, 0x10
L140eae:
	test eax, 0x80808080
	je L140eea
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140eea
	test dl, 0x80
	jne L140ecc
	{load} mov al, dl
L140ecc:
	test dh, 0x80
	jne L140ed3
	{load} mov ah, dh
L140ed3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140ee0
	{load} mov al, dl
L140ee0:
	test dh, 0x80
	jne L140ee7
	{load} mov ah, dh
L140ee7:
	rol eax, 0x10
L140eea:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140f6e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140f32
	test dl, 0x80
	jne L140f14
	{load} mov al, dl
L140f14:
	test dh, 0x80
	jne L140f1b
	{load} mov ah, dh
L140f1b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140f28
	{load} mov al, dl
L140f28:
	test dh, 0x80
	jne L140f2f
	{load} mov ah, dh
L140f2f:
	rol eax, 0x10
L140f32:
	test eax, 0x80808080
	je L140f6e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140f6e
	test dl, 0x80
	jne L140f50
	{load} mov al, dl
L140f50:
	test dh, 0x80
	jne L140f57
	{load} mov ah, dh
L140f57:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140f64
	{load} mov al, dl
L140f64:
	test dh, 0x80
	jne L140f6b
	{load} mov ah, dh
L140f6b:
	rol eax, 0x10
L140f6e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L140ff2
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L140fb6
	test dl, 0x80
	jne L140f98
	{load} mov al, dl
L140f98:
	test dh, 0x80
	jne L140f9f
	{load} mov ah, dh
L140f9f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140fac
	{load} mov al, dl
L140fac:
	test dh, 0x80
	jne L140fb3
	{load} mov ah, dh
L140fb3:
	rol eax, 0x10
L140fb6:
	test eax, 0x80808080
	je L140ff2
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L140ff2
	test dl, 0x80
	jne L140fd4
	{load} mov al, dl
L140fd4:
	test dh, 0x80
	jne L140fdb
	{load} mov ah, dh
L140fdb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L140fe8
	{load} mov al, dl
L140fe8:
	test dh, 0x80
	jne L140fef
	{load} mov ah, dh
L140fef:
	rol eax, 0x10
L140ff2:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141076
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14103a
	test dl, 0x80
	jne L14101c
	{load} mov al, dl
L14101c:
	test dh, 0x80
	jne L141023
	{load} mov ah, dh
L141023:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141030
	{load} mov al, dl
L141030:
	test dh, 0x80
	jne L141037
	{load} mov ah, dh
L141037:
	rol eax, 0x10
L14103a:
	test eax, 0x80808080
	je L141076
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141076
	test dl, 0x80
	jne L141058
	{load} mov al, dl
L141058:
	test dh, 0x80
	jne L14105f
	{load} mov ah, dh
L14105f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14106c
	{load} mov al, dl
L14106c:
	test dh, 0x80
	jne L141073
	{load} mov ah, dh
L141073:
	rol eax, 0x10
L141076:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1410fa
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1410be
	test dl, 0x80
	jne L1410a0
	{load} mov al, dl
L1410a0:
	test dh, 0x80
	jne L1410a7
	{load} mov ah, dh
L1410a7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1410b4
	{load} mov al, dl
L1410b4:
	test dh, 0x80
	jne L1410bb
	{load} mov ah, dh
L1410bb:
	rol eax, 0x10
L1410be:
	test eax, 0x80808080
	je L1410fa
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1410fa
	test dl, 0x80
	jne L1410dc
	{load} mov al, dl
L1410dc:
	test dh, 0x80
	jne L1410e3
	{load} mov ah, dh
L1410e3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1410f0
	{load} mov al, dl
L1410f0:
	test dh, 0x80
	jne L1410f7
	{load} mov ah, dh
L1410f7:
	rol eax, 0x10
L1410fa:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14117e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141142
	test dl, 0x80
	jne L141124
	{load} mov al, dl
L141124:
	test dh, 0x80
	jne L14112b
	{load} mov ah, dh
L14112b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141138
	{load} mov al, dl
L141138:
	test dh, 0x80
	jne L14113f
	{load} mov ah, dh
L14113f:
	rol eax, 0x10
L141142:
	test eax, 0x80808080
	je L14117e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14117e
	test dl, 0x80
	jne L141160
	{load} mov al, dl
L141160:
	test dh, 0x80
	jne L141167
	{load} mov ah, dh
L141167:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141174
	{load} mov al, dl
L141174:
	test dh, 0x80
	jne L14117b
	{load} mov ah, dh
L14117b:
	rol eax, 0x10
L14117e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141202
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1411c6
	test dl, 0x80
	jne L1411a8
	{load} mov al, dl
L1411a8:
	test dh, 0x80
	jne L1411af
	{load} mov ah, dh
L1411af:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1411bc
	{load} mov al, dl
L1411bc:
	test dh, 0x80
	jne L1411c3
	{load} mov ah, dh
L1411c3:
	rol eax, 0x10
L1411c6:
	test eax, 0x80808080
	je L141202
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141202
	test dl, 0x80
	jne L1411e4
	{load} mov al, dl
L1411e4:
	test dh, 0x80
	jne L1411eb
	{load} mov ah, dh
L1411eb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1411f8
	{load} mov al, dl
L1411f8:
	test dh, 0x80
	jne L1411ff
	{load} mov ah, dh
L1411ff:
	rol eax, 0x10
L141202:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141286
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14124a
	test dl, 0x80
	jne L14122c
	{load} mov al, dl
L14122c:
	test dh, 0x80
	jne L141233
	{load} mov ah, dh
L141233:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141240
	{load} mov al, dl
L141240:
	test dh, 0x80
	jne L141247
	{load} mov ah, dh
L141247:
	rol eax, 0x10
L14124a:
	test eax, 0x80808080
	je L141286
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141286
	test dl, 0x80
	jne L141268
	{load} mov al, dl
L141268:
	test dh, 0x80
	jne L14126f
	{load} mov ah, dh
L14126f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14127c
	{load} mov al, dl
L14127c:
	test dh, 0x80
	jne L141283
	{load} mov ah, dh
L141283:
	rol eax, 0x10
L141286:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14130a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1412ce
	test dl, 0x80
	jne L1412b0
	{load} mov al, dl
L1412b0:
	test dh, 0x80
	jne L1412b7
	{load} mov ah, dh
L1412b7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1412c4
	{load} mov al, dl
L1412c4:
	test dh, 0x80
	jne L1412cb
	{load} mov ah, dh
L1412cb:
	rol eax, 0x10
L1412ce:
	test eax, 0x80808080
	je L14130a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14130a
	test dl, 0x80
	jne L1412ec
	{load} mov al, dl
L1412ec:
	test dh, 0x80
	jne L1412f3
	{load} mov ah, dh
L1412f3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141300
	{load} mov al, dl
L141300:
	test dh, 0x80
	jne L141307
	{load} mov ah, dh
L141307:
	rol eax, 0x10
L14130a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14138e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141352
	test dl, 0x80
	jne L141334
	{load} mov al, dl
L141334:
	test dh, 0x80
	jne L14133b
	{load} mov ah, dh
L14133b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141348
	{load} mov al, dl
L141348:
	test dh, 0x80
	jne L14134f
	{load} mov ah, dh
L14134f:
	rol eax, 0x10
L141352:
	test eax, 0x80808080
	je L14138e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14138e
	test dl, 0x80
	jne L141370
	{load} mov al, dl
L141370:
	test dh, 0x80
	jne L141377
	{load} mov ah, dh
L141377:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141384
	{load} mov al, dl
L141384:
	test dh, 0x80
	jne L14138b
	{load} mov ah, dh
L14138b:
	rol eax, 0x10
L14138e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141412
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1413d6
	test dl, 0x80
	jne L1413b8
	{load} mov al, dl
L1413b8:
	test dh, 0x80
	jne L1413bf
	{load} mov ah, dh
L1413bf:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1413cc
	{load} mov al, dl
L1413cc:
	test dh, 0x80
	jne L1413d3
	{load} mov ah, dh
L1413d3:
	rol eax, 0x10
L1413d6:
	test eax, 0x80808080
	je L141412
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141412
	test dl, 0x80
	jne L1413f4
	{load} mov al, dl
L1413f4:
	test dh, 0x80
	jne L1413fb
	{load} mov ah, dh
L1413fb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141408
	{load} mov al, dl
L141408:
	test dh, 0x80
	jne L14140f
	{load} mov ah, dh
L14140f:
	rol eax, 0x10
L141412:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141496
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14145a
	test dl, 0x80
	jne L14143c
	{load} mov al, dl
L14143c:
	test dh, 0x80
	jne L141443
	{load} mov ah, dh
L141443:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141450
	{load} mov al, dl
L141450:
	test dh, 0x80
	jne L141457
	{load} mov ah, dh
L141457:
	rol eax, 0x10
L14145a:
	test eax, 0x80808080
	je L141496
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141496
	test dl, 0x80
	jne L141478
	{load} mov al, dl
L141478:
	test dh, 0x80
	jne L14147f
	{load} mov ah, dh
L14147f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14148c
	{load} mov al, dl
L14148c:
	test dh, 0x80
	jne L141493
	{load} mov ah, dh
L141493:
	rol eax, 0x10
L141496:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14151a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1414de
	test dl, 0x80
	jne L1414c0
	{load} mov al, dl
L1414c0:
	test dh, 0x80
	jne L1414c7
	{load} mov ah, dh
L1414c7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1414d4
	{load} mov al, dl
L1414d4:
	test dh, 0x80
	jne L1414db
	{load} mov ah, dh
L1414db:
	rol eax, 0x10
L1414de:
	test eax, 0x80808080
	je L14151a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14151a
	test dl, 0x80
	jne L1414fc
	{load} mov al, dl
L1414fc:
	test dh, 0x80
	jne L141503
	{load} mov ah, dh
L141503:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141510
	{load} mov al, dl
L141510:
	test dh, 0x80
	jne L141517
	{load} mov ah, dh
L141517:
	rol eax, 0x10
L14151a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14159e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141562
	test dl, 0x80
	jne L141544
	{load} mov al, dl
L141544:
	test dh, 0x80
	jne L14154b
	{load} mov ah, dh
L14154b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141558
	{load} mov al, dl
L141558:
	test dh, 0x80
	jne L14155f
	{load} mov ah, dh
L14155f:
	rol eax, 0x10
L141562:
	test eax, 0x80808080
	je L14159e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14159e
	test dl, 0x80
	jne L141580
	{load} mov al, dl
L141580:
	test dh, 0x80
	jne L141587
	{load} mov ah, dh
L141587:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141594
	{load} mov al, dl
L141594:
	test dh, 0x80
	jne L14159b
	{load} mov ah, dh
L14159b:
	rol eax, 0x10
L14159e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141622
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1415e6
	test dl, 0x80
	jne L1415c8
	{load} mov al, dl
L1415c8:
	test dh, 0x80
	jne L1415cf
	{load} mov ah, dh
L1415cf:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1415dc
	{load} mov al, dl
L1415dc:
	test dh, 0x80
	jne L1415e3
	{load} mov ah, dh
L1415e3:
	rol eax, 0x10
L1415e6:
	test eax, 0x80808080
	je L141622
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141622
	test dl, 0x80
	jne L141604
	{load} mov al, dl
L141604:
	test dh, 0x80
	jne L14160b
	{load} mov ah, dh
L14160b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141618
	{load} mov al, dl
L141618:
	test dh, 0x80
	jne L14161f
	{load} mov ah, dh
L14161f:
	rol eax, 0x10
L141622:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1416a6
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14166a
	test dl, 0x80
	jne L14164c
	{load} mov al, dl
L14164c:
	test dh, 0x80
	jne L141653
	{load} mov ah, dh
L141653:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141660
	{load} mov al, dl
L141660:
	test dh, 0x80
	jne L141667
	{load} mov ah, dh
L141667:
	rol eax, 0x10
L14166a:
	test eax, 0x80808080
	je L1416a6
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1416a6
	test dl, 0x80
	jne L141688
	{load} mov al, dl
L141688:
	test dh, 0x80
	jne L14168f
	{load} mov ah, dh
L14168f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14169c
	{load} mov al, dl
L14169c:
	test dh, 0x80
	jne L1416a3
	{load} mov ah, dh
L1416a3:
	rol eax, 0x10
L1416a6:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14172a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1416ee
	test dl, 0x80
	jne L1416d0
	{load} mov al, dl
L1416d0:
	test dh, 0x80
	jne L1416d7
	{load} mov ah, dh
L1416d7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1416e4
	{load} mov al, dl
L1416e4:
	test dh, 0x80
	jne L1416eb
	{load} mov ah, dh
L1416eb:
	rol eax, 0x10
L1416ee:
	test eax, 0x80808080
	je L14172a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14172a
	test dl, 0x80
	jne L14170c
	{load} mov al, dl
L14170c:
	test dh, 0x80
	jne L141713
	{load} mov ah, dh
L141713:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141720
	{load} mov al, dl
L141720:
	test dh, 0x80
	jne L141727
	{load} mov ah, dh
L141727:
	rol eax, 0x10
L14172a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1417ae
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141772
	test dl, 0x80
	jne L141754
	{load} mov al, dl
L141754:
	test dh, 0x80
	jne L14175b
	{load} mov ah, dh
L14175b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141768
	{load} mov al, dl
L141768:
	test dh, 0x80
	jne L14176f
	{load} mov ah, dh
L14176f:
	rol eax, 0x10
L141772:
	test eax, 0x80808080
	je L1417ae
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1417ae
	test dl, 0x80
	jne L141790
	{load} mov al, dl
L141790:
	test dh, 0x80
	jne L141797
	{load} mov ah, dh
L141797:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1417a4
	{load} mov al, dl
L1417a4:
	test dh, 0x80
	jne L1417ab
	{load} mov ah, dh
L1417ab:
	rol eax, 0x10
L1417ae:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141832
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1417f6
	test dl, 0x80
	jne L1417d8
	{load} mov al, dl
L1417d8:
	test dh, 0x80
	jne L1417df
	{load} mov ah, dh
L1417df:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1417ec
	{load} mov al, dl
L1417ec:
	test dh, 0x80
	jne L1417f3
	{load} mov ah, dh
L1417f3:
	rol eax, 0x10
L1417f6:
	test eax, 0x80808080
	je L141832
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141832
	test dl, 0x80
	jne L141814
	{load} mov al, dl
L141814:
	test dh, 0x80
	jne L14181b
	{load} mov ah, dh
L14181b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141828
	{load} mov al, dl
L141828:
	test dh, 0x80
	jne L14182f
	{load} mov ah, dh
L14182f:
	rol eax, 0x10
L141832:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1418b6
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14187a
	test dl, 0x80
	jne L14185c
	{load} mov al, dl
L14185c:
	test dh, 0x80
	jne L141863
	{load} mov ah, dh
L141863:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141870
	{load} mov al, dl
L141870:
	test dh, 0x80
	jne L141877
	{load} mov ah, dh
L141877:
	rol eax, 0x10
L14187a:
	test eax, 0x80808080
	je L1418b6
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1418b6
	test dl, 0x80
	jne L141898
	{load} mov al, dl
L141898:
	test dh, 0x80
	jne L14189f
	{load} mov ah, dh
L14189f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1418ac
	{load} mov al, dl
L1418ac:
	test dh, 0x80
	jne L1418b3
	{load} mov ah, dh
L1418b3:
	rol eax, 0x10
L1418b6:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14193a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1418fe
	test dl, 0x80
	jne L1418e0
	{load} mov al, dl
L1418e0:
	test dh, 0x80
	jne L1418e7
	{load} mov ah, dh
L1418e7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1418f4
	{load} mov al, dl
L1418f4:
	test dh, 0x80
	jne L1418fb
	{load} mov ah, dh
L1418fb:
	rol eax, 0x10
L1418fe:
	test eax, 0x80808080
	je L14193a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14193a
	test dl, 0x80
	jne L14191c
	{load} mov al, dl
L14191c:
	test dh, 0x80
	jne L141923
	{load} mov ah, dh
L141923:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141930
	{load} mov al, dl
L141930:
	test dh, 0x80
	jne L141937
	{load} mov ah, dh
L141937:
	rol eax, 0x10
L14193a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1419be
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141982
	test dl, 0x80
	jne L141964
	{load} mov al, dl
L141964:
	test dh, 0x80
	jne L14196b
	{load} mov ah, dh
L14196b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141978
	{load} mov al, dl
L141978:
	test dh, 0x80
	jne L14197f
	{load} mov ah, dh
L14197f:
	rol eax, 0x10
L141982:
	test eax, 0x80808080
	je L1419be
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1419be
	test dl, 0x80
	jne L1419a0
	{load} mov al, dl
L1419a0:
	test dh, 0x80
	jne L1419a7
	{load} mov ah, dh
L1419a7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1419b4
	{load} mov al, dl
L1419b4:
	test dh, 0x80
	jne L1419bb
	{load} mov ah, dh
L1419bb:
	rol eax, 0x10
L1419be:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141a42
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141a06
	test dl, 0x80
	jne L1419e8
	{load} mov al, dl
L1419e8:
	test dh, 0x80
	jne L1419ef
	{load} mov ah, dh
L1419ef:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1419fc
	{load} mov al, dl
L1419fc:
	test dh, 0x80
	jne L141a03
	{load} mov ah, dh
L141a03:
	rol eax, 0x10
L141a06:
	test eax, 0x80808080
	je L141a42
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141a42
	test dl, 0x80
	jne L141a24
	{load} mov al, dl
L141a24:
	test dh, 0x80
	jne L141a2b
	{load} mov ah, dh
L141a2b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141a38
	{load} mov al, dl
L141a38:
	test dh, 0x80
	jne L141a3f
	{load} mov ah, dh
L141a3f:
	rol eax, 0x10
L141a42:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141ac6
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141a8a
	test dl, 0x80
	jne L141a6c
	{load} mov al, dl
L141a6c:
	test dh, 0x80
	jne L141a73
	{load} mov ah, dh
L141a73:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141a80
	{load} mov al, dl
L141a80:
	test dh, 0x80
	jne L141a87
	{load} mov ah, dh
L141a87:
	rol eax, 0x10
L141a8a:
	test eax, 0x80808080
	je L141ac6
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141ac6
	test dl, 0x80
	jne L141aa8
	{load} mov al, dl
L141aa8:
	test dh, 0x80
	jne L141aaf
	{load} mov ah, dh
L141aaf:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141abc
	{load} mov al, dl
L141abc:
	test dh, 0x80
	jne L141ac3
	{load} mov ah, dh
L141ac3:
	rol eax, 0x10
L141ac6:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141b4a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141b0e
	test dl, 0x80
	jne L141af0
	{load} mov al, dl
L141af0:
	test dh, 0x80
	jne L141af7
	{load} mov ah, dh
L141af7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141b04
	{load} mov al, dl
L141b04:
	test dh, 0x80
	jne L141b0b
	{load} mov ah, dh
L141b0b:
	rol eax, 0x10
L141b0e:
	test eax, 0x80808080
	je L141b4a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141b4a
	test dl, 0x80
	jne L141b2c
	{load} mov al, dl
L141b2c:
	test dh, 0x80
	jne L141b33
	{load} mov ah, dh
L141b33:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141b40
	{load} mov al, dl
L141b40:
	test dh, 0x80
	jne L141b47
	{load} mov ah, dh
L141b47:
	rol eax, 0x10
L141b4a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141bce
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141b92
	test dl, 0x80
	jne L141b74
	{load} mov al, dl
L141b74:
	test dh, 0x80
	jne L141b7b
	{load} mov ah, dh
L141b7b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141b88
	{load} mov al, dl
L141b88:
	test dh, 0x80
	jne L141b8f
	{load} mov ah, dh
L141b8f:
	rol eax, 0x10
L141b92:
	test eax, 0x80808080
	je L141bce
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141bce
	test dl, 0x80
	jne L141bb0
	{load} mov al, dl
L141bb0:
	test dh, 0x80
	jne L141bb7
	{load} mov ah, dh
L141bb7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141bc4
	{load} mov al, dl
L141bc4:
	test dh, 0x80
	jne L141bcb
	{load} mov ah, dh
L141bcb:
	rol eax, 0x10
L141bce:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141c52
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141c16
	test dl, 0x80
	jne L141bf8
	{load} mov al, dl
L141bf8:
	test dh, 0x80
	jne L141bff
	{load} mov ah, dh
L141bff:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141c0c
	{load} mov al, dl
L141c0c:
	test dh, 0x80
	jne L141c13
	{load} mov ah, dh
L141c13:
	rol eax, 0x10
L141c16:
	test eax, 0x80808080
	je L141c52
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141c52
	test dl, 0x80
	jne L141c34
	{load} mov al, dl
L141c34:
	test dh, 0x80
	jne L141c3b
	{load} mov ah, dh
L141c3b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141c48
	{load} mov al, dl
L141c48:
	test dh, 0x80
	jne L141c4f
	{load} mov ah, dh
L141c4f:
	rol eax, 0x10
L141c52:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141cd6
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141c9a
	test dl, 0x80
	jne L141c7c
	{load} mov al, dl
L141c7c:
	test dh, 0x80
	jne L141c83
	{load} mov ah, dh
L141c83:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141c90
	{load} mov al, dl
L141c90:
	test dh, 0x80
	jne L141c97
	{load} mov ah, dh
L141c97:
	rol eax, 0x10
L141c9a:
	test eax, 0x80808080
	je L141cd6
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141cd6
	test dl, 0x80
	jne L141cb8
	{load} mov al, dl
L141cb8:
	test dh, 0x80
	jne L141cbf
	{load} mov ah, dh
L141cbf:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141ccc
	{load} mov al, dl
L141ccc:
	test dh, 0x80
	jne L141cd3
	{load} mov ah, dh
L141cd3:
	rol eax, 0x10
L141cd6:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141d5a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141d1e
	test dl, 0x80
	jne L141d00
	{load} mov al, dl
L141d00:
	test dh, 0x80
	jne L141d07
	{load} mov ah, dh
L141d07:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141d14
	{load} mov al, dl
L141d14:
	test dh, 0x80
	jne L141d1b
	{load} mov ah, dh
L141d1b:
	rol eax, 0x10
L141d1e:
	test eax, 0x80808080
	je L141d5a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141d5a
	test dl, 0x80
	jne L141d3c
	{load} mov al, dl
L141d3c:
	test dh, 0x80
	jne L141d43
	{load} mov ah, dh
L141d43:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141d50
	{load} mov al, dl
L141d50:
	test dh, 0x80
	jne L141d57
	{load} mov ah, dh
L141d57:
	rol eax, 0x10
L141d5a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141dde
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141da2
	test dl, 0x80
	jne L141d84
	{load} mov al, dl
L141d84:
	test dh, 0x80
	jne L141d8b
	{load} mov ah, dh
L141d8b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141d98
	{load} mov al, dl
L141d98:
	test dh, 0x80
	jne L141d9f
	{load} mov ah, dh
L141d9f:
	rol eax, 0x10
L141da2:
	test eax, 0x80808080
	je L141dde
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141dde
	test dl, 0x80
	jne L141dc0
	{load} mov al, dl
L141dc0:
	test dh, 0x80
	jne L141dc7
	{load} mov ah, dh
L141dc7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141dd4
	{load} mov al, dl
L141dd4:
	test dh, 0x80
	jne L141ddb
	{load} mov ah, dh
L141ddb:
	rol eax, 0x10
L141dde:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141e62
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141e26
	test dl, 0x80
	jne L141e08
	{load} mov al, dl
L141e08:
	test dh, 0x80
	jne L141e0f
	{load} mov ah, dh
L141e0f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141e1c
	{load} mov al, dl
L141e1c:
	test dh, 0x80
	jne L141e23
	{load} mov ah, dh
L141e23:
	rol eax, 0x10
L141e26:
	test eax, 0x80808080
	je L141e62
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141e62
	test dl, 0x80
	jne L141e44
	{load} mov al, dl
L141e44:
	test dh, 0x80
	jne L141e4b
	{load} mov ah, dh
L141e4b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141e58
	{load} mov al, dl
L141e58:
	test dh, 0x80
	jne L141e5f
	{load} mov ah, dh
L141e5f:
	rol eax, 0x10
L141e62:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141ee6
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141eaa
	test dl, 0x80
	jne L141e8c
	{load} mov al, dl
L141e8c:
	test dh, 0x80
	jne L141e93
	{load} mov ah, dh
L141e93:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141ea0
	{load} mov al, dl
L141ea0:
	test dh, 0x80
	jne L141ea7
	{load} mov ah, dh
L141ea7:
	rol eax, 0x10
L141eaa:
	test eax, 0x80808080
	je L141ee6
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141ee6
	test dl, 0x80
	jne L141ec8
	{load} mov al, dl
L141ec8:
	test dh, 0x80
	jne L141ecf
	{load} mov ah, dh
L141ecf:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141edc
	{load} mov al, dl
L141edc:
	test dh, 0x80
	jne L141ee3
	{load} mov ah, dh
L141ee3:
	rol eax, 0x10
L141ee6:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141f6a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141f2e
	test dl, 0x80
	jne L141f10
	{load} mov al, dl
L141f10:
	test dh, 0x80
	jne L141f17
	{load} mov ah, dh
L141f17:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141f24
	{load} mov al, dl
L141f24:
	test dh, 0x80
	jne L141f2b
	{load} mov ah, dh
L141f2b:
	rol eax, 0x10
L141f2e:
	test eax, 0x80808080
	je L141f6a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141f6a
	test dl, 0x80
	jne L141f4c
	{load} mov al, dl
L141f4c:
	test dh, 0x80
	jne L141f53
	{load} mov ah, dh
L141f53:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141f60
	{load} mov al, dl
L141f60:
	test dh, 0x80
	jne L141f67
	{load} mov ah, dh
L141f67:
	rol eax, 0x10
L141f6a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L141fee
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L141fb2
	test dl, 0x80
	jne L141f94
	{load} mov al, dl
L141f94:
	test dh, 0x80
	jne L141f9b
	{load} mov ah, dh
L141f9b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141fa8
	{load} mov al, dl
L141fa8:
	test dh, 0x80
	jne L141faf
	{load} mov ah, dh
L141faf:
	rol eax, 0x10
L141fb2:
	test eax, 0x80808080
	je L141fee
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L141fee
	test dl, 0x80
	jne L141fd0
	{load} mov al, dl
L141fd0:
	test dh, 0x80
	jne L141fd7
	{load} mov ah, dh
L141fd7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L141fe4
	{load} mov al, dl
L141fe4:
	test dh, 0x80
	jne L141feb
	{load} mov ah, dh
L141feb:
	rol eax, 0x10
L141fee:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142072
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142036
	test dl, 0x80
	jne L142018
	{load} mov al, dl
L142018:
	test dh, 0x80
	jne L14201f
	{load} mov ah, dh
L14201f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14202c
	{load} mov al, dl
L14202c:
	test dh, 0x80
	jne L142033
	{load} mov ah, dh
L142033:
	rol eax, 0x10
L142036:
	test eax, 0x80808080
	je L142072
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142072
	test dl, 0x80
	jne L142054
	{load} mov al, dl
L142054:
	test dh, 0x80
	jne L14205b
	{load} mov ah, dh
L14205b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142068
	{load} mov al, dl
L142068:
	test dh, 0x80
	jne L14206f
	{load} mov ah, dh
L14206f:
	rol eax, 0x10
L142072:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1420f6
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1420ba
	test dl, 0x80
	jne L14209c
	{load} mov al, dl
L14209c:
	test dh, 0x80
	jne L1420a3
	{load} mov ah, dh
L1420a3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1420b0
	{load} mov al, dl
L1420b0:
	test dh, 0x80
	jne L1420b7
	{load} mov ah, dh
L1420b7:
	rol eax, 0x10
L1420ba:
	test eax, 0x80808080
	je L1420f6
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1420f6
	test dl, 0x80
	jne L1420d8
	{load} mov al, dl
L1420d8:
	test dh, 0x80
	jne L1420df
	{load} mov ah, dh
L1420df:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1420ec
	{load} mov al, dl
L1420ec:
	test dh, 0x80
	jne L1420f3
	{load} mov ah, dh
L1420f3:
	rol eax, 0x10
L1420f6:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14217a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14213e
	test dl, 0x80
	jne L142120
	{load} mov al, dl
L142120:
	test dh, 0x80
	jne L142127
	{load} mov ah, dh
L142127:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142134
	{load} mov al, dl
L142134:
	test dh, 0x80
	jne L14213b
	{load} mov ah, dh
L14213b:
	rol eax, 0x10
L14213e:
	test eax, 0x80808080
	je L14217a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14217a
	test dl, 0x80
	jne L14215c
	{load} mov al, dl
L14215c:
	test dh, 0x80
	jne L142163
	{load} mov ah, dh
L142163:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142170
	{load} mov al, dl
L142170:
	test dh, 0x80
	jne L142177
	{load} mov ah, dh
L142177:
	rol eax, 0x10
L14217a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1421fe
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1421c2
	test dl, 0x80
	jne L1421a4
	{load} mov al, dl
L1421a4:
	test dh, 0x80
	jne L1421ab
	{load} mov ah, dh
L1421ab:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1421b8
	{load} mov al, dl
L1421b8:
	test dh, 0x80
	jne L1421bf
	{load} mov ah, dh
L1421bf:
	rol eax, 0x10
L1421c2:
	test eax, 0x80808080
	je L1421fe
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1421fe
	test dl, 0x80
	jne L1421e0
	{load} mov al, dl
L1421e0:
	test dh, 0x80
	jne L1421e7
	{load} mov ah, dh
L1421e7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1421f4
	{load} mov al, dl
L1421f4:
	test dh, 0x80
	jne L1421fb
	{load} mov ah, dh
L1421fb:
	rol eax, 0x10
L1421fe:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142282
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142246
	test dl, 0x80
	jne L142228
	{load} mov al, dl
L142228:
	test dh, 0x80
	jne L14222f
	{load} mov ah, dh
L14222f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14223c
	{load} mov al, dl
L14223c:
	test dh, 0x80
	jne L142243
	{load} mov ah, dh
L142243:
	rol eax, 0x10
L142246:
	test eax, 0x80808080
	je L142282
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142282
	test dl, 0x80
	jne L142264
	{load} mov al, dl
L142264:
	test dh, 0x80
	jne L14226b
	{load} mov ah, dh
L14226b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142278
	{load} mov al, dl
L142278:
	test dh, 0x80
	jne L14227f
	{load} mov ah, dh
L14227f:
	rol eax, 0x10
L142282:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142306
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1422ca
	test dl, 0x80
	jne L1422ac
	{load} mov al, dl
L1422ac:
	test dh, 0x80
	jne L1422b3
	{load} mov ah, dh
L1422b3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1422c0
	{load} mov al, dl
L1422c0:
	test dh, 0x80
	jne L1422c7
	{load} mov ah, dh
L1422c7:
	rol eax, 0x10
L1422ca:
	test eax, 0x80808080
	je L142306
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142306
	test dl, 0x80
	jne L1422e8
	{load} mov al, dl
L1422e8:
	test dh, 0x80
	jne L1422ef
	{load} mov ah, dh
L1422ef:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1422fc
	{load} mov al, dl
L1422fc:
	test dh, 0x80
	jne L142303
	{load} mov ah, dh
L142303:
	rol eax, 0x10
L142306:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14238a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14234e
	test dl, 0x80
	jne L142330
	{load} mov al, dl
L142330:
	test dh, 0x80
	jne L142337
	{load} mov ah, dh
L142337:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142344
	{load} mov al, dl
L142344:
	test dh, 0x80
	jne L14234b
	{load} mov ah, dh
L14234b:
	rol eax, 0x10
L14234e:
	test eax, 0x80808080
	je L14238a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14238a
	test dl, 0x80
	jne L14236c
	{load} mov al, dl
L14236c:
	test dh, 0x80
	jne L142373
	{load} mov ah, dh
L142373:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142380
	{load} mov al, dl
L142380:
	test dh, 0x80
	jne L142387
	{load} mov ah, dh
L142387:
	rol eax, 0x10
L14238a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14240e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1423d2
	test dl, 0x80
	jne L1423b4
	{load} mov al, dl
L1423b4:
	test dh, 0x80
	jne L1423bb
	{load} mov ah, dh
L1423bb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1423c8
	{load} mov al, dl
L1423c8:
	test dh, 0x80
	jne L1423cf
	{load} mov ah, dh
L1423cf:
	rol eax, 0x10
L1423d2:
	test eax, 0x80808080
	je L14240e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14240e
	test dl, 0x80
	jne L1423f0
	{load} mov al, dl
L1423f0:
	test dh, 0x80
	jne L1423f7
	{load} mov ah, dh
L1423f7:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142404
	{load} mov al, dl
L142404:
	test dh, 0x80
	jne L14240b
	{load} mov ah, dh
L14240b:
	rol eax, 0x10
L14240e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142492
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142456
	test dl, 0x80
	jne L142438
	{load} mov al, dl
L142438:
	test dh, 0x80
	jne L14243f
	{load} mov ah, dh
L14243f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14244c
	{load} mov al, dl
L14244c:
	test dh, 0x80
	jne L142453
	{load} mov ah, dh
L142453:
	rol eax, 0x10
L142456:
	test eax, 0x80808080
	je L142492
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142492
	test dl, 0x80
	jne L142474
	{load} mov al, dl
L142474:
	test dh, 0x80
	jne L14247b
	{load} mov ah, dh
L14247b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142488
	{load} mov al, dl
L142488:
	test dh, 0x80
	jne L14248f
	{load} mov ah, dh
L14248f:
	rol eax, 0x10
L142492:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142516
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1424da
	test dl, 0x80
	jne L1424bc
	{load} mov al, dl
L1424bc:
	test dh, 0x80
	jne L1424c3
	{load} mov ah, dh
L1424c3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1424d0
	{load} mov al, dl
L1424d0:
	test dh, 0x80
	jne L1424d7
	{load} mov ah, dh
L1424d7:
	rol eax, 0x10
L1424da:
	test eax, 0x80808080
	je L142516
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142516
	test dl, 0x80
	jne L1424f8
	{load} mov al, dl
L1424f8:
	test dh, 0x80
	jne L1424ff
	{load} mov ah, dh
L1424ff:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14250c
	{load} mov al, dl
L14250c:
	test dh, 0x80
	jne L142513
	{load} mov ah, dh
L142513:
	rol eax, 0x10
L142516:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14259a
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14255e
	test dl, 0x80
	jne L142540
	{load} mov al, dl
L142540:
	test dh, 0x80
	jne L142547
	{load} mov ah, dh
L142547:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142554
	{load} mov al, dl
L142554:
	test dh, 0x80
	jne L14255b
	{load} mov ah, dh
L14255b:
	rol eax, 0x10
L14255e:
	test eax, 0x80808080
	je L14259a
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14259a
	test dl, 0x80
	jne L14257c
	{load} mov al, dl
L14257c:
	test dh, 0x80
	jne L142583
	{load} mov ah, dh
L142583:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142590
	{load} mov al, dl
L142590:
	test dh, 0x80
	jne L142597
	{load} mov ah, dh
L142597:
	rol eax, 0x10
L14259a:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14261e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1425e2
	test dl, 0x80
	jne L1425c4
	{load} mov al, dl
L1425c4:
	test dh, 0x80
	jne L1425cb
	{load} mov ah, dh
L1425cb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1425d8
	{load} mov al, dl
L1425d8:
	test dh, 0x80
	jne L1425df
	{load} mov ah, dh
L1425df:
	rol eax, 0x10
L1425e2:
	test eax, 0x80808080
	je L14261e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14261e
	test dl, 0x80
	jne L142600
	{load} mov al, dl
L142600:
	test dh, 0x80
	jne L142607
	{load} mov ah, dh
L142607:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142614
	{load} mov al, dl
L142614:
	test dh, 0x80
	jne L14261b
	{load} mov ah, dh
L14261b:
	rol eax, 0x10
L14261e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1426a2
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142666
	test dl, 0x80
	jne L142648
	{load} mov al, dl
L142648:
	test dh, 0x80
	jne L14264f
	{load} mov ah, dh
L14264f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14265c
	{load} mov al, dl
L14265c:
	test dh, 0x80
	jne L142663
	{load} mov ah, dh
L142663:
	rol eax, 0x10
L142666:
	test eax, 0x80808080
	je L1426a2
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1426a2
	test dl, 0x80
	jne L142684
	{load} mov al, dl
L142684:
	test dh, 0x80
	jne L14268b
	{load} mov ah, dh
L14268b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142698
	{load} mov al, dl
L142698:
	test dh, 0x80
	jne L14269f
	{load} mov ah, dh
L14269f:
	rol eax, 0x10
L1426a2:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142726
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1426ea
	test dl, 0x80
	jne L1426cc
	{load} mov al, dl
L1426cc:
	test dh, 0x80
	jne L1426d3
	{load} mov ah, dh
L1426d3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1426e0
	{load} mov al, dl
L1426e0:
	test dh, 0x80
	jne L1426e7
	{load} mov ah, dh
L1426e7:
	rol eax, 0x10
L1426ea:
	test eax, 0x80808080
	je L142726
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142726
	test dl, 0x80
	jne L142708
	{load} mov al, dl
L142708:
	test dh, 0x80
	jne L14270f
	{load} mov ah, dh
L14270f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14271c
	{load} mov al, dl
L14271c:
	test dh, 0x80
	jne L142723
	{load} mov ah, dh
L142723:
	rol eax, 0x10
L142726:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1427aa
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14276e
	test dl, 0x80
	jne L142750
	{load} mov al, dl
L142750:
	test dh, 0x80
	jne L142757
	{load} mov ah, dh
L142757:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142764
	{load} mov al, dl
L142764:
	test dh, 0x80
	jne L14276b
	{load} mov ah, dh
L14276b:
	rol eax, 0x10
L14276e:
	test eax, 0x80808080
	je L1427aa
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1427aa
	test dl, 0x80
	jne L14278c
	{load} mov al, dl
L14278c:
	test dh, 0x80
	jne L142793
	{load} mov ah, dh
L142793:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1427a0
	{load} mov al, dl
L1427a0:
	test dh, 0x80
	jne L1427a7
	{load} mov ah, dh
L1427a7:
	rol eax, 0x10
L1427aa:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L14282e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1427f2
	test dl, 0x80
	jne L1427d4
	{load} mov al, dl
L1427d4:
	test dh, 0x80
	jne L1427db
	{load} mov ah, dh
L1427db:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1427e8
	{load} mov al, dl
L1427e8:
	test dh, 0x80
	jne L1427ef
	{load} mov ah, dh
L1427ef:
	rol eax, 0x10
L1427f2:
	test eax, 0x80808080
	je L14282e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L14282e
	test dl, 0x80
	jne L142810
	{load} mov al, dl
L142810:
	test dh, 0x80
	jne L142817
	{load} mov ah, dh
L142817:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142824
	{load} mov al, dl
L142824:
	test dh, 0x80
	jne L14282b
	{load} mov ah, dh
L14282b:
	rol eax, 0x10
L14282e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1428b2
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142876
	test dl, 0x80
	jne L142858
	{load} mov al, dl
L142858:
	test dh, 0x80
	jne L14285f
	{load} mov ah, dh
L14285f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14286c
	{load} mov al, dl
L14286c:
	test dh, 0x80
	jne L142873
	{load} mov ah, dh
L142873:
	rol eax, 0x10
L142876:
	test eax, 0x80808080
	je L1428b2
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1428b2
	test dl, 0x80
	jne L142894
	{load} mov al, dl
L142894:
	test dh, 0x80
	jne L14289b
	{load} mov ah, dh
L14289b:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1428a8
	{load} mov al, dl
L1428a8:
	test dh, 0x80
	jne L1428af
	{load} mov ah, dh
L1428af:
	rol eax, 0x10
L1428b2:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142936
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L1428fa
	test dl, 0x80
	jne L1428dc
	{load} mov al, dl
L1428dc:
	test dh, 0x80
	jne L1428e3
	{load} mov ah, dh
L1428e3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1428f0
	{load} mov al, dl
L1428f0:
	test dh, 0x80
	jne L1428f7
	{load} mov ah, dh
L1428f7:
	rol eax, 0x10
L1428fa:
	test eax, 0x80808080
	je L142936
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142936
	test dl, 0x80
	jne L142918
	{load} mov al, dl
L142918:
	test dh, 0x80
	jne L14291f
	{load} mov ah, dh
L14291f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L14292c
	{load} mov al, dl
L14292c:
	test dh, 0x80
	jne L142933
	{load} mov ah, dh
L142933:
	rol eax, 0x10
L142936:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L1429ba
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L14297e
	test dl, 0x80
	jne L142960
	{load} mov al, dl
L142960:
	test dh, 0x80
	jne L142967
	{load} mov ah, dh
L142967:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142974
	{load} mov al, dl
L142974:
	test dh, 0x80
	jne L14297b
	{load} mov ah, dh
L14297b:
	rol eax, 0x10
L14297e:
	test eax, 0x80808080
	je L1429ba
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L1429ba
	test dl, 0x80
	jne L14299c
	{load} mov al, dl
L14299c:
	test dh, 0x80
	jne L1429a3
	{load} mov ah, dh
L1429a3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1429b0
	{load} mov al, dl
L1429b0:
	test dh, 0x80
	jne L1429b7
	{load} mov ah, dh
L1429b7:
	rol eax, 0x10
L1429ba:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142a3e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142a02
	test dl, 0x80
	jne L1429e4
	{load} mov al, dl
L1429e4:
	test dh, 0x80
	jne L1429eb
	{load} mov ah, dh
L1429eb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L1429f8
	{load} mov al, dl
L1429f8:
	test dh, 0x80
	jne L1429ff
	{load} mov ah, dh
L1429ff:
	rol eax, 0x10
L142a02:
	test eax, 0x80808080
	je L142a3e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142a3e
	test dl, 0x80
	jne L142a20
	{load} mov al, dl
L142a20:
	test dh, 0x80
	jne L142a27
	{load} mov ah, dh
L142a27:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142a34
	{load} mov al, dl
L142a34:
	test dh, 0x80
	jne L142a3b
	{load} mov ah, dh
L142a3b:
	rol eax, 0x10
L142a3e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142ac2
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142a86
	test dl, 0x80
	jne L142a68
	{load} mov al, dl
L142a68:
	test dh, 0x80
	jne L142a6f
	{load} mov ah, dh
L142a6f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142a7c
	{load} mov al, dl
L142a7c:
	test dh, 0x80
	jne L142a83
	{load} mov ah, dh
L142a83:
	rol eax, 0x10
L142a86:
	test eax, 0x80808080
	je L142ac2
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142ac2
	test dl, 0x80
	jne L142aa4
	{load} mov al, dl
L142aa4:
	test dh, 0x80
	jne L142aab
	{load} mov ah, dh
L142aab:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142ab8
	{load} mov al, dl
L142ab8:
	test dh, 0x80
	jne L142abf
	{load} mov ah, dh
L142abf:
	rol eax, 0x10
L142ac2:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142b46
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142b0a
	test dl, 0x80
	jne L142aec
	{load} mov al, dl
L142aec:
	test dh, 0x80
	jne L142af3
	{load} mov ah, dh
L142af3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142b00
	{load} mov al, dl
L142b00:
	test dh, 0x80
	jne L142b07
	{load} mov ah, dh
L142b07:
	rol eax, 0x10
L142b0a:
	test eax, 0x80808080
	je L142b46
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142b46
	test dl, 0x80
	jne L142b28
	{load} mov al, dl
L142b28:
	test dh, 0x80
	jne L142b2f
	{load} mov ah, dh
L142b2f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142b3c
	{load} mov al, dl
L142b3c:
	test dh, 0x80
	jne L142b43
	{load} mov ah, dh
L142b43:
	rol eax, 0x10
L142b46:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142bca
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142b8e
	test dl, 0x80
	jne L142b70
	{load} mov al, dl
L142b70:
	test dh, 0x80
	jne L142b77
	{load} mov ah, dh
L142b77:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142b84
	{load} mov al, dl
L142b84:
	test dh, 0x80
	jne L142b8b
	{load} mov ah, dh
L142b8b:
	rol eax, 0x10
L142b8e:
	test eax, 0x80808080
	je L142bca
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142bca
	test dl, 0x80
	jne L142bac
	{load} mov al, dl
L142bac:
	test dh, 0x80
	jne L142bb3
	{load} mov ah, dh
L142bb3:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142bc0
	{load} mov al, dl
L142bc0:
	test dh, 0x80
	jne L142bc7
	{load} mov ah, dh
L142bc7:
	rol eax, 0x10
L142bca:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142c4e
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142c12
	test dl, 0x80
	jne L142bf4
	{load} mov al, dl
L142bf4:
	test dh, 0x80
	jne L142bfb
	{load} mov ah, dh
L142bfb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142c08
	{load} mov al, dl
L142c08:
	test dh, 0x80
	jne L142c0f
	{load} mov ah, dh
L142c0f:
	rol eax, 0x10
L142c12:
	test eax, 0x80808080
	je L142c4e
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142c4e
	test dl, 0x80
	jne L142c30
	{load} mov al, dl
L142c30:
	test dh, 0x80
	jne L142c37
	{load} mov ah, dh
L142c37:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142c44
	{load} mov al, dl
L142c44:
	test dh, 0x80
	jne L142c4b
	{load} mov ah, dh
L142c4b:
	rol eax, 0x10
L142c4e:
	mov dword ptr [edi + 0x7fffffff], eax
	mov eax, dword ptr [ecx + 0x7fffffff]
	test eax, 0x80808080
	je L142cd2
	{load} mov edx, eax
	mov eax, dword ptr [ebx + 0x7fffffff]
	cmp edx, 0x80808080
	je L142c96
	test dl, 0x80
	jne L142c78
	{load} mov al, dl
L142c78:
	test dh, 0x80
	jne L142c7f
	{load} mov ah, dh
L142c7f:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142c8c
	{load} mov al, dl
L142c8c:
	test dh, 0x80
	jne L142c93
	{load} mov ah, dh
L142c93:
	rol eax, 0x10
L142c96:
	test eax, 0x80808080
	je L142cd2
	{load} mov edx, eax
	mov eax, dword ptr [esi + 0x7fffffff]
	cmp edx, 0x80808080
	je L142cd2
	test dl, 0x80
	jne L142cb4
	{load} mov al, dl
L142cb4:
	test dh, 0x80
	jne L142cbb
	{load} mov ah, dh
L142cbb:
	ror eax, 0x10
	ror edx, 0x10
	test dl, 0x80
	jne L142cc8
	{load} mov al, dl
L142cc8:
	test dh, 0x80
	jne L142ccf
	{load} mov ah, dh
L142ccf:
	rol eax, 0x10
L142cd2:
	mov dword ptr [edi + 0x7fffffff], eax
	add ecx, dword ptr [ebp + 0x18]
	add ebx, dword ptr [ebp + 0x1c]
	add esi, dword ptr [ebp + 0x20]
	add edi, dword ptr [ebp + 0x24]
	dec dword ptr [ebp + 0x28]
	jne L140398
L142ced:
	popad
	leave
	ret

/* 0x142cf0 */
.globl gfx_compose_layers_scaled
gfx_compose_layers_scaled:
	push ebp
	{load} mov ebp, esp
	add esp, -4
	pushad
	cmp dword ptr [ebp + 0x18], 0x3c0
	je L142d04
	sub dword ptr [ebp + 0x18], 4
L142d04:
	cmp dword ptr [ebp + 0x1c], 0x3c0
	je L142d11
	sub dword ptr [ebp + 0x1c], 4
L142d11:
	cmp dword ptr [ebp + 0x20], 0x3c0
	je L142d1e
	sub dword ptr [ebp + 0x20], 4
L142d1e:
	{load} xor eax, eax
	{load} xor ebx, ebx
	{load} xor ecx, ecx
	{load} xor edx, edx
	{load} xor esi, esi
	{load} xor edi, edi
L142d2a:
	mov eax, dword ptr [ebp + 0x30]
	mov dword ptr [esi + L142e34+2], eax
	mov eax, dword ptr [ebp + 0x34]
	mov dword ptr [esi + L142e49+2], eax
	mov eax, dword ptr [ebp + 0x38]
	mov dword ptr [esi + L142e72+2], eax
	add bx, word ptr [ebp + 0x2c]
	adc dx, word ptr [ebp + 0x2e]
	and edx, 0x3ff
	add dword ptr [ebp + 0x30], edx
	mov eax, dword ptr [ebp + 0x18]
	cmp dword ptr [ebp + 0x30], eax
	jle L142d61
	sub dword ptr [ebp + 0x30], eax
L142d61:
	add dword ptr [ebp + 0x34], edx
	mov eax, dword ptr [ebp + 0x1c]
	cmp dword ptr [ebp + 0x34], eax
	jle L142d6f
	sub dword ptr [ebp + 0x34], eax
L142d6f:
	add dword ptr [ebp + 0x38], edx
	mov eax, dword ptr [ebp + 0x20]
	cmp dword ptr [ebp + 0x38], eax
	jle L142d7d
	sub dword ptr [ebp + 0x38], eax
L142d7d:
	{load} xor edx, edx
	mov eax, dword ptr [ebp + 0x30]
	mov dword ptr [esi + L142e3a+2], eax
	mov eax, dword ptr [ebp + 0x34]
	mov dword ptr [esi + L142e4f+2], eax
	mov eax, dword ptr [ebp + 0x38]
	mov dword ptr [esi + L142e78+2], eax
	add bx, word ptr [ebp + 0x2c]
	adc dx, word ptr [ebp + 0x2e]
	and edx, 0x3ff
	add dword ptr [ebp + 0x30], edx
	mov eax, dword ptr [ebp + 0x18]
	cmp dword ptr [ebp + 0x30], eax
	jle L142db6
	sub dword ptr [ebp + 0x30], eax
L142db6:
	add dword ptr [ebp + 0x34], edx
	mov eax, dword ptr [ebp + 0x1c]
	cmp dword ptr [ebp + 0x34], eax
	jle L142dc4
	sub dword ptr [ebp + 0x34], eax
L142dc4:
	add dword ptr [ebp + 0x38], edx
	mov eax, dword ptr [ebp + 0x20]
	cmp dword ptr [ebp + 0x38], eax
	jle L142dd2
	sub dword ptr [ebp + 0x38], eax
L142dd2:
	{load} xor edx, edx
	.byte 0x81,0xc6,0x66,0x00,0x00,0x00	/* add esi, 0x66 */
	add ecx, 2
	cmp ecx, 0x140
	jne L142d2a
	cmp dword ptr [ebp + 0x18], 0x3c0
	je L142df6
	add dword ptr [ebp + 0x18], 4
L142df6:
	cmp dword ptr [ebp + 0x1c], 0x3c0
	je L142e03
	add dword ptr [ebp + 0x1c], 4
L142e03:
	cmp dword ptr [ebp + 0x20], 0x3c0
	je L142e10
	add dword ptr [ebp + 0x20], 4
L142e10:
	mov ecx, dword ptr [ebp + 8]
	mov ebx, dword ptr [ebp + 0xc]
	mov esi, dword ptr [ebp + 0x10]
	mov edi, dword ptr [ebp + 0x14]
	mov dword ptr [ebp - 4], 0
	cmp dword ptr [ebp + 0x28], 0
	jle L146e1d
	jmp L142e2f
L142e2f:
	jmp L142e31
L142e31:
	jmp L142e34
	nop
L142e34:
	mov al, byte ptr [ecx + 0x7fffffff]
L142e3a:
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L142e93
	{load} mov edx, eax
L142e49:
	mov al, byte ptr [ebx + 0x7fffffff]
L142e4f:
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L142e6a
	test dl, 0x80
	jne L142e63
	{load} mov al, dl
L142e63:
	test dh, 0x80
	jne L142e6a
	{load} mov ah, dh
L142e6a:
	test ax, 0x8080
	je L142e93
	{load} mov edx, eax
L142e72:
	mov al, byte ptr [esi + 0x7fffffff]
L142e78:
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L142e93
	test dl, 0x80
	jne L142e8c
	{load} mov al, dl
L142e8c:
	test dh, 0x80
	jne L142e93
	{load} mov ah, dh
L142e93:
	{disp32} mov word ptr [edi], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L142ef9
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L142ed0
	test dl, 0x80
	jne L142ec9
	{load} mov al, dl
L142ec9:
	test dh, 0x80
	jne L142ed0
	{load} mov ah, dh
L142ed0:
	test ax, 0x8080
	je L142ef9
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L142ef9
	test dl, 0x80
	jne L142ef2
	{load} mov al, dl
L142ef2:
	test dh, 0x80
	jne L142ef9
	{load} mov ah, dh
L142ef9:
	{disp32} mov word ptr [edi + 2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L142f5f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L142f36
	test dl, 0x80
	jne L142f2f
	{load} mov al, dl
L142f2f:
	test dh, 0x80
	jne L142f36
	{load} mov ah, dh
L142f36:
	test ax, 0x8080
	je L142f5f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L142f5f
	test dl, 0x80
	jne L142f58
	{load} mov al, dl
L142f58:
	test dh, 0x80
	jne L142f5f
	{load} mov ah, dh
L142f5f:
	{disp32} mov word ptr [edi + 4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L142fc5
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L142f9c
	test dl, 0x80
	jne L142f95
	{load} mov al, dl
L142f95:
	test dh, 0x80
	jne L142f9c
	{load} mov ah, dh
L142f9c:
	test ax, 0x8080
	je L142fc5
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L142fc5
	test dl, 0x80
	jne L142fbe
	{load} mov al, dl
L142fbe:
	test dh, 0x80
	jne L142fc5
	{load} mov ah, dh
L142fc5:
	{disp32} mov word ptr [edi + 6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14302b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143002
	test dl, 0x80
	jne L142ffb
	{load} mov al, dl
L142ffb:
	test dh, 0x80
	jne L143002
	{load} mov ah, dh
L143002:
	test ax, 0x8080
	je L14302b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14302b
	test dl, 0x80
	jne L143024
	{load} mov al, dl
L143024:
	test dh, 0x80
	jne L14302b
	{load} mov ah, dh
L14302b:
	{disp32} mov word ptr [edi + 8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143091
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143068
	test dl, 0x80
	jne L143061
	{load} mov al, dl
L143061:
	test dh, 0x80
	jne L143068
	{load} mov ah, dh
L143068:
	test ax, 0x8080
	je L143091
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143091
	test dl, 0x80
	jne L14308a
	{load} mov al, dl
L14308a:
	test dh, 0x80
	jne L143091
	{load} mov ah, dh
L143091:
	{disp32} mov word ptr [edi + 0xa], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1430f7
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1430ce
	test dl, 0x80
	jne L1430c7
	{load} mov al, dl
L1430c7:
	test dh, 0x80
	jne L1430ce
	{load} mov ah, dh
L1430ce:
	test ax, 0x8080
	je L1430f7
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1430f7
	test dl, 0x80
	jne L1430f0
	{load} mov al, dl
L1430f0:
	test dh, 0x80
	jne L1430f7
	{load} mov ah, dh
L1430f7:
	{disp32} mov word ptr [edi + 0xc], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14315d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143134
	test dl, 0x80
	jne L14312d
	{load} mov al, dl
L14312d:
	test dh, 0x80
	jne L143134
	{load} mov ah, dh
L143134:
	test ax, 0x8080
	je L14315d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14315d
	test dl, 0x80
	jne L143156
	{load} mov al, dl
L143156:
	test dh, 0x80
	jne L14315d
	{load} mov ah, dh
L14315d:
	{disp32} mov word ptr [edi + 0xe], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1431c3
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14319a
	test dl, 0x80
	jne L143193
	{load} mov al, dl
L143193:
	test dh, 0x80
	jne L14319a
	{load} mov ah, dh
L14319a:
	test ax, 0x8080
	je L1431c3
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1431c3
	test dl, 0x80
	jne L1431bc
	{load} mov al, dl
L1431bc:
	test dh, 0x80
	jne L1431c3
	{load} mov ah, dh
L1431c3:
	{disp32} mov word ptr [edi + 0x10], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143229
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143200
	test dl, 0x80
	jne L1431f9
	{load} mov al, dl
L1431f9:
	test dh, 0x80
	jne L143200
	{load} mov ah, dh
L143200:
	test ax, 0x8080
	je L143229
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143229
	test dl, 0x80
	jne L143222
	{load} mov al, dl
L143222:
	test dh, 0x80
	jne L143229
	{load} mov ah, dh
L143229:
	{disp32} mov word ptr [edi + 0x12], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14328f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143266
	test dl, 0x80
	jne L14325f
	{load} mov al, dl
L14325f:
	test dh, 0x80
	jne L143266
	{load} mov ah, dh
L143266:
	test ax, 0x8080
	je L14328f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14328f
	test dl, 0x80
	jne L143288
	{load} mov al, dl
L143288:
	test dh, 0x80
	jne L14328f
	{load} mov ah, dh
L14328f:
	{disp32} mov word ptr [edi + 0x14], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1432f5
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1432cc
	test dl, 0x80
	jne L1432c5
	{load} mov al, dl
L1432c5:
	test dh, 0x80
	jne L1432cc
	{load} mov ah, dh
L1432cc:
	test ax, 0x8080
	je L1432f5
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1432f5
	test dl, 0x80
	jne L1432ee
	{load} mov al, dl
L1432ee:
	test dh, 0x80
	jne L1432f5
	{load} mov ah, dh
L1432f5:
	{disp32} mov word ptr [edi + 0x16], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14335b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143332
	test dl, 0x80
	jne L14332b
	{load} mov al, dl
L14332b:
	test dh, 0x80
	jne L143332
	{load} mov ah, dh
L143332:
	test ax, 0x8080
	je L14335b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14335b
	test dl, 0x80
	jne L143354
	{load} mov al, dl
L143354:
	test dh, 0x80
	jne L14335b
	{load} mov ah, dh
L14335b:
	{disp32} mov word ptr [edi + 0x18], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1433c1
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143398
	test dl, 0x80
	jne L143391
	{load} mov al, dl
L143391:
	test dh, 0x80
	jne L143398
	{load} mov ah, dh
L143398:
	test ax, 0x8080
	je L1433c1
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1433c1
	test dl, 0x80
	jne L1433ba
	{load} mov al, dl
L1433ba:
	test dh, 0x80
	jne L1433c1
	{load} mov ah, dh
L1433c1:
	{disp32} mov word ptr [edi + 0x1a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143427
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1433fe
	test dl, 0x80
	jne L1433f7
	{load} mov al, dl
L1433f7:
	test dh, 0x80
	jne L1433fe
	{load} mov ah, dh
L1433fe:
	test ax, 0x8080
	je L143427
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143427
	test dl, 0x80
	jne L143420
	{load} mov al, dl
L143420:
	test dh, 0x80
	jne L143427
	{load} mov ah, dh
L143427:
	{disp32} mov word ptr [edi + 0x1c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14348d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143464
	test dl, 0x80
	jne L14345d
	{load} mov al, dl
L14345d:
	test dh, 0x80
	jne L143464
	{load} mov ah, dh
L143464:
	test ax, 0x8080
	je L14348d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14348d
	test dl, 0x80
	jne L143486
	{load} mov al, dl
L143486:
	test dh, 0x80
	jne L14348d
	{load} mov ah, dh
L14348d:
	{disp32} mov word ptr [edi + 0x1e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1434f3
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1434ca
	test dl, 0x80
	jne L1434c3
	{load} mov al, dl
L1434c3:
	test dh, 0x80
	jne L1434ca
	{load} mov ah, dh
L1434ca:
	test ax, 0x8080
	je L1434f3
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1434f3
	test dl, 0x80
	jne L1434ec
	{load} mov al, dl
L1434ec:
	test dh, 0x80
	jne L1434f3
	{load} mov ah, dh
L1434f3:
	{disp32} mov word ptr [edi + 0x20], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143559
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143530
	test dl, 0x80
	jne L143529
	{load} mov al, dl
L143529:
	test dh, 0x80
	jne L143530
	{load} mov ah, dh
L143530:
	test ax, 0x8080
	je L143559
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143559
	test dl, 0x80
	jne L143552
	{load} mov al, dl
L143552:
	test dh, 0x80
	jne L143559
	{load} mov ah, dh
L143559:
	{disp32} mov word ptr [edi + 0x22], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1435bf
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143596
	test dl, 0x80
	jne L14358f
	{load} mov al, dl
L14358f:
	test dh, 0x80
	jne L143596
	{load} mov ah, dh
L143596:
	test ax, 0x8080
	je L1435bf
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1435bf
	test dl, 0x80
	jne L1435b8
	{load} mov al, dl
L1435b8:
	test dh, 0x80
	jne L1435bf
	{load} mov ah, dh
L1435bf:
	{disp32} mov word ptr [edi + 0x24], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143625
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1435fc
	test dl, 0x80
	jne L1435f5
	{load} mov al, dl
L1435f5:
	test dh, 0x80
	jne L1435fc
	{load} mov ah, dh
L1435fc:
	test ax, 0x8080
	je L143625
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143625
	test dl, 0x80
	jne L14361e
	{load} mov al, dl
L14361e:
	test dh, 0x80
	jne L143625
	{load} mov ah, dh
L143625:
	{disp32} mov word ptr [edi + 0x26], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14368b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143662
	test dl, 0x80
	jne L14365b
	{load} mov al, dl
L14365b:
	test dh, 0x80
	jne L143662
	{load} mov ah, dh
L143662:
	test ax, 0x8080
	je L14368b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14368b
	test dl, 0x80
	jne L143684
	{load} mov al, dl
L143684:
	test dh, 0x80
	jne L14368b
	{load} mov ah, dh
L14368b:
	{disp32} mov word ptr [edi + 0x28], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1436f1
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1436c8
	test dl, 0x80
	jne L1436c1
	{load} mov al, dl
L1436c1:
	test dh, 0x80
	jne L1436c8
	{load} mov ah, dh
L1436c8:
	test ax, 0x8080
	je L1436f1
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1436f1
	test dl, 0x80
	jne L1436ea
	{load} mov al, dl
L1436ea:
	test dh, 0x80
	jne L1436f1
	{load} mov ah, dh
L1436f1:
	{disp32} mov word ptr [edi + 0x2a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143757
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14372e
	test dl, 0x80
	jne L143727
	{load} mov al, dl
L143727:
	test dh, 0x80
	jne L14372e
	{load} mov ah, dh
L14372e:
	test ax, 0x8080
	je L143757
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143757
	test dl, 0x80
	jne L143750
	{load} mov al, dl
L143750:
	test dh, 0x80
	jne L143757
	{load} mov ah, dh
L143757:
	{disp32} mov word ptr [edi + 0x2c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1437bd
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143794
	test dl, 0x80
	jne L14378d
	{load} mov al, dl
L14378d:
	test dh, 0x80
	jne L143794
	{load} mov ah, dh
L143794:
	test ax, 0x8080
	je L1437bd
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1437bd
	test dl, 0x80
	jne L1437b6
	{load} mov al, dl
L1437b6:
	test dh, 0x80
	jne L1437bd
	{load} mov ah, dh
L1437bd:
	{disp32} mov word ptr [edi + 0x2e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143823
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1437fa
	test dl, 0x80
	jne L1437f3
	{load} mov al, dl
L1437f3:
	test dh, 0x80
	jne L1437fa
	{load} mov ah, dh
L1437fa:
	test ax, 0x8080
	je L143823
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143823
	test dl, 0x80
	jne L14381c
	{load} mov al, dl
L14381c:
	test dh, 0x80
	jne L143823
	{load} mov ah, dh
L143823:
	{disp32} mov word ptr [edi + 0x30], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143889
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143860
	test dl, 0x80
	jne L143859
	{load} mov al, dl
L143859:
	test dh, 0x80
	jne L143860
	{load} mov ah, dh
L143860:
	test ax, 0x8080
	je L143889
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143889
	test dl, 0x80
	jne L143882
	{load} mov al, dl
L143882:
	test dh, 0x80
	jne L143889
	{load} mov ah, dh
L143889:
	{disp32} mov word ptr [edi + 0x32], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1438ef
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1438c6
	test dl, 0x80
	jne L1438bf
	{load} mov al, dl
L1438bf:
	test dh, 0x80
	jne L1438c6
	{load} mov ah, dh
L1438c6:
	test ax, 0x8080
	je L1438ef
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1438ef
	test dl, 0x80
	jne L1438e8
	{load} mov al, dl
L1438e8:
	test dh, 0x80
	jne L1438ef
	{load} mov ah, dh
L1438ef:
	{disp32} mov word ptr [edi + 0x34], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143955
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14392c
	test dl, 0x80
	jne L143925
	{load} mov al, dl
L143925:
	test dh, 0x80
	jne L14392c
	{load} mov ah, dh
L14392c:
	test ax, 0x8080
	je L143955
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143955
	test dl, 0x80
	jne L14394e
	{load} mov al, dl
L14394e:
	test dh, 0x80
	jne L143955
	{load} mov ah, dh
L143955:
	{disp32} mov word ptr [edi + 0x36], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1439bb
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143992
	test dl, 0x80
	jne L14398b
	{load} mov al, dl
L14398b:
	test dh, 0x80
	jne L143992
	{load} mov ah, dh
L143992:
	test ax, 0x8080
	je L1439bb
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1439bb
	test dl, 0x80
	jne L1439b4
	{load} mov al, dl
L1439b4:
	test dh, 0x80
	jne L1439bb
	{load} mov ah, dh
L1439bb:
	{disp32} mov word ptr [edi + 0x38], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143a21
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1439f8
	test dl, 0x80
	jne L1439f1
	{load} mov al, dl
L1439f1:
	test dh, 0x80
	jne L1439f8
	{load} mov ah, dh
L1439f8:
	test ax, 0x8080
	je L143a21
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143a21
	test dl, 0x80
	jne L143a1a
	{load} mov al, dl
L143a1a:
	test dh, 0x80
	jne L143a21
	{load} mov ah, dh
L143a21:
	{disp32} mov word ptr [edi + 0x3a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143a87
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143a5e
	test dl, 0x80
	jne L143a57
	{load} mov al, dl
L143a57:
	test dh, 0x80
	jne L143a5e
	{load} mov ah, dh
L143a5e:
	test ax, 0x8080
	je L143a87
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143a87
	test dl, 0x80
	jne L143a80
	{load} mov al, dl
L143a80:
	test dh, 0x80
	jne L143a87
	{load} mov ah, dh
L143a87:
	{disp32} mov word ptr [edi + 0x3c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143aed
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143ac4
	test dl, 0x80
	jne L143abd
	{load} mov al, dl
L143abd:
	test dh, 0x80
	jne L143ac4
	{load} mov ah, dh
L143ac4:
	test ax, 0x8080
	je L143aed
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143aed
	test dl, 0x80
	jne L143ae6
	{load} mov al, dl
L143ae6:
	test dh, 0x80
	jne L143aed
	{load} mov ah, dh
L143aed:
	{disp32} mov word ptr [edi + 0x3e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143b53
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143b2a
	test dl, 0x80
	jne L143b23
	{load} mov al, dl
L143b23:
	test dh, 0x80
	jne L143b2a
	{load} mov ah, dh
L143b2a:
	test ax, 0x8080
	je L143b53
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143b53
	test dl, 0x80
	jne L143b4c
	{load} mov al, dl
L143b4c:
	test dh, 0x80
	jne L143b53
	{load} mov ah, dh
L143b53:
	{disp32} mov word ptr [edi + 0x40], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143bb9
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143b90
	test dl, 0x80
	jne L143b89
	{load} mov al, dl
L143b89:
	test dh, 0x80
	jne L143b90
	{load} mov ah, dh
L143b90:
	test ax, 0x8080
	je L143bb9
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143bb9
	test dl, 0x80
	jne L143bb2
	{load} mov al, dl
L143bb2:
	test dh, 0x80
	jne L143bb9
	{load} mov ah, dh
L143bb9:
	{disp32} mov word ptr [edi + 0x42], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143c1f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143bf6
	test dl, 0x80
	jne L143bef
	{load} mov al, dl
L143bef:
	test dh, 0x80
	jne L143bf6
	{load} mov ah, dh
L143bf6:
	test ax, 0x8080
	je L143c1f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143c1f
	test dl, 0x80
	jne L143c18
	{load} mov al, dl
L143c18:
	test dh, 0x80
	jne L143c1f
	{load} mov ah, dh
L143c1f:
	{disp32} mov word ptr [edi + 0x44], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143c85
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143c5c
	test dl, 0x80
	jne L143c55
	{load} mov al, dl
L143c55:
	test dh, 0x80
	jne L143c5c
	{load} mov ah, dh
L143c5c:
	test ax, 0x8080
	je L143c85
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143c85
	test dl, 0x80
	jne L143c7e
	{load} mov al, dl
L143c7e:
	test dh, 0x80
	jne L143c85
	{load} mov ah, dh
L143c85:
	{disp32} mov word ptr [edi + 0x46], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143ceb
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143cc2
	test dl, 0x80
	jne L143cbb
	{load} mov al, dl
L143cbb:
	test dh, 0x80
	jne L143cc2
	{load} mov ah, dh
L143cc2:
	test ax, 0x8080
	je L143ceb
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143ceb
	test dl, 0x80
	jne L143ce4
	{load} mov al, dl
L143ce4:
	test dh, 0x80
	jne L143ceb
	{load} mov ah, dh
L143ceb:
	{disp32} mov word ptr [edi + 0x48], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143d51
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143d28
	test dl, 0x80
	jne L143d21
	{load} mov al, dl
L143d21:
	test dh, 0x80
	jne L143d28
	{load} mov ah, dh
L143d28:
	test ax, 0x8080
	je L143d51
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143d51
	test dl, 0x80
	jne L143d4a
	{load} mov al, dl
L143d4a:
	test dh, 0x80
	jne L143d51
	{load} mov ah, dh
L143d51:
	{disp32} mov word ptr [edi + 0x4a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143db7
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143d8e
	test dl, 0x80
	jne L143d87
	{load} mov al, dl
L143d87:
	test dh, 0x80
	jne L143d8e
	{load} mov ah, dh
L143d8e:
	test ax, 0x8080
	je L143db7
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143db7
	test dl, 0x80
	jne L143db0
	{load} mov al, dl
L143db0:
	test dh, 0x80
	jne L143db7
	{load} mov ah, dh
L143db7:
	{disp32} mov word ptr [edi + 0x4c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143e1d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143df4
	test dl, 0x80
	jne L143ded
	{load} mov al, dl
L143ded:
	test dh, 0x80
	jne L143df4
	{load} mov ah, dh
L143df4:
	test ax, 0x8080
	je L143e1d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143e1d
	test dl, 0x80
	jne L143e16
	{load} mov al, dl
L143e16:
	test dh, 0x80
	jne L143e1d
	{load} mov ah, dh
L143e1d:
	{disp32} mov word ptr [edi + 0x4e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143e83
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143e5a
	test dl, 0x80
	jne L143e53
	{load} mov al, dl
L143e53:
	test dh, 0x80
	jne L143e5a
	{load} mov ah, dh
L143e5a:
	test ax, 0x8080
	je L143e83
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143e83
	test dl, 0x80
	jne L143e7c
	{load} mov al, dl
L143e7c:
	test dh, 0x80
	jne L143e83
	{load} mov ah, dh
L143e83:
	{disp32} mov word ptr [edi + 0x50], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143ee9
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143ec0
	test dl, 0x80
	jne L143eb9
	{load} mov al, dl
L143eb9:
	test dh, 0x80
	jne L143ec0
	{load} mov ah, dh
L143ec0:
	test ax, 0x8080
	je L143ee9
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143ee9
	test dl, 0x80
	jne L143ee2
	{load} mov al, dl
L143ee2:
	test dh, 0x80
	jne L143ee9
	{load} mov ah, dh
L143ee9:
	{disp32} mov word ptr [edi + 0x52], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143f4f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143f26
	test dl, 0x80
	jne L143f1f
	{load} mov al, dl
L143f1f:
	test dh, 0x80
	jne L143f26
	{load} mov ah, dh
L143f26:
	test ax, 0x8080
	je L143f4f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143f4f
	test dl, 0x80
	jne L143f48
	{load} mov al, dl
L143f48:
	test dh, 0x80
	jne L143f4f
	{load} mov ah, dh
L143f4f:
	{disp32} mov word ptr [edi + 0x54], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L143fb5
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143f8c
	test dl, 0x80
	jne L143f85
	{load} mov al, dl
L143f85:
	test dh, 0x80
	jne L143f8c
	{load} mov ah, dh
L143f8c:
	test ax, 0x8080
	je L143fb5
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L143fb5
	test dl, 0x80
	jne L143fae
	{load} mov al, dl
L143fae:
	test dh, 0x80
	jne L143fb5
	{load} mov ah, dh
L143fb5:
	{disp32} mov word ptr [edi + 0x56], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14401b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L143ff2
	test dl, 0x80
	jne L143feb
	{load} mov al, dl
L143feb:
	test dh, 0x80
	jne L143ff2
	{load} mov ah, dh
L143ff2:
	test ax, 0x8080
	je L14401b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14401b
	test dl, 0x80
	jne L144014
	{load} mov al, dl
L144014:
	test dh, 0x80
	jne L14401b
	{load} mov ah, dh
L14401b:
	{disp32} mov word ptr [edi + 0x58], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144081
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144058
	test dl, 0x80
	jne L144051
	{load} mov al, dl
L144051:
	test dh, 0x80
	jne L144058
	{load} mov ah, dh
L144058:
	test ax, 0x8080
	je L144081
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144081
	test dl, 0x80
	jne L14407a
	{load} mov al, dl
L14407a:
	test dh, 0x80
	jne L144081
	{load} mov ah, dh
L144081:
	{disp32} mov word ptr [edi + 0x5a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1440e7
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1440be
	test dl, 0x80
	jne L1440b7
	{load} mov al, dl
L1440b7:
	test dh, 0x80
	jne L1440be
	{load} mov ah, dh
L1440be:
	test ax, 0x8080
	je L1440e7
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1440e7
	test dl, 0x80
	jne L1440e0
	{load} mov al, dl
L1440e0:
	test dh, 0x80
	jne L1440e7
	{load} mov ah, dh
L1440e7:
	{disp32} mov word ptr [edi + 0x5c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14414d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144124
	test dl, 0x80
	jne L14411d
	{load} mov al, dl
L14411d:
	test dh, 0x80
	jne L144124
	{load} mov ah, dh
L144124:
	test ax, 0x8080
	je L14414d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14414d
	test dl, 0x80
	jne L144146
	{load} mov al, dl
L144146:
	test dh, 0x80
	jne L14414d
	{load} mov ah, dh
L14414d:
	{disp32} mov word ptr [edi + 0x5e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1441b3
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14418a
	test dl, 0x80
	jne L144183
	{load} mov al, dl
L144183:
	test dh, 0x80
	jne L14418a
	{load} mov ah, dh
L14418a:
	test ax, 0x8080
	je L1441b3
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1441b3
	test dl, 0x80
	jne L1441ac
	{load} mov al, dl
L1441ac:
	test dh, 0x80
	jne L1441b3
	{load} mov ah, dh
L1441b3:
	{disp32} mov word ptr [edi + 0x60], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144219
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1441f0
	test dl, 0x80
	jne L1441e9
	{load} mov al, dl
L1441e9:
	test dh, 0x80
	jne L1441f0
	{load} mov ah, dh
L1441f0:
	test ax, 0x8080
	je L144219
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144219
	test dl, 0x80
	jne L144212
	{load} mov al, dl
L144212:
	test dh, 0x80
	jne L144219
	{load} mov ah, dh
L144219:
	{disp32} mov word ptr [edi + 0x62], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14427f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144256
	test dl, 0x80
	jne L14424f
	{load} mov al, dl
L14424f:
	test dh, 0x80
	jne L144256
	{load} mov ah, dh
L144256:
	test ax, 0x8080
	je L14427f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14427f
	test dl, 0x80
	jne L144278
	{load} mov al, dl
L144278:
	test dh, 0x80
	jne L14427f
	{load} mov ah, dh
L14427f:
	{disp32} mov word ptr [edi + 0x64], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1442e5
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1442bc
	test dl, 0x80
	jne L1442b5
	{load} mov al, dl
L1442b5:
	test dh, 0x80
	jne L1442bc
	{load} mov ah, dh
L1442bc:
	test ax, 0x8080
	je L1442e5
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1442e5
	test dl, 0x80
	jne L1442de
	{load} mov al, dl
L1442de:
	test dh, 0x80
	jne L1442e5
	{load} mov ah, dh
L1442e5:
	{disp32} mov word ptr [edi + 0x66], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14434b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144322
	test dl, 0x80
	jne L14431b
	{load} mov al, dl
L14431b:
	test dh, 0x80
	jne L144322
	{load} mov ah, dh
L144322:
	test ax, 0x8080
	je L14434b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14434b
	test dl, 0x80
	jne L144344
	{load} mov al, dl
L144344:
	test dh, 0x80
	jne L14434b
	{load} mov ah, dh
L14434b:
	{disp32} mov word ptr [edi + 0x68], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1443b1
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144388
	test dl, 0x80
	jne L144381
	{load} mov al, dl
L144381:
	test dh, 0x80
	jne L144388
	{load} mov ah, dh
L144388:
	test ax, 0x8080
	je L1443b1
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1443b1
	test dl, 0x80
	jne L1443aa
	{load} mov al, dl
L1443aa:
	test dh, 0x80
	jne L1443b1
	{load} mov ah, dh
L1443b1:
	{disp32} mov word ptr [edi + 0x6a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144417
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1443ee
	test dl, 0x80
	jne L1443e7
	{load} mov al, dl
L1443e7:
	test dh, 0x80
	jne L1443ee
	{load} mov ah, dh
L1443ee:
	test ax, 0x8080
	je L144417
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144417
	test dl, 0x80
	jne L144410
	{load} mov al, dl
L144410:
	test dh, 0x80
	jne L144417
	{load} mov ah, dh
L144417:
	{disp32} mov word ptr [edi + 0x6c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14447d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144454
	test dl, 0x80
	jne L14444d
	{load} mov al, dl
L14444d:
	test dh, 0x80
	jne L144454
	{load} mov ah, dh
L144454:
	test ax, 0x8080
	je L14447d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14447d
	test dl, 0x80
	jne L144476
	{load} mov al, dl
L144476:
	test dh, 0x80
	jne L14447d
	{load} mov ah, dh
L14447d:
	{disp32} mov word ptr [edi + 0x6e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1444e3
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1444ba
	test dl, 0x80
	jne L1444b3
	{load} mov al, dl
L1444b3:
	test dh, 0x80
	jne L1444ba
	{load} mov ah, dh
L1444ba:
	test ax, 0x8080
	je L1444e3
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1444e3
	test dl, 0x80
	jne L1444dc
	{load} mov al, dl
L1444dc:
	test dh, 0x80
	jne L1444e3
	{load} mov ah, dh
L1444e3:
	{disp32} mov word ptr [edi + 0x70], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144549
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144520
	test dl, 0x80
	jne L144519
	{load} mov al, dl
L144519:
	test dh, 0x80
	jne L144520
	{load} mov ah, dh
L144520:
	test ax, 0x8080
	je L144549
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144549
	test dl, 0x80
	jne L144542
	{load} mov al, dl
L144542:
	test dh, 0x80
	jne L144549
	{load} mov ah, dh
L144549:
	{disp32} mov word ptr [edi + 0x72], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1445af
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144586
	test dl, 0x80
	jne L14457f
	{load} mov al, dl
L14457f:
	test dh, 0x80
	jne L144586
	{load} mov ah, dh
L144586:
	test ax, 0x8080
	je L1445af
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1445af
	test dl, 0x80
	jne L1445a8
	{load} mov al, dl
L1445a8:
	test dh, 0x80
	jne L1445af
	{load} mov ah, dh
L1445af:
	{disp32} mov word ptr [edi + 0x74], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144615
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1445ec
	test dl, 0x80
	jne L1445e5
	{load} mov al, dl
L1445e5:
	test dh, 0x80
	jne L1445ec
	{load} mov ah, dh
L1445ec:
	test ax, 0x8080
	je L144615
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144615
	test dl, 0x80
	jne L14460e
	{load} mov al, dl
L14460e:
	test dh, 0x80
	jne L144615
	{load} mov ah, dh
L144615:
	{disp32} mov word ptr [edi + 0x76], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14467b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144652
	test dl, 0x80
	jne L14464b
	{load} mov al, dl
L14464b:
	test dh, 0x80
	jne L144652
	{load} mov ah, dh
L144652:
	test ax, 0x8080
	je L14467b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14467b
	test dl, 0x80
	jne L144674
	{load} mov al, dl
L144674:
	test dh, 0x80
	jne L14467b
	{load} mov ah, dh
L14467b:
	{disp32} mov word ptr [edi + 0x78], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1446e1
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1446b8
	test dl, 0x80
	jne L1446b1
	{load} mov al, dl
L1446b1:
	test dh, 0x80
	jne L1446b8
	{load} mov ah, dh
L1446b8:
	test ax, 0x8080
	je L1446e1
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1446e1
	test dl, 0x80
	jne L1446da
	{load} mov al, dl
L1446da:
	test dh, 0x80
	jne L1446e1
	{load} mov ah, dh
L1446e1:
	{disp32} mov word ptr [edi + 0x7a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144747
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14471e
	test dl, 0x80
	jne L144717
	{load} mov al, dl
L144717:
	test dh, 0x80
	jne L14471e
	{load} mov ah, dh
L14471e:
	test ax, 0x8080
	je L144747
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144747
	test dl, 0x80
	jne L144740
	{load} mov al, dl
L144740:
	test dh, 0x80
	jne L144747
	{load} mov ah, dh
L144747:
	{disp32} mov word ptr [edi + 0x7c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1447ad
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144784
	test dl, 0x80
	jne L14477d
	{load} mov al, dl
L14477d:
	test dh, 0x80
	jne L144784
	{load} mov ah, dh
L144784:
	test ax, 0x8080
	je L1447ad
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1447ad
	test dl, 0x80
	jne L1447a6
	{load} mov al, dl
L1447a6:
	test dh, 0x80
	jne L1447ad
	{load} mov ah, dh
L1447ad:
	{disp32} mov word ptr [edi + 0x7e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144813
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1447ea
	test dl, 0x80
	jne L1447e3
	{load} mov al, dl
L1447e3:
	test dh, 0x80
	jne L1447ea
	{load} mov ah, dh
L1447ea:
	test ax, 0x8080
	je L144813
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144813
	test dl, 0x80
	jne L14480c
	{load} mov al, dl
L14480c:
	test dh, 0x80
	jne L144813
	{load} mov ah, dh
L144813:
	mov word ptr [edi + 0x80], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144879
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144850
	test dl, 0x80
	jne L144849
	{load} mov al, dl
L144849:
	test dh, 0x80
	jne L144850
	{load} mov ah, dh
L144850:
	test ax, 0x8080
	je L144879
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144879
	test dl, 0x80
	jne L144872
	{load} mov al, dl
L144872:
	test dh, 0x80
	jne L144879
	{load} mov ah, dh
L144879:
	mov word ptr [edi + 0x82], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1448df
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1448b6
	test dl, 0x80
	jne L1448af
	{load} mov al, dl
L1448af:
	test dh, 0x80
	jne L1448b6
	{load} mov ah, dh
L1448b6:
	test ax, 0x8080
	je L1448df
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1448df
	test dl, 0x80
	jne L1448d8
	{load} mov al, dl
L1448d8:
	test dh, 0x80
	jne L1448df
	{load} mov ah, dh
L1448df:
	mov word ptr [edi + 0x84], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144945
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14491c
	test dl, 0x80
	jne L144915
	{load} mov al, dl
L144915:
	test dh, 0x80
	jne L14491c
	{load} mov ah, dh
L14491c:
	test ax, 0x8080
	je L144945
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144945
	test dl, 0x80
	jne L14493e
	{load} mov al, dl
L14493e:
	test dh, 0x80
	jne L144945
	{load} mov ah, dh
L144945:
	mov word ptr [edi + 0x86], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1449ab
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144982
	test dl, 0x80
	jne L14497b
	{load} mov al, dl
L14497b:
	test dh, 0x80
	jne L144982
	{load} mov ah, dh
L144982:
	test ax, 0x8080
	je L1449ab
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1449ab
	test dl, 0x80
	jne L1449a4
	{load} mov al, dl
L1449a4:
	test dh, 0x80
	jne L1449ab
	{load} mov ah, dh
L1449ab:
	mov word ptr [edi + 0x88], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144a11
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1449e8
	test dl, 0x80
	jne L1449e1
	{load} mov al, dl
L1449e1:
	test dh, 0x80
	jne L1449e8
	{load} mov ah, dh
L1449e8:
	test ax, 0x8080
	je L144a11
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144a11
	test dl, 0x80
	jne L144a0a
	{load} mov al, dl
L144a0a:
	test dh, 0x80
	jne L144a11
	{load} mov ah, dh
L144a11:
	mov word ptr [edi + 0x8a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144a77
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144a4e
	test dl, 0x80
	jne L144a47
	{load} mov al, dl
L144a47:
	test dh, 0x80
	jne L144a4e
	{load} mov ah, dh
L144a4e:
	test ax, 0x8080
	je L144a77
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144a77
	test dl, 0x80
	jne L144a70
	{load} mov al, dl
L144a70:
	test dh, 0x80
	jne L144a77
	{load} mov ah, dh
L144a77:
	mov word ptr [edi + 0x8c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144add
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144ab4
	test dl, 0x80
	jne L144aad
	{load} mov al, dl
L144aad:
	test dh, 0x80
	jne L144ab4
	{load} mov ah, dh
L144ab4:
	test ax, 0x8080
	je L144add
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144add
	test dl, 0x80
	jne L144ad6
	{load} mov al, dl
L144ad6:
	test dh, 0x80
	jne L144add
	{load} mov ah, dh
L144add:
	mov word ptr [edi + 0x8e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144b43
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144b1a
	test dl, 0x80
	jne L144b13
	{load} mov al, dl
L144b13:
	test dh, 0x80
	jne L144b1a
	{load} mov ah, dh
L144b1a:
	test ax, 0x8080
	je L144b43
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144b43
	test dl, 0x80
	jne L144b3c
	{load} mov al, dl
L144b3c:
	test dh, 0x80
	jne L144b43
	{load} mov ah, dh
L144b43:
	mov word ptr [edi + 0x90], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144ba9
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144b80
	test dl, 0x80
	jne L144b79
	{load} mov al, dl
L144b79:
	test dh, 0x80
	jne L144b80
	{load} mov ah, dh
L144b80:
	test ax, 0x8080
	je L144ba9
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144ba9
	test dl, 0x80
	jne L144ba2
	{load} mov al, dl
L144ba2:
	test dh, 0x80
	jne L144ba9
	{load} mov ah, dh
L144ba9:
	mov word ptr [edi + 0x92], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144c0f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144be6
	test dl, 0x80
	jne L144bdf
	{load} mov al, dl
L144bdf:
	test dh, 0x80
	jne L144be6
	{load} mov ah, dh
L144be6:
	test ax, 0x8080
	je L144c0f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144c0f
	test dl, 0x80
	jne L144c08
	{load} mov al, dl
L144c08:
	test dh, 0x80
	jne L144c0f
	{load} mov ah, dh
L144c0f:
	mov word ptr [edi + 0x94], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144c75
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144c4c
	test dl, 0x80
	jne L144c45
	{load} mov al, dl
L144c45:
	test dh, 0x80
	jne L144c4c
	{load} mov ah, dh
L144c4c:
	test ax, 0x8080
	je L144c75
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144c75
	test dl, 0x80
	jne L144c6e
	{load} mov al, dl
L144c6e:
	test dh, 0x80
	jne L144c75
	{load} mov ah, dh
L144c75:
	mov word ptr [edi + 0x96], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144cdb
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144cb2
	test dl, 0x80
	jne L144cab
	{load} mov al, dl
L144cab:
	test dh, 0x80
	jne L144cb2
	{load} mov ah, dh
L144cb2:
	test ax, 0x8080
	je L144cdb
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144cdb
	test dl, 0x80
	jne L144cd4
	{load} mov al, dl
L144cd4:
	test dh, 0x80
	jne L144cdb
	{load} mov ah, dh
L144cdb:
	mov word ptr [edi + 0x98], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144d41
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144d18
	test dl, 0x80
	jne L144d11
	{load} mov al, dl
L144d11:
	test dh, 0x80
	jne L144d18
	{load} mov ah, dh
L144d18:
	test ax, 0x8080
	je L144d41
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144d41
	test dl, 0x80
	jne L144d3a
	{load} mov al, dl
L144d3a:
	test dh, 0x80
	jne L144d41
	{load} mov ah, dh
L144d41:
	mov word ptr [edi + 0x9a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144da7
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144d7e
	test dl, 0x80
	jne L144d77
	{load} mov al, dl
L144d77:
	test dh, 0x80
	jne L144d7e
	{load} mov ah, dh
L144d7e:
	test ax, 0x8080
	je L144da7
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144da7
	test dl, 0x80
	jne L144da0
	{load} mov al, dl
L144da0:
	test dh, 0x80
	jne L144da7
	{load} mov ah, dh
L144da7:
	mov word ptr [edi + 0x9c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144e0d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144de4
	test dl, 0x80
	jne L144ddd
	{load} mov al, dl
L144ddd:
	test dh, 0x80
	jne L144de4
	{load} mov ah, dh
L144de4:
	test ax, 0x8080
	je L144e0d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144e0d
	test dl, 0x80
	jne L144e06
	{load} mov al, dl
L144e06:
	test dh, 0x80
	jne L144e0d
	{load} mov ah, dh
L144e0d:
	mov word ptr [edi + 0x9e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144e73
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144e4a
	test dl, 0x80
	jne L144e43
	{load} mov al, dl
L144e43:
	test dh, 0x80
	jne L144e4a
	{load} mov ah, dh
L144e4a:
	test ax, 0x8080
	je L144e73
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144e73
	test dl, 0x80
	jne L144e6c
	{load} mov al, dl
L144e6c:
	test dh, 0x80
	jne L144e73
	{load} mov ah, dh
L144e73:
	mov word ptr [edi + 0xa0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144ed9
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144eb0
	test dl, 0x80
	jne L144ea9
	{load} mov al, dl
L144ea9:
	test dh, 0x80
	jne L144eb0
	{load} mov ah, dh
L144eb0:
	test ax, 0x8080
	je L144ed9
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144ed9
	test dl, 0x80
	jne L144ed2
	{load} mov al, dl
L144ed2:
	test dh, 0x80
	jne L144ed9
	{load} mov ah, dh
L144ed9:
	mov word ptr [edi + 0xa2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144f3f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144f16
	test dl, 0x80
	jne L144f0f
	{load} mov al, dl
L144f0f:
	test dh, 0x80
	jne L144f16
	{load} mov ah, dh
L144f16:
	test ax, 0x8080
	je L144f3f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144f3f
	test dl, 0x80
	jne L144f38
	{load} mov al, dl
L144f38:
	test dh, 0x80
	jne L144f3f
	{load} mov ah, dh
L144f3f:
	mov word ptr [edi + 0xa4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L144fa5
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144f7c
	test dl, 0x80
	jne L144f75
	{load} mov al, dl
L144f75:
	test dh, 0x80
	jne L144f7c
	{load} mov ah, dh
L144f7c:
	test ax, 0x8080
	je L144fa5
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L144fa5
	test dl, 0x80
	jne L144f9e
	{load} mov al, dl
L144f9e:
	test dh, 0x80
	jne L144fa5
	{load} mov ah, dh
L144fa5:
	mov word ptr [edi + 0xa6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14500b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L144fe2
	test dl, 0x80
	jne L144fdb
	{load} mov al, dl
L144fdb:
	test dh, 0x80
	jne L144fe2
	{load} mov ah, dh
L144fe2:
	test ax, 0x8080
	je L14500b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14500b
	test dl, 0x80
	jne L145004
	{load} mov al, dl
L145004:
	test dh, 0x80
	jne L14500b
	{load} mov ah, dh
L14500b:
	mov word ptr [edi + 0xa8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145071
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145048
	test dl, 0x80
	jne L145041
	{load} mov al, dl
L145041:
	test dh, 0x80
	jne L145048
	{load} mov ah, dh
L145048:
	test ax, 0x8080
	je L145071
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145071
	test dl, 0x80
	jne L14506a
	{load} mov al, dl
L14506a:
	test dh, 0x80
	jne L145071
	{load} mov ah, dh
L145071:
	mov word ptr [edi + 0xaa], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1450d7
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1450ae
	test dl, 0x80
	jne L1450a7
	{load} mov al, dl
L1450a7:
	test dh, 0x80
	jne L1450ae
	{load} mov ah, dh
L1450ae:
	test ax, 0x8080
	je L1450d7
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1450d7
	test dl, 0x80
	jne L1450d0
	{load} mov al, dl
L1450d0:
	test dh, 0x80
	jne L1450d7
	{load} mov ah, dh
L1450d7:
	mov word ptr [edi + 0xac], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14513d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145114
	test dl, 0x80
	jne L14510d
	{load} mov al, dl
L14510d:
	test dh, 0x80
	jne L145114
	{load} mov ah, dh
L145114:
	test ax, 0x8080
	je L14513d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14513d
	test dl, 0x80
	jne L145136
	{load} mov al, dl
L145136:
	test dh, 0x80
	jne L14513d
	{load} mov ah, dh
L14513d:
	mov word ptr [edi + 0xae], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1451a3
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14517a
	test dl, 0x80
	jne L145173
	{load} mov al, dl
L145173:
	test dh, 0x80
	jne L14517a
	{load} mov ah, dh
L14517a:
	test ax, 0x8080
	je L1451a3
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1451a3
	test dl, 0x80
	jne L14519c
	{load} mov al, dl
L14519c:
	test dh, 0x80
	jne L1451a3
	{load} mov ah, dh
L1451a3:
	mov word ptr [edi + 0xb0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145209
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1451e0
	test dl, 0x80
	jne L1451d9
	{load} mov al, dl
L1451d9:
	test dh, 0x80
	jne L1451e0
	{load} mov ah, dh
L1451e0:
	test ax, 0x8080
	je L145209
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145209
	test dl, 0x80
	jne L145202
	{load} mov al, dl
L145202:
	test dh, 0x80
	jne L145209
	{load} mov ah, dh
L145209:
	mov word ptr [edi + 0xb2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14526f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145246
	test dl, 0x80
	jne L14523f
	{load} mov al, dl
L14523f:
	test dh, 0x80
	jne L145246
	{load} mov ah, dh
L145246:
	test ax, 0x8080
	je L14526f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14526f
	test dl, 0x80
	jne L145268
	{load} mov al, dl
L145268:
	test dh, 0x80
	jne L14526f
	{load} mov ah, dh
L14526f:
	mov word ptr [edi + 0xb4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1452d5
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1452ac
	test dl, 0x80
	jne L1452a5
	{load} mov al, dl
L1452a5:
	test dh, 0x80
	jne L1452ac
	{load} mov ah, dh
L1452ac:
	test ax, 0x8080
	je L1452d5
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1452d5
	test dl, 0x80
	jne L1452ce
	{load} mov al, dl
L1452ce:
	test dh, 0x80
	jne L1452d5
	{load} mov ah, dh
L1452d5:
	mov word ptr [edi + 0xb6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14533b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145312
	test dl, 0x80
	jne L14530b
	{load} mov al, dl
L14530b:
	test dh, 0x80
	jne L145312
	{load} mov ah, dh
L145312:
	test ax, 0x8080
	je L14533b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14533b
	test dl, 0x80
	jne L145334
	{load} mov al, dl
L145334:
	test dh, 0x80
	jne L14533b
	{load} mov ah, dh
L14533b:
	mov word ptr [edi + 0xb8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1453a1
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145378
	test dl, 0x80
	jne L145371
	{load} mov al, dl
L145371:
	test dh, 0x80
	jne L145378
	{load} mov ah, dh
L145378:
	test ax, 0x8080
	je L1453a1
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1453a1
	test dl, 0x80
	jne L14539a
	{load} mov al, dl
L14539a:
	test dh, 0x80
	jne L1453a1
	{load} mov ah, dh
L1453a1:
	mov word ptr [edi + 0xba], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145407
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1453de
	test dl, 0x80
	jne L1453d7
	{load} mov al, dl
L1453d7:
	test dh, 0x80
	jne L1453de
	{load} mov ah, dh
L1453de:
	test ax, 0x8080
	je L145407
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145407
	test dl, 0x80
	jne L145400
	{load} mov al, dl
L145400:
	test dh, 0x80
	jne L145407
	{load} mov ah, dh
L145407:
	mov word ptr [edi + 0xbc], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14546d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145444
	test dl, 0x80
	jne L14543d
	{load} mov al, dl
L14543d:
	test dh, 0x80
	jne L145444
	{load} mov ah, dh
L145444:
	test ax, 0x8080
	je L14546d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14546d
	test dl, 0x80
	jne L145466
	{load} mov al, dl
L145466:
	test dh, 0x80
	jne L14546d
	{load} mov ah, dh
L14546d:
	mov word ptr [edi + 0xbe], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1454d3
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1454aa
	test dl, 0x80
	jne L1454a3
	{load} mov al, dl
L1454a3:
	test dh, 0x80
	jne L1454aa
	{load} mov ah, dh
L1454aa:
	test ax, 0x8080
	je L1454d3
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1454d3
	test dl, 0x80
	jne L1454cc
	{load} mov al, dl
L1454cc:
	test dh, 0x80
	jne L1454d3
	{load} mov ah, dh
L1454d3:
	mov word ptr [edi + 0xc0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145539
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145510
	test dl, 0x80
	jne L145509
	{load} mov al, dl
L145509:
	test dh, 0x80
	jne L145510
	{load} mov ah, dh
L145510:
	test ax, 0x8080
	je L145539
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145539
	test dl, 0x80
	jne L145532
	{load} mov al, dl
L145532:
	test dh, 0x80
	jne L145539
	{load} mov ah, dh
L145539:
	mov word ptr [edi + 0xc2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14559f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145576
	test dl, 0x80
	jne L14556f
	{load} mov al, dl
L14556f:
	test dh, 0x80
	jne L145576
	{load} mov ah, dh
L145576:
	test ax, 0x8080
	je L14559f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14559f
	test dl, 0x80
	jne L145598
	{load} mov al, dl
L145598:
	test dh, 0x80
	jne L14559f
	{load} mov ah, dh
L14559f:
	mov word ptr [edi + 0xc4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145605
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1455dc
	test dl, 0x80
	jne L1455d5
	{load} mov al, dl
L1455d5:
	test dh, 0x80
	jne L1455dc
	{load} mov ah, dh
L1455dc:
	test ax, 0x8080
	je L145605
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145605
	test dl, 0x80
	jne L1455fe
	{load} mov al, dl
L1455fe:
	test dh, 0x80
	jne L145605
	{load} mov ah, dh
L145605:
	mov word ptr [edi + 0xc6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14566b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145642
	test dl, 0x80
	jne L14563b
	{load} mov al, dl
L14563b:
	test dh, 0x80
	jne L145642
	{load} mov ah, dh
L145642:
	test ax, 0x8080
	je L14566b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14566b
	test dl, 0x80
	jne L145664
	{load} mov al, dl
L145664:
	test dh, 0x80
	jne L14566b
	{load} mov ah, dh
L14566b:
	mov word ptr [edi + 0xc8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1456d1
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1456a8
	test dl, 0x80
	jne L1456a1
	{load} mov al, dl
L1456a1:
	test dh, 0x80
	jne L1456a8
	{load} mov ah, dh
L1456a8:
	test ax, 0x8080
	je L1456d1
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1456d1
	test dl, 0x80
	jne L1456ca
	{load} mov al, dl
L1456ca:
	test dh, 0x80
	jne L1456d1
	{load} mov ah, dh
L1456d1:
	mov word ptr [edi + 0xca], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145737
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14570e
	test dl, 0x80
	jne L145707
	{load} mov al, dl
L145707:
	test dh, 0x80
	jne L14570e
	{load} mov ah, dh
L14570e:
	test ax, 0x8080
	je L145737
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145737
	test dl, 0x80
	jne L145730
	{load} mov al, dl
L145730:
	test dh, 0x80
	jne L145737
	{load} mov ah, dh
L145737:
	mov word ptr [edi + 0xcc], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14579d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145774
	test dl, 0x80
	jne L14576d
	{load} mov al, dl
L14576d:
	test dh, 0x80
	jne L145774
	{load} mov ah, dh
L145774:
	test ax, 0x8080
	je L14579d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14579d
	test dl, 0x80
	jne L145796
	{load} mov al, dl
L145796:
	test dh, 0x80
	jne L14579d
	{load} mov ah, dh
L14579d:
	mov word ptr [edi + 0xce], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145803
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1457da
	test dl, 0x80
	jne L1457d3
	{load} mov al, dl
L1457d3:
	test dh, 0x80
	jne L1457da
	{load} mov ah, dh
L1457da:
	test ax, 0x8080
	je L145803
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145803
	test dl, 0x80
	jne L1457fc
	{load} mov al, dl
L1457fc:
	test dh, 0x80
	jne L145803
	{load} mov ah, dh
L145803:
	mov word ptr [edi + 0xd0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145869
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145840
	test dl, 0x80
	jne L145839
	{load} mov al, dl
L145839:
	test dh, 0x80
	jne L145840
	{load} mov ah, dh
L145840:
	test ax, 0x8080
	je L145869
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145869
	test dl, 0x80
	jne L145862
	{load} mov al, dl
L145862:
	test dh, 0x80
	jne L145869
	{load} mov ah, dh
L145869:
	mov word ptr [edi + 0xd2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1458cf
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1458a6
	test dl, 0x80
	jne L14589f
	{load} mov al, dl
L14589f:
	test dh, 0x80
	jne L1458a6
	{load} mov ah, dh
L1458a6:
	test ax, 0x8080
	je L1458cf
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1458cf
	test dl, 0x80
	jne L1458c8
	{load} mov al, dl
L1458c8:
	test dh, 0x80
	jne L1458cf
	{load} mov ah, dh
L1458cf:
	mov word ptr [edi + 0xd4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145935
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14590c
	test dl, 0x80
	jne L145905
	{load} mov al, dl
L145905:
	test dh, 0x80
	jne L14590c
	{load} mov ah, dh
L14590c:
	test ax, 0x8080
	je L145935
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145935
	test dl, 0x80
	jne L14592e
	{load} mov al, dl
L14592e:
	test dh, 0x80
	jne L145935
	{load} mov ah, dh
L145935:
	mov word ptr [edi + 0xd6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14599b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145972
	test dl, 0x80
	jne L14596b
	{load} mov al, dl
L14596b:
	test dh, 0x80
	jne L145972
	{load} mov ah, dh
L145972:
	test ax, 0x8080
	je L14599b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14599b
	test dl, 0x80
	jne L145994
	{load} mov al, dl
L145994:
	test dh, 0x80
	jne L14599b
	{load} mov ah, dh
L14599b:
	mov word ptr [edi + 0xd8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145a01
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1459d8
	test dl, 0x80
	jne L1459d1
	{load} mov al, dl
L1459d1:
	test dh, 0x80
	jne L1459d8
	{load} mov ah, dh
L1459d8:
	test ax, 0x8080
	je L145a01
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145a01
	test dl, 0x80
	jne L1459fa
	{load} mov al, dl
L1459fa:
	test dh, 0x80
	jne L145a01
	{load} mov ah, dh
L145a01:
	mov word ptr [edi + 0xda], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145a67
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145a3e
	test dl, 0x80
	jne L145a37
	{load} mov al, dl
L145a37:
	test dh, 0x80
	jne L145a3e
	{load} mov ah, dh
L145a3e:
	test ax, 0x8080
	je L145a67
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145a67
	test dl, 0x80
	jne L145a60
	{load} mov al, dl
L145a60:
	test dh, 0x80
	jne L145a67
	{load} mov ah, dh
L145a67:
	mov word ptr [edi + 0xdc], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145acd
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145aa4
	test dl, 0x80
	jne L145a9d
	{load} mov al, dl
L145a9d:
	test dh, 0x80
	jne L145aa4
	{load} mov ah, dh
L145aa4:
	test ax, 0x8080
	je L145acd
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145acd
	test dl, 0x80
	jne L145ac6
	{load} mov al, dl
L145ac6:
	test dh, 0x80
	jne L145acd
	{load} mov ah, dh
L145acd:
	mov word ptr [edi + 0xde], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145b33
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145b0a
	test dl, 0x80
	jne L145b03
	{load} mov al, dl
L145b03:
	test dh, 0x80
	jne L145b0a
	{load} mov ah, dh
L145b0a:
	test ax, 0x8080
	je L145b33
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145b33
	test dl, 0x80
	jne L145b2c
	{load} mov al, dl
L145b2c:
	test dh, 0x80
	jne L145b33
	{load} mov ah, dh
L145b33:
	mov word ptr [edi + 0xe0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145b99
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145b70
	test dl, 0x80
	jne L145b69
	{load} mov al, dl
L145b69:
	test dh, 0x80
	jne L145b70
	{load} mov ah, dh
L145b70:
	test ax, 0x8080
	je L145b99
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145b99
	test dl, 0x80
	jne L145b92
	{load} mov al, dl
L145b92:
	test dh, 0x80
	jne L145b99
	{load} mov ah, dh
L145b99:
	mov word ptr [edi + 0xe2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145bff
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145bd6
	test dl, 0x80
	jne L145bcf
	{load} mov al, dl
L145bcf:
	test dh, 0x80
	jne L145bd6
	{load} mov ah, dh
L145bd6:
	test ax, 0x8080
	je L145bff
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145bff
	test dl, 0x80
	jne L145bf8
	{load} mov al, dl
L145bf8:
	test dh, 0x80
	jne L145bff
	{load} mov ah, dh
L145bff:
	mov word ptr [edi + 0xe4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145c65
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145c3c
	test dl, 0x80
	jne L145c35
	{load} mov al, dl
L145c35:
	test dh, 0x80
	jne L145c3c
	{load} mov ah, dh
L145c3c:
	test ax, 0x8080
	je L145c65
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145c65
	test dl, 0x80
	jne L145c5e
	{load} mov al, dl
L145c5e:
	test dh, 0x80
	jne L145c65
	{load} mov ah, dh
L145c65:
	mov word ptr [edi + 0xe6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145ccb
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145ca2
	test dl, 0x80
	jne L145c9b
	{load} mov al, dl
L145c9b:
	test dh, 0x80
	jne L145ca2
	{load} mov ah, dh
L145ca2:
	test ax, 0x8080
	je L145ccb
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145ccb
	test dl, 0x80
	jne L145cc4
	{load} mov al, dl
L145cc4:
	test dh, 0x80
	jne L145ccb
	{load} mov ah, dh
L145ccb:
	mov word ptr [edi + 0xe8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145d31
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145d08
	test dl, 0x80
	jne L145d01
	{load} mov al, dl
L145d01:
	test dh, 0x80
	jne L145d08
	{load} mov ah, dh
L145d08:
	test ax, 0x8080
	je L145d31
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145d31
	test dl, 0x80
	jne L145d2a
	{load} mov al, dl
L145d2a:
	test dh, 0x80
	jne L145d31
	{load} mov ah, dh
L145d31:
	mov word ptr [edi + 0xea], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145d97
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145d6e
	test dl, 0x80
	jne L145d67
	{load} mov al, dl
L145d67:
	test dh, 0x80
	jne L145d6e
	{load} mov ah, dh
L145d6e:
	test ax, 0x8080
	je L145d97
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145d97
	test dl, 0x80
	jne L145d90
	{load} mov al, dl
L145d90:
	test dh, 0x80
	jne L145d97
	{load} mov ah, dh
L145d97:
	mov word ptr [edi + 0xec], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145dfd
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145dd4
	test dl, 0x80
	jne L145dcd
	{load} mov al, dl
L145dcd:
	test dh, 0x80
	jne L145dd4
	{load} mov ah, dh
L145dd4:
	test ax, 0x8080
	je L145dfd
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145dfd
	test dl, 0x80
	jne L145df6
	{load} mov al, dl
L145df6:
	test dh, 0x80
	jne L145dfd
	{load} mov ah, dh
L145dfd:
	mov word ptr [edi + 0xee], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145e63
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145e3a
	test dl, 0x80
	jne L145e33
	{load} mov al, dl
L145e33:
	test dh, 0x80
	jne L145e3a
	{load} mov ah, dh
L145e3a:
	test ax, 0x8080
	je L145e63
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145e63
	test dl, 0x80
	jne L145e5c
	{load} mov al, dl
L145e5c:
	test dh, 0x80
	jne L145e63
	{load} mov ah, dh
L145e63:
	mov word ptr [edi + 0xf0], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145ec9
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145ea0
	test dl, 0x80
	jne L145e99
	{load} mov al, dl
L145e99:
	test dh, 0x80
	jne L145ea0
	{load} mov ah, dh
L145ea0:
	test ax, 0x8080
	je L145ec9
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145ec9
	test dl, 0x80
	jne L145ec2
	{load} mov al, dl
L145ec2:
	test dh, 0x80
	jne L145ec9
	{load} mov ah, dh
L145ec9:
	mov word ptr [edi + 0xf2], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145f2f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145f06
	test dl, 0x80
	jne L145eff
	{load} mov al, dl
L145eff:
	test dh, 0x80
	jne L145f06
	{load} mov ah, dh
L145f06:
	test ax, 0x8080
	je L145f2f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145f2f
	test dl, 0x80
	jne L145f28
	{load} mov al, dl
L145f28:
	test dh, 0x80
	jne L145f2f
	{load} mov ah, dh
L145f2f:
	mov word ptr [edi + 0xf4], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145f95
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145f6c
	test dl, 0x80
	jne L145f65
	{load} mov al, dl
L145f65:
	test dh, 0x80
	jne L145f6c
	{load} mov ah, dh
L145f6c:
	test ax, 0x8080
	je L145f95
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145f95
	test dl, 0x80
	jne L145f8e
	{load} mov al, dl
L145f8e:
	test dh, 0x80
	jne L145f95
	{load} mov ah, dh
L145f95:
	mov word ptr [edi + 0xf6], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L145ffb
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L145fd2
	test dl, 0x80
	jne L145fcb
	{load} mov al, dl
L145fcb:
	test dh, 0x80
	jne L145fd2
	{load} mov ah, dh
L145fd2:
	test ax, 0x8080
	je L145ffb
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L145ffb
	test dl, 0x80
	jne L145ff4
	{load} mov al, dl
L145ff4:
	test dh, 0x80
	jne L145ffb
	{load} mov ah, dh
L145ffb:
	mov word ptr [edi + 0xf8], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146061
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146038
	test dl, 0x80
	jne L146031
	{load} mov al, dl
L146031:
	test dh, 0x80
	jne L146038
	{load} mov ah, dh
L146038:
	test ax, 0x8080
	je L146061
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146061
	test dl, 0x80
	jne L14605a
	{load} mov al, dl
L14605a:
	test dh, 0x80
	jne L146061
	{load} mov ah, dh
L146061:
	mov word ptr [edi + 0xfa], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1460c7
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14609e
	test dl, 0x80
	jne L146097
	{load} mov al, dl
L146097:
	test dh, 0x80
	jne L14609e
	{load} mov ah, dh
L14609e:
	test ax, 0x8080
	je L1460c7
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1460c7
	test dl, 0x80
	jne L1460c0
	{load} mov al, dl
L1460c0:
	test dh, 0x80
	jne L1460c7
	{load} mov ah, dh
L1460c7:
	mov word ptr [edi + 0xfc], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14612d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146104
	test dl, 0x80
	jne L1460fd
	{load} mov al, dl
L1460fd:
	test dh, 0x80
	jne L146104
	{load} mov ah, dh
L146104:
	test ax, 0x8080
	je L14612d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14612d
	test dl, 0x80
	jne L146126
	{load} mov al, dl
L146126:
	test dh, 0x80
	jne L14612d
	{load} mov ah, dh
L14612d:
	mov word ptr [edi + 0xfe], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146193
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14616a
	test dl, 0x80
	jne L146163
	{load} mov al, dl
L146163:
	test dh, 0x80
	jne L14616a
	{load} mov ah, dh
L14616a:
	test ax, 0x8080
	je L146193
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146193
	test dl, 0x80
	jne L14618c
	{load} mov al, dl
L14618c:
	test dh, 0x80
	jne L146193
	{load} mov ah, dh
L146193:
	mov word ptr [edi + 0x100], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1461f9
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1461d0
	test dl, 0x80
	jne L1461c9
	{load} mov al, dl
L1461c9:
	test dh, 0x80
	jne L1461d0
	{load} mov ah, dh
L1461d0:
	test ax, 0x8080
	je L1461f9
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1461f9
	test dl, 0x80
	jne L1461f2
	{load} mov al, dl
L1461f2:
	test dh, 0x80
	jne L1461f9
	{load} mov ah, dh
L1461f9:
	mov word ptr [edi + 0x102], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14625f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146236
	test dl, 0x80
	jne L14622f
	{load} mov al, dl
L14622f:
	test dh, 0x80
	jne L146236
	{load} mov ah, dh
L146236:
	test ax, 0x8080
	je L14625f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14625f
	test dl, 0x80
	jne L146258
	{load} mov al, dl
L146258:
	test dh, 0x80
	jne L14625f
	{load} mov ah, dh
L14625f:
	mov word ptr [edi + 0x104], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1462c5
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14629c
	test dl, 0x80
	jne L146295
	{load} mov al, dl
L146295:
	test dh, 0x80
	jne L14629c
	{load} mov ah, dh
L14629c:
	test ax, 0x8080
	je L1462c5
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1462c5
	test dl, 0x80
	jne L1462be
	{load} mov al, dl
L1462be:
	test dh, 0x80
	jne L1462c5
	{load} mov ah, dh
L1462c5:
	mov word ptr [edi + 0x106], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14632b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146302
	test dl, 0x80
	jne L1462fb
	{load} mov al, dl
L1462fb:
	test dh, 0x80
	jne L146302
	{load} mov ah, dh
L146302:
	test ax, 0x8080
	je L14632b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14632b
	test dl, 0x80
	jne L146324
	{load} mov al, dl
L146324:
	test dh, 0x80
	jne L14632b
	{load} mov ah, dh
L14632b:
	mov word ptr [edi + 0x108], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146391
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146368
	test dl, 0x80
	jne L146361
	{load} mov al, dl
L146361:
	test dh, 0x80
	jne L146368
	{load} mov ah, dh
L146368:
	test ax, 0x8080
	je L146391
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146391
	test dl, 0x80
	jne L14638a
	{load} mov al, dl
L14638a:
	test dh, 0x80
	jne L146391
	{load} mov ah, dh
L146391:
	mov word ptr [edi + 0x10a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1463f7
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1463ce
	test dl, 0x80
	jne L1463c7
	{load} mov al, dl
L1463c7:
	test dh, 0x80
	jne L1463ce
	{load} mov ah, dh
L1463ce:
	test ax, 0x8080
	je L1463f7
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1463f7
	test dl, 0x80
	jne L1463f0
	{load} mov al, dl
L1463f0:
	test dh, 0x80
	jne L1463f7
	{load} mov ah, dh
L1463f7:
	mov word ptr [edi + 0x10c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14645d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146434
	test dl, 0x80
	jne L14642d
	{load} mov al, dl
L14642d:
	test dh, 0x80
	jne L146434
	{load} mov ah, dh
L146434:
	test ax, 0x8080
	je L14645d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14645d
	test dl, 0x80
	jne L146456
	{load} mov al, dl
L146456:
	test dh, 0x80
	jne L14645d
	{load} mov ah, dh
L14645d:
	mov word ptr [edi + 0x10e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1464c3
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L14649a
	test dl, 0x80
	jne L146493
	{load} mov al, dl
L146493:
	test dh, 0x80
	jne L14649a
	{load} mov ah, dh
L14649a:
	test ax, 0x8080
	je L1464c3
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1464c3
	test dl, 0x80
	jne L1464bc
	{load} mov al, dl
L1464bc:
	test dh, 0x80
	jne L1464c3
	{load} mov ah, dh
L1464c3:
	mov word ptr [edi + 0x110], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146529
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146500
	test dl, 0x80
	jne L1464f9
	{load} mov al, dl
L1464f9:
	test dh, 0x80
	jne L146500
	{load} mov ah, dh
L146500:
	test ax, 0x8080
	je L146529
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146529
	test dl, 0x80
	jne L146522
	{load} mov al, dl
L146522:
	test dh, 0x80
	jne L146529
	{load} mov ah, dh
L146529:
	mov word ptr [edi + 0x112], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14658f
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146566
	test dl, 0x80
	jne L14655f
	{load} mov al, dl
L14655f:
	test dh, 0x80
	jne L146566
	{load} mov ah, dh
L146566:
	test ax, 0x8080
	je L14658f
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14658f
	test dl, 0x80
	jne L146588
	{load} mov al, dl
L146588:
	test dh, 0x80
	jne L14658f
	{load} mov ah, dh
L14658f:
	mov word ptr [edi + 0x114], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1465f5
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1465cc
	test dl, 0x80
	jne L1465c5
	{load} mov al, dl
L1465c5:
	test dh, 0x80
	jne L1465cc
	{load} mov ah, dh
L1465cc:
	test ax, 0x8080
	je L1465f5
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1465f5
	test dl, 0x80
	jne L1465ee
	{load} mov al, dl
L1465ee:
	test dh, 0x80
	jne L1465f5
	{load} mov ah, dh
L1465f5:
	mov word ptr [edi + 0x116], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14665b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146632
	test dl, 0x80
	jne L14662b
	{load} mov al, dl
L14662b:
	test dh, 0x80
	jne L146632
	{load} mov ah, dh
L146632:
	test ax, 0x8080
	je L14665b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14665b
	test dl, 0x80
	jne L146654
	{load} mov al, dl
L146654:
	test dh, 0x80
	jne L14665b
	{load} mov ah, dh
L14665b:
	mov word ptr [edi + 0x118], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1466c1
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146698
	test dl, 0x80
	jne L146691
	{load} mov al, dl
L146691:
	test dh, 0x80
	jne L146698
	{load} mov ah, dh
L146698:
	test ax, 0x8080
	je L1466c1
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1466c1
	test dl, 0x80
	jne L1466ba
	{load} mov al, dl
L1466ba:
	test dh, 0x80
	jne L1466c1
	{load} mov ah, dh
L1466c1:
	mov word ptr [edi + 0x11a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146727
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1466fe
	test dl, 0x80
	jne L1466f7
	{load} mov al, dl
L1466f7:
	test dh, 0x80
	jne L1466fe
	{load} mov ah, dh
L1466fe:
	test ax, 0x8080
	je L146727
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146727
	test dl, 0x80
	jne L146720
	{load} mov al, dl
L146720:
	test dh, 0x80
	jne L146727
	{load} mov ah, dh
L146727:
	mov word ptr [edi + 0x11c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14678d
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146764
	test dl, 0x80
	jne L14675d
	{load} mov al, dl
L14675d:
	test dh, 0x80
	jne L146764
	{load} mov ah, dh
L146764:
	test ax, 0x8080
	je L14678d
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14678d
	test dl, 0x80
	jne L146786
	{load} mov al, dl
L146786:
	test dh, 0x80
	jne L14678d
	{load} mov ah, dh
L14678d:
	mov word ptr [edi + 0x11e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1467f3
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1467ca
	test dl, 0x80
	jne L1467c3
	{load} mov al, dl
L1467c3:
	test dh, 0x80
	jne L1467ca
	{load} mov ah, dh
L1467ca:
	test ax, 0x8080
	je L1467f3
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1467f3
	test dl, 0x80
	jne L1467ec
	{load} mov al, dl
L1467ec:
	test dh, 0x80
	jne L1467f3
	{load} mov ah, dh
L1467f3:
	mov word ptr [edi + 0x120], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146859
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146830
	test dl, 0x80
	jne L146829
	{load} mov al, dl
L146829:
	test dh, 0x80
	jne L146830
	{load} mov ah, dh
L146830:
	test ax, 0x8080
	je L146859
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146859
	test dl, 0x80
	jne L146852
	{load} mov al, dl
L146852:
	test dh, 0x80
	jne L146859
	{load} mov ah, dh
L146859:
	mov word ptr [edi + 0x122], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1468bf
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146896
	test dl, 0x80
	jne L14688f
	{load} mov al, dl
L14688f:
	test dh, 0x80
	jne L146896
	{load} mov ah, dh
L146896:
	test ax, 0x8080
	je L1468bf
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1468bf
	test dl, 0x80
	jne L1468b8
	{load} mov al, dl
L1468b8:
	test dh, 0x80
	jne L1468bf
	{load} mov ah, dh
L1468bf:
	mov word ptr [edi + 0x124], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146925
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1468fc
	test dl, 0x80
	jne L1468f5
	{load} mov al, dl
L1468f5:
	test dh, 0x80
	jne L1468fc
	{load} mov ah, dh
L1468fc:
	test ax, 0x8080
	je L146925
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146925
	test dl, 0x80
	jne L14691e
	{load} mov al, dl
L14691e:
	test dh, 0x80
	jne L146925
	{load} mov ah, dh
L146925:
	mov word ptr [edi + 0x126], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L14698b
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146962
	test dl, 0x80
	jne L14695b
	{load} mov al, dl
L14695b:
	test dh, 0x80
	jne L146962
	{load} mov ah, dh
L146962:
	test ax, 0x8080
	je L14698b
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L14698b
	test dl, 0x80
	jne L146984
	{load} mov al, dl
L146984:
	test dh, 0x80
	jne L14698b
	{load} mov ah, dh
L14698b:
	mov word ptr [edi + 0x128], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L1469f1
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L1469c8
	test dl, 0x80
	jne L1469c1
	{load} mov al, dl
L1469c1:
	test dh, 0x80
	jne L1469c8
	{load} mov ah, dh
L1469c8:
	test ax, 0x8080
	je L1469f1
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L1469f1
	test dl, 0x80
	jne L1469ea
	{load} mov al, dl
L1469ea:
	test dh, 0x80
	jne L1469f1
	{load} mov ah, dh
L1469f1:
	mov word ptr [edi + 0x12a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146a57
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146a2e
	test dl, 0x80
	jne L146a27
	{load} mov al, dl
L146a27:
	test dh, 0x80
	jne L146a2e
	{load} mov ah, dh
L146a2e:
	test ax, 0x8080
	je L146a57
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146a57
	test dl, 0x80
	jne L146a50
	{load} mov al, dl
L146a50:
	test dh, 0x80
	jne L146a57
	{load} mov ah, dh
L146a57:
	mov word ptr [edi + 0x12c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146abd
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146a94
	test dl, 0x80
	jne L146a8d
	{load} mov al, dl
L146a8d:
	test dh, 0x80
	jne L146a94
	{load} mov ah, dh
L146a94:
	test ax, 0x8080
	je L146abd
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146abd
	test dl, 0x80
	jne L146ab6
	{load} mov al, dl
L146ab6:
	test dh, 0x80
	jne L146abd
	{load} mov ah, dh
L146abd:
	mov word ptr [edi + 0x12e], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146b23
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146afa
	test dl, 0x80
	jne L146af3
	{load} mov al, dl
L146af3:
	test dh, 0x80
	jne L146afa
	{load} mov ah, dh
L146afa:
	test ax, 0x8080
	je L146b23
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146b23
	test dl, 0x80
	jne L146b1c
	{load} mov al, dl
L146b1c:
	test dh, 0x80
	jne L146b23
	{load} mov ah, dh
L146b23:
	mov word ptr [edi + 0x130], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146b89
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146b60
	test dl, 0x80
	jne L146b59
	{load} mov al, dl
L146b59:
	test dh, 0x80
	jne L146b60
	{load} mov ah, dh
L146b60:
	test ax, 0x8080
	je L146b89
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146b89
	test dl, 0x80
	jne L146b82
	{load} mov al, dl
L146b82:
	test dh, 0x80
	jne L146b89
	{load} mov ah, dh
L146b89:
	mov word ptr [edi + 0x132], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146bef
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146bc6
	test dl, 0x80
	jne L146bbf
	{load} mov al, dl
L146bbf:
	test dh, 0x80
	jne L146bc6
	{load} mov ah, dh
L146bc6:
	test ax, 0x8080
	je L146bef
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146bef
	test dl, 0x80
	jne L146be8
	{load} mov al, dl
L146be8:
	test dh, 0x80
	jne L146bef
	{load} mov ah, dh
L146bef:
	mov word ptr [edi + 0x134], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146c55
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146c2c
	test dl, 0x80
	jne L146c25
	{load} mov al, dl
L146c25:
	test dh, 0x80
	jne L146c2c
	{load} mov ah, dh
L146c2c:
	test ax, 0x8080
	je L146c55
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146c55
	test dl, 0x80
	jne L146c4e
	{load} mov al, dl
L146c4e:
	test dh, 0x80
	jne L146c55
	{load} mov ah, dh
L146c55:
	mov word ptr [edi + 0x136], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146cbb
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146c92
	test dl, 0x80
	jne L146c8b
	{load} mov al, dl
L146c8b:
	test dh, 0x80
	jne L146c92
	{load} mov ah, dh
L146c92:
	test ax, 0x8080
	je L146cbb
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146cbb
	test dl, 0x80
	jne L146cb4
	{load} mov al, dl
L146cb4:
	test dh, 0x80
	jne L146cbb
	{load} mov ah, dh
L146cbb:
	mov word ptr [edi + 0x138], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146d21
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146cf8
	test dl, 0x80
	jne L146cf1
	{load} mov al, dl
L146cf1:
	test dh, 0x80
	jne L146cf8
	{load} mov ah, dh
L146cf8:
	test ax, 0x8080
	je L146d21
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146d21
	test dl, 0x80
	jne L146d1a
	{load} mov al, dl
L146d1a:
	test dh, 0x80
	jne L146d21
	{load} mov ah, dh
L146d21:
	mov word ptr [edi + 0x13a], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146d87
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146d5e
	test dl, 0x80
	jne L146d57
	{load} mov al, dl
L146d57:
	test dh, 0x80
	jne L146d5e
	{load} mov ah, dh
L146d5e:
	test ax, 0x8080
	je L146d87
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146d87
	test dl, 0x80
	jne L146d80
	{load} mov al, dl
L146d80:
	test dh, 0x80
	jne L146d87
	{load} mov ah, dh
L146d87:
	mov word ptr [edi + 0x13c], ax
	mov al, byte ptr [ecx + 0x7fffffff]
	mov ah, byte ptr [ecx + 0x7fffffff]
	test eax, 0x8080
	je L146ded
	{load} mov edx, eax
	mov al, byte ptr [ebx + 0x7fffffff]
	mov ah, byte ptr [ebx + 0x7fffffff]
	cmp dx, 0x8080
	je L146dc4
	test dl, 0x80
	jne L146dbd
	{load} mov al, dl
L146dbd:
	test dh, 0x80
	jne L146dc4
	{load} mov ah, dh
L146dc4:
	test ax, 0x8080
	je L146ded
	{load} mov edx, eax
	mov al, byte ptr [esi + 0x7fffffff]
	mov ah, byte ptr [esi + 0x7fffffff]
	cmp dx, 0x8080
	je L146ded
	test dl, 0x80
	jne L146de6
	{load} mov al, dl
L146de6:
	test dh, 0x80
	jne L146ded
	{load} mov ah, dh
L146ded:
	mov word ptr [edi + 0x13e], ax
	mov eax, dword ptr [ebp + 0x2c]
	add dword ptr [ebp - 4], eax
L146dfa:
	cmp word ptr [ebp - 2], 0
	je L146e11
	sub word ptr [ebp - 2], 1
	add ecx, dword ptr [ebp + 0x18]
	add ebx, dword ptr [ebp + 0x1c]
	add esi, dword ptr [ebp + 0x20]
	jmp L146dfa
L146e11:
	add edi, dword ptr [ebp + 0x24]
	dec dword ptr [ebp + 0x28]
	jne L142e34
L146e1d:
	popad
	leave
	ret
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
L146e25:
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
	jne L146e25
	popad
	ret

/* 0x146e84 */
.globl gfx_copy_view_linear
gfx_copy_view_linear:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov ecx, 0xa8
	jmp L146e90
L146e90:
	jmp L146e92
L146e92:
	jmp L146e94
L146e94:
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
	jne L146e94
	popad
	ret

/* 0x1471a7 */
.globl gfx_copy_view_planar
gfx_copy_view_planar:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov ch, 0xa8
	mov edx, 0x3c4
	{load} xor ebx, ebx
L1471b5:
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
	jne L1471b5
	add esi, 0x140
	add edi, 0x50
	dec ch
	jne L1471b5
	popad
	ret

/* 0x14744a */
.globl gfx_copy_screen_planar
gfx_copy_screen_planar:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov ebx, 0
L147454:
	{load} mov ecx, ebx
	mov ah, 1
	shl ah, cl
	mov al, 2
	mov edx, 0x3c4
	out dx, ax
	mov ecx, 0x1f40
L147468:
	mov eax, dword ptr [esi]
	mov ah, byte ptr [esi + 4]
	mov word ptr [edi], ax
	add esi, 8
	add edi, 2
	dec ecx
	jne L147468
	sub esi, 0xf9ff
	sub edi, 0x3e80
	inc ebx
	cmp ebx, 4
	jne L147454
	popad
	ret

/* 0x14748d */
.globl gfx_copy_rows_planar
gfx_copy_rows_planar:
	push ebp
	{load} mov ebp, esp
	add esp, -4
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov dword ptr [ebp - 4], ebx
	mov ebx, 0
L1474a0:
	{load} mov ecx, ebx
	mov ah, 1
	shl ah, cl
	mov al, 2
	mov edx, 0x3c4
	out dx, ax
	mov ecx, dword ptr [ebp - 4]
L1474b2:
	mov eax, dword ptr [esi]
	mov ah, byte ptr [esi + 4]
	mov word ptr [edi], ax
	add esi, 8
	add edi, 2
	dec ecx
	jne L1474b2
	mov eax, dword ptr [ebp - 4]
	{load} add eax, eax
	{load} sub edi, eax
	shl eax, 2
	dec eax
	{load} sub esi, eax
	inc ebx
	cmp ebx, 4
	jne L1474a0
	popad
	leave
	ret
	push ebp
	{load} mov ebp, esp
	add esp, -0x18
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov dword ptr [ebp - 4], ebx
	mov dword ptr [ebp - 8], ecx
	mov ecx, 0x28
	sub ecx, dword ptr [ebp - 8]
	{load} add ecx, ecx
	mov dword ptr [ebp - 0x10], ecx
	shl ecx, 2
	mov dword ptr [ebp - 0xc], ecx
	mov eax, 0x50
	mul dword ptr [ebp - 4]
	mov dword ptr [ebp - 0x18], eax
	mov eax, dword ptr [ebp - 8]
	mul dword ptr [ebp - 4]
	shl eax, 3
	dec eax
	mov dword ptr [ebp - 0x14], eax
	mov ebx, 0
L14751a:
	{load} mov ecx, ebx
	mov ah, 1
	shl ah, cl
	mov al, 2
	mov edx, 0x3c4
	out dx, ax
	mov edx, dword ptr [ebp - 4]
L14752c:
	mov ecx, dword ptr [ebp - 8]
L14752f:
	mov eax, dword ptr [esi]
	mov ah, byte ptr [esi + 4]
	mov word ptr [edi], ax
	add esi, 8
	add edi, 2
	dec ecx
	jne L14752f
	add edi, dword ptr [ebp - 0x10]
	dec edx
	jne L14752c
	sub esi, dword ptr [ebp - 0x14]
	sub edi, dword ptr [ebp - 0x18]
	inc ebx
	cmp ebx, 4
	jne L14751a
	popad
	leave
	ret
	mov eax, 0x1f8
	{load} add eax, eax
	{load} sub edi, eax
	mov eax, 0x3f0
	shl eax, 2
	dec eax
	{load} sub esi, eax
	inc ebx
	cmp ebx, 4
	jne L14751a
	popad
	leave
	ret

/* 0x147572 */
.globl gfx_blit_sprite
gfx_blit_sprite:
	pushad
	{load} or ebx, ebx
	je L14759f
	{load} or ecx, ecx
	je L14759f
	{load} mov esi, eax
	{load} mov edi, edx
	dec esi
	dec edi
L147581:
	{load} mov edx, ebx
L147583:
	mov al, byte ptr [edx + esi]
	test al, 0x80
	jne L14758d
	mov byte ptr [edx + edi], al
L14758d:
	dec edx
	jne L147583
	add esi, 0x140
	add edi, 0x140
	dec ecx
	jne L147581
L14759f:
	popad
	ret

/* 0x1475a1 */
.globl gfx_blit_sprite_scaled
gfx_blit_sprite_scaled:
	push ebp
	{load} mov ebp, esp
	add esp, -0x14
	pushad
	mov eax, dword ptr [ebp + 0x18]
	shl eax, 0x10
	mov dword ptr [ebp - 0x10], eax
	mov eax, dword ptr [ebp + 0x18]
	shr eax, 0x10
	mov dword ptr [ebp - 0x14], eax
	cmp dword ptr [ebp + 0x10], 0
	je L14761c
	cmp dword ptr [ebp + 0x14], 0
	je L14761c
	mov esi, dword ptr [ebp + 8]
	mov edi, dword ptr [ebp + 0xc]
	mov eax, 0x140
	sub eax, dword ptr [ebp + 0x10]
	mov dword ptr [ebp - 0xc], eax
	mov dword ptr [ebp - 8], 0
	{load} xor ecx, ecx
L1475e0:
	{load} xor edx, edx
	mov eax, dword ptr [ebp + 0x10]
	mov dword ptr [ebp - 4], eax
	push esi
L1475e9:
	mov al, byte ptr [esi]
	test al, 0x80
	jne L1475f1
	mov byte ptr [edi], al
L1475f1:
	inc edi
	add edx, dword ptr [ebp - 0x10]
	adc esi, dword ptr [ebp - 0x14]
	dec dword ptr [ebp - 4]
	jne L1475e9
	pop esi
	mov eax, dword ptr [ebp - 0x14]
	add ecx, dword ptr [ebp - 0x10]
	adc dword ptr [ebp - 8], eax
	je L147614
L147609:
	add esi, 0x140
	dec dword ptr [ebp - 8]
	jne L147609
L147614:
	add edi, dword ptr [ebp - 0xc]
	dec dword ptr [ebp + 0x14]
	jne L1475e0
L14761c:
	popad
	leave
	ret

/* 0x14761f */
.globl gfx_overlay_msg_line
gfx_overlay_msg_line:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	mov ecx, 9
	jmp L14762b
L14762b:
	jmp L14762d
L14762d:
	jmp L147630
	nop
L147630:
	mov eax, dword ptr [esi]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147667
	mov edx, dword ptr [edi]
	cmp eax, 0x80808080
	je L147667
	test al, 0x80
	jne L14764a
	{load} mov dl, al
L14764a:
	test ah, 0x80
	jne L147651
	{load} mov dh, ah
L147651:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14765d
	{load} mov dl, al
L14765d:
	test ah, 0x80
	jne L147664
	{load} mov dh, ah
L147664:
	rol edx, 0x10
L147667:
	mov dword ptr [edi], edx
	mov eax, dword ptr [esi + 4]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1476a2
	mov edx, dword ptr [edi + 4]
	cmp eax, 0x80808080
	je L1476a2
	test al, 0x80
	jne L147685
	{load} mov dl, al
L147685:
	test ah, 0x80
	jne L14768c
	{load} mov dh, ah
L14768c:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147698
	{load} mov dl, al
L147698:
	test ah, 0x80
	jne L14769f
	{load} mov dh, ah
L14769f:
	rol edx, 0x10
L1476a2:
	mov dword ptr [edi + 4], edx
	mov eax, dword ptr [esi + 8]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1476de
	mov edx, dword ptr [edi + 8]
	cmp eax, 0x80808080
	je L1476de
	test al, 0x80
	jne L1476c1
	{load} mov dl, al
L1476c1:
	test ah, 0x80
	jne L1476c8
	{load} mov dh, ah
L1476c8:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1476d4
	{load} mov dl, al
L1476d4:
	test ah, 0x80
	jne L1476db
	{load} mov dh, ah
L1476db:
	rol edx, 0x10
L1476de:
	mov dword ptr [edi + 8], edx
	mov eax, dword ptr [esi + 0xc]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14771a
	mov edx, dword ptr [edi + 0xc]
	cmp eax, 0x80808080
	je L14771a
	test al, 0x80
	jne L1476fd
	{load} mov dl, al
L1476fd:
	test ah, 0x80
	jne L147704
	{load} mov dh, ah
L147704:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147710
	{load} mov dl, al
L147710:
	test ah, 0x80
	jne L147717
	{load} mov dh, ah
L147717:
	rol edx, 0x10
L14771a:
	mov dword ptr [edi + 0xc], edx
	mov eax, dword ptr [esi + 0x10]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147756
	mov edx, dword ptr [edi + 0x10]
	cmp eax, 0x80808080
	je L147756
	test al, 0x80
	jne L147739
	{load} mov dl, al
L147739:
	test ah, 0x80
	jne L147740
	{load} mov dh, ah
L147740:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14774c
	{load} mov dl, al
L14774c:
	test ah, 0x80
	jne L147753
	{load} mov dh, ah
L147753:
	rol edx, 0x10
L147756:
	mov dword ptr [edi + 0x10], edx
	mov eax, dword ptr [esi + 0x14]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147792
	mov edx, dword ptr [edi + 0x14]
	cmp eax, 0x80808080
	je L147792
	test al, 0x80
	jne L147775
	{load} mov dl, al
L147775:
	test ah, 0x80
	jne L14777c
	{load} mov dh, ah
L14777c:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147788
	{load} mov dl, al
L147788:
	test ah, 0x80
	jne L14778f
	{load} mov dh, ah
L14778f:
	rol edx, 0x10
L147792:
	mov dword ptr [edi + 0x14], edx
	mov eax, dword ptr [esi + 0x18]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1477ce
	mov edx, dword ptr [edi + 0x18]
	cmp eax, 0x80808080
	je L1477ce
	test al, 0x80
	jne L1477b1
	{load} mov dl, al
L1477b1:
	test ah, 0x80
	jne L1477b8
	{load} mov dh, ah
L1477b8:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1477c4
	{load} mov dl, al
L1477c4:
	test ah, 0x80
	jne L1477cb
	{load} mov dh, ah
L1477cb:
	rol edx, 0x10
L1477ce:
	mov dword ptr [edi + 0x18], edx
	mov eax, dword ptr [esi + 0x1c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14780a
	mov edx, dword ptr [edi + 0x1c]
	cmp eax, 0x80808080
	je L14780a
	test al, 0x80
	jne L1477ed
	{load} mov dl, al
L1477ed:
	test ah, 0x80
	jne L1477f4
	{load} mov dh, ah
L1477f4:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147800
	{load} mov dl, al
L147800:
	test ah, 0x80
	jne L147807
	{load} mov dh, ah
L147807:
	rol edx, 0x10
L14780a:
	mov dword ptr [edi + 0x1c], edx
	mov eax, dword ptr [esi + 0x20]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147846
	mov edx, dword ptr [edi + 0x20]
	cmp eax, 0x80808080
	je L147846
	test al, 0x80
	jne L147829
	{load} mov dl, al
L147829:
	test ah, 0x80
	jne L147830
	{load} mov dh, ah
L147830:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14783c
	{load} mov dl, al
L14783c:
	test ah, 0x80
	jne L147843
	{load} mov dh, ah
L147843:
	rol edx, 0x10
L147846:
	mov dword ptr [edi + 0x20], edx
	mov eax, dword ptr [esi + 0x24]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147882
	mov edx, dword ptr [edi + 0x24]
	cmp eax, 0x80808080
	je L147882
	test al, 0x80
	jne L147865
	{load} mov dl, al
L147865:
	test ah, 0x80
	jne L14786c
	{load} mov dh, ah
L14786c:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147878
	{load} mov dl, al
L147878:
	test ah, 0x80
	jne L14787f
	{load} mov dh, ah
L14787f:
	rol edx, 0x10
L147882:
	mov dword ptr [edi + 0x24], edx
	mov eax, dword ptr [esi + 0x28]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1478be
	mov edx, dword ptr [edi + 0x28]
	cmp eax, 0x80808080
	je L1478be
	test al, 0x80
	jne L1478a1
	{load} mov dl, al
L1478a1:
	test ah, 0x80
	jne L1478a8
	{load} mov dh, ah
L1478a8:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1478b4
	{load} mov dl, al
L1478b4:
	test ah, 0x80
	jne L1478bb
	{load} mov dh, ah
L1478bb:
	rol edx, 0x10
L1478be:
	mov dword ptr [edi + 0x28], edx
	mov eax, dword ptr [esi + 0x2c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1478fa
	mov edx, dword ptr [edi + 0x2c]
	cmp eax, 0x80808080
	je L1478fa
	test al, 0x80
	jne L1478dd
	{load} mov dl, al
L1478dd:
	test ah, 0x80
	jne L1478e4
	{load} mov dh, ah
L1478e4:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1478f0
	{load} mov dl, al
L1478f0:
	test ah, 0x80
	jne L1478f7
	{load} mov dh, ah
L1478f7:
	rol edx, 0x10
L1478fa:
	mov dword ptr [edi + 0x2c], edx
	mov eax, dword ptr [esi + 0x30]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147936
	mov edx, dword ptr [edi + 0x30]
	cmp eax, 0x80808080
	je L147936
	test al, 0x80
	jne L147919
	{load} mov dl, al
L147919:
	test ah, 0x80
	jne L147920
	{load} mov dh, ah
L147920:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14792c
	{load} mov dl, al
L14792c:
	test ah, 0x80
	jne L147933
	{load} mov dh, ah
L147933:
	rol edx, 0x10
L147936:
	mov dword ptr [edi + 0x30], edx
	mov eax, dword ptr [esi + 0x34]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147972
	mov edx, dword ptr [edi + 0x34]
	cmp eax, 0x80808080
	je L147972
	test al, 0x80
	jne L147955
	{load} mov dl, al
L147955:
	test ah, 0x80
	jne L14795c
	{load} mov dh, ah
L14795c:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147968
	{load} mov dl, al
L147968:
	test ah, 0x80
	jne L14796f
	{load} mov dh, ah
L14796f:
	rol edx, 0x10
L147972:
	mov dword ptr [edi + 0x34], edx
	mov eax, dword ptr [esi + 0x38]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1479ae
	mov edx, dword ptr [edi + 0x38]
	cmp eax, 0x80808080
	je L1479ae
	test al, 0x80
	jne L147991
	{load} mov dl, al
L147991:
	test ah, 0x80
	jne L147998
	{load} mov dh, ah
L147998:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1479a4
	{load} mov dl, al
L1479a4:
	test ah, 0x80
	jne L1479ab
	{load} mov dh, ah
L1479ab:
	rol edx, 0x10
L1479ae:
	mov dword ptr [edi + 0x38], edx
	mov eax, dword ptr [esi + 0x3c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1479ea
	mov edx, dword ptr [edi + 0x3c]
	cmp eax, 0x80808080
	je L1479ea
	test al, 0x80
	jne L1479cd
	{load} mov dl, al
L1479cd:
	test ah, 0x80
	jne L1479d4
	{load} mov dh, ah
L1479d4:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1479e0
	{load} mov dl, al
L1479e0:
	test ah, 0x80
	jne L1479e7
	{load} mov dh, ah
L1479e7:
	rol edx, 0x10
L1479ea:
	mov dword ptr [edi + 0x3c], edx
	mov eax, dword ptr [esi + 0x40]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147a26
	mov edx, dword ptr [edi + 0x40]
	cmp eax, 0x80808080
	je L147a26
	test al, 0x80
	jne L147a09
	{load} mov dl, al
L147a09:
	test ah, 0x80
	jne L147a10
	{load} mov dh, ah
L147a10:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147a1c
	{load} mov dl, al
L147a1c:
	test ah, 0x80
	jne L147a23
	{load} mov dh, ah
L147a23:
	rol edx, 0x10
L147a26:
	mov dword ptr [edi + 0x40], edx
	mov eax, dword ptr [esi + 0x44]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147a62
	mov edx, dword ptr [edi + 0x44]
	cmp eax, 0x80808080
	je L147a62
	test al, 0x80
	jne L147a45
	{load} mov dl, al
L147a45:
	test ah, 0x80
	jne L147a4c
	{load} mov dh, ah
L147a4c:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147a58
	{load} mov dl, al
L147a58:
	test ah, 0x80
	jne L147a5f
	{load} mov dh, ah
L147a5f:
	rol edx, 0x10
L147a62:
	mov dword ptr [edi + 0x44], edx
	mov eax, dword ptr [esi + 0x48]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147a9e
	mov edx, dword ptr [edi + 0x48]
	cmp eax, 0x80808080
	je L147a9e
	test al, 0x80
	jne L147a81
	{load} mov dl, al
L147a81:
	test ah, 0x80
	jne L147a88
	{load} mov dh, ah
L147a88:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147a94
	{load} mov dl, al
L147a94:
	test ah, 0x80
	jne L147a9b
	{load} mov dh, ah
L147a9b:
	rol edx, 0x10
L147a9e:
	mov dword ptr [edi + 0x48], edx
	mov eax, dword ptr [esi + 0x4c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147ada
	mov edx, dword ptr [edi + 0x4c]
	cmp eax, 0x80808080
	je L147ada
	test al, 0x80
	jne L147abd
	{load} mov dl, al
L147abd:
	test ah, 0x80
	jne L147ac4
	{load} mov dh, ah
L147ac4:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147ad0
	{load} mov dl, al
L147ad0:
	test ah, 0x80
	jne L147ad7
	{load} mov dh, ah
L147ad7:
	rol edx, 0x10
L147ada:
	mov dword ptr [edi + 0x4c], edx
	mov eax, dword ptr [esi + 0x50]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147b16
	mov edx, dword ptr [edi + 0x50]
	cmp eax, 0x80808080
	je L147b16
	test al, 0x80
	jne L147af9
	{load} mov dl, al
L147af9:
	test ah, 0x80
	jne L147b00
	{load} mov dh, ah
L147b00:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147b0c
	{load} mov dl, al
L147b0c:
	test ah, 0x80
	jne L147b13
	{load} mov dh, ah
L147b13:
	rol edx, 0x10
L147b16:
	mov dword ptr [edi + 0x50], edx
	mov eax, dword ptr [esi + 0x54]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147b52
	mov edx, dword ptr [edi + 0x54]
	cmp eax, 0x80808080
	je L147b52
	test al, 0x80
	jne L147b35
	{load} mov dl, al
L147b35:
	test ah, 0x80
	jne L147b3c
	{load} mov dh, ah
L147b3c:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147b48
	{load} mov dl, al
L147b48:
	test ah, 0x80
	jne L147b4f
	{load} mov dh, ah
L147b4f:
	rol edx, 0x10
L147b52:
	mov dword ptr [edi + 0x54], edx
	mov eax, dword ptr [esi + 0x58]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147b8e
	mov edx, dword ptr [edi + 0x58]
	cmp eax, 0x80808080
	je L147b8e
	test al, 0x80
	jne L147b71
	{load} mov dl, al
L147b71:
	test ah, 0x80
	jne L147b78
	{load} mov dh, ah
L147b78:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147b84
	{load} mov dl, al
L147b84:
	test ah, 0x80
	jne L147b8b
	{load} mov dh, ah
L147b8b:
	rol edx, 0x10
L147b8e:
	mov dword ptr [edi + 0x58], edx
	mov eax, dword ptr [esi + 0x5c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147bca
	mov edx, dword ptr [edi + 0x5c]
	cmp eax, 0x80808080
	je L147bca
	test al, 0x80
	jne L147bad
	{load} mov dl, al
L147bad:
	test ah, 0x80
	jne L147bb4
	{load} mov dh, ah
L147bb4:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147bc0
	{load} mov dl, al
L147bc0:
	test ah, 0x80
	jne L147bc7
	{load} mov dh, ah
L147bc7:
	rol edx, 0x10
L147bca:
	mov dword ptr [edi + 0x5c], edx
	mov eax, dword ptr [esi + 0x60]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147c06
	mov edx, dword ptr [edi + 0x60]
	cmp eax, 0x80808080
	je L147c06
	test al, 0x80
	jne L147be9
	{load} mov dl, al
L147be9:
	test ah, 0x80
	jne L147bf0
	{load} mov dh, ah
L147bf0:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147bfc
	{load} mov dl, al
L147bfc:
	test ah, 0x80
	jne L147c03
	{load} mov dh, ah
L147c03:
	rol edx, 0x10
L147c06:
	mov dword ptr [edi + 0x60], edx
	mov eax, dword ptr [esi + 0x64]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147c42
	mov edx, dword ptr [edi + 0x64]
	cmp eax, 0x80808080
	je L147c42
	test al, 0x80
	jne L147c25
	{load} mov dl, al
L147c25:
	test ah, 0x80
	jne L147c2c
	{load} mov dh, ah
L147c2c:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147c38
	{load} mov dl, al
L147c38:
	test ah, 0x80
	jne L147c3f
	{load} mov dh, ah
L147c3f:
	rol edx, 0x10
L147c42:
	mov dword ptr [edi + 0x64], edx
	mov eax, dword ptr [esi + 0x68]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147c7e
	mov edx, dword ptr [edi + 0x68]
	cmp eax, 0x80808080
	je L147c7e
	test al, 0x80
	jne L147c61
	{load} mov dl, al
L147c61:
	test ah, 0x80
	jne L147c68
	{load} mov dh, ah
L147c68:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147c74
	{load} mov dl, al
L147c74:
	test ah, 0x80
	jne L147c7b
	{load} mov dh, ah
L147c7b:
	rol edx, 0x10
L147c7e:
	mov dword ptr [edi + 0x68], edx
	mov eax, dword ptr [esi + 0x6c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147cba
	mov edx, dword ptr [edi + 0x6c]
	cmp eax, 0x80808080
	je L147cba
	test al, 0x80
	jne L147c9d
	{load} mov dl, al
L147c9d:
	test ah, 0x80
	jne L147ca4
	{load} mov dh, ah
L147ca4:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147cb0
	{load} mov dl, al
L147cb0:
	test ah, 0x80
	jne L147cb7
	{load} mov dh, ah
L147cb7:
	rol edx, 0x10
L147cba:
	mov dword ptr [edi + 0x6c], edx
	mov eax, dword ptr [esi + 0x70]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147cf6
	mov edx, dword ptr [edi + 0x70]
	cmp eax, 0x80808080
	je L147cf6
	test al, 0x80
	jne L147cd9
	{load} mov dl, al
L147cd9:
	test ah, 0x80
	jne L147ce0
	{load} mov dh, ah
L147ce0:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147cec
	{load} mov dl, al
L147cec:
	test ah, 0x80
	jne L147cf3
	{load} mov dh, ah
L147cf3:
	rol edx, 0x10
L147cf6:
	mov dword ptr [edi + 0x70], edx
	mov eax, dword ptr [esi + 0x74]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147d32
	mov edx, dword ptr [edi + 0x74]
	cmp eax, 0x80808080
	je L147d32
	test al, 0x80
	jne L147d15
	{load} mov dl, al
L147d15:
	test ah, 0x80
	jne L147d1c
	{load} mov dh, ah
L147d1c:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147d28
	{load} mov dl, al
L147d28:
	test ah, 0x80
	jne L147d2f
	{load} mov dh, ah
L147d2f:
	rol edx, 0x10
L147d32:
	mov dword ptr [edi + 0x74], edx
	mov eax, dword ptr [esi + 0x78]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147d6e
	mov edx, dword ptr [edi + 0x78]
	cmp eax, 0x80808080
	je L147d6e
	test al, 0x80
	jne L147d51
	{load} mov dl, al
L147d51:
	test ah, 0x80
	jne L147d58
	{load} mov dh, ah
L147d58:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147d64
	{load} mov dl, al
L147d64:
	test ah, 0x80
	jne L147d6b
	{load} mov dh, ah
L147d6b:
	rol edx, 0x10
L147d6e:
	mov dword ptr [edi + 0x78], edx
	mov eax, dword ptr [esi + 0x7c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147daa
	mov edx, dword ptr [edi + 0x7c]
	cmp eax, 0x80808080
	je L147daa
	test al, 0x80
	jne L147d8d
	{load} mov dl, al
L147d8d:
	test ah, 0x80
	jne L147d94
	{load} mov dh, ah
L147d94:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147da0
	{load} mov dl, al
L147da0:
	test ah, 0x80
	jne L147da7
	{load} mov dh, ah
L147da7:
	rol edx, 0x10
L147daa:
	mov dword ptr [edi + 0x7c], edx
	mov eax, dword ptr [esi + 0x80]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147dec
	mov edx, dword ptr [edi + 0x80]
	cmp eax, 0x80808080
	je L147dec
	test al, 0x80
	jne L147dcf
	{load} mov dl, al
L147dcf:
	test ah, 0x80
	jne L147dd6
	{load} mov dh, ah
L147dd6:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147de2
	{load} mov dl, al
L147de2:
	test ah, 0x80
	jne L147de9
	{load} mov dh, ah
L147de9:
	rol edx, 0x10
L147dec:
	mov dword ptr [edi + 0x80], edx
	mov eax, dword ptr [esi + 0x84]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147e31
	mov edx, dword ptr [edi + 0x84]
	cmp eax, 0x80808080
	je L147e31
	test al, 0x80
	jne L147e14
	{load} mov dl, al
L147e14:
	test ah, 0x80
	jne L147e1b
	{load} mov dh, ah
L147e1b:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147e27
	{load} mov dl, al
L147e27:
	test ah, 0x80
	jne L147e2e
	{load} mov dh, ah
L147e2e:
	rol edx, 0x10
L147e31:
	mov dword ptr [edi + 0x84], edx
	mov eax, dword ptr [esi + 0x88]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147e76
	mov edx, dword ptr [edi + 0x88]
	cmp eax, 0x80808080
	je L147e76
	test al, 0x80
	jne L147e59
	{load} mov dl, al
L147e59:
	test ah, 0x80
	jne L147e60
	{load} mov dh, ah
L147e60:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147e6c
	{load} mov dl, al
L147e6c:
	test ah, 0x80
	jne L147e73
	{load} mov dh, ah
L147e73:
	rol edx, 0x10
L147e76:
	mov dword ptr [edi + 0x88], edx
	mov eax, dword ptr [esi + 0x8c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147ebb
	mov edx, dword ptr [edi + 0x8c]
	cmp eax, 0x80808080
	je L147ebb
	test al, 0x80
	jne L147e9e
	{load} mov dl, al
L147e9e:
	test ah, 0x80
	jne L147ea5
	{load} mov dh, ah
L147ea5:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147eb1
	{load} mov dl, al
L147eb1:
	test ah, 0x80
	jne L147eb8
	{load} mov dh, ah
L147eb8:
	rol edx, 0x10
L147ebb:
	mov dword ptr [edi + 0x8c], edx
	mov eax, dword ptr [esi + 0x90]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147f00
	mov edx, dword ptr [edi + 0x90]
	cmp eax, 0x80808080
	je L147f00
	test al, 0x80
	jne L147ee3
	{load} mov dl, al
L147ee3:
	test ah, 0x80
	jne L147eea
	{load} mov dh, ah
L147eea:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147ef6
	{load} mov dl, al
L147ef6:
	test ah, 0x80
	jne L147efd
	{load} mov dh, ah
L147efd:
	rol edx, 0x10
L147f00:
	mov dword ptr [edi + 0x90], edx
	mov eax, dword ptr [esi + 0x94]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147f45
	mov edx, dword ptr [edi + 0x94]
	cmp eax, 0x80808080
	je L147f45
	test al, 0x80
	jne L147f28
	{load} mov dl, al
L147f28:
	test ah, 0x80
	jne L147f2f
	{load} mov dh, ah
L147f2f:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147f3b
	{load} mov dl, al
L147f3b:
	test ah, 0x80
	jne L147f42
	{load} mov dh, ah
L147f42:
	rol edx, 0x10
L147f45:
	mov dword ptr [edi + 0x94], edx
	mov eax, dword ptr [esi + 0x98]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147f8a
	mov edx, dword ptr [edi + 0x98]
	cmp eax, 0x80808080
	je L147f8a
	test al, 0x80
	jne L147f6d
	{load} mov dl, al
L147f6d:
	test ah, 0x80
	jne L147f74
	{load} mov dh, ah
L147f74:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147f80
	{load} mov dl, al
L147f80:
	test ah, 0x80
	jne L147f87
	{load} mov dh, ah
L147f87:
	rol edx, 0x10
L147f8a:
	mov dword ptr [edi + 0x98], edx
	mov eax, dword ptr [esi + 0x9c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L147fcf
	mov edx, dword ptr [edi + 0x9c]
	cmp eax, 0x80808080
	je L147fcf
	test al, 0x80
	jne L147fb2
	{load} mov dl, al
L147fb2:
	test ah, 0x80
	jne L147fb9
	{load} mov dh, ah
L147fb9:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L147fc5
	{load} mov dl, al
L147fc5:
	test ah, 0x80
	jne L147fcc
	{load} mov dh, ah
L147fcc:
	rol edx, 0x10
L147fcf:
	mov dword ptr [edi + 0x9c], edx
	mov eax, dword ptr [esi + 0xa0]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148014
	mov edx, dword ptr [edi + 0xa0]
	cmp eax, 0x80808080
	je L148014
	test al, 0x80
	jne L147ff7
	{load} mov dl, al
L147ff7:
	test ah, 0x80
	jne L147ffe
	{load} mov dh, ah
L147ffe:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14800a
	{load} mov dl, al
L14800a:
	test ah, 0x80
	jne L148011
	{load} mov dh, ah
L148011:
	rol edx, 0x10
L148014:
	mov dword ptr [edi + 0xa0], edx
	mov eax, dword ptr [esi + 0xa4]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148059
	mov edx, dword ptr [edi + 0xa4]
	cmp eax, 0x80808080
	je L148059
	test al, 0x80
	jne L14803c
	{load} mov dl, al
L14803c:
	test ah, 0x80
	jne L148043
	{load} mov dh, ah
L148043:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14804f
	{load} mov dl, al
L14804f:
	test ah, 0x80
	jne L148056
	{load} mov dh, ah
L148056:
	rol edx, 0x10
L148059:
	mov dword ptr [edi + 0xa4], edx
	mov eax, dword ptr [esi + 0xa8]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14809e
	mov edx, dword ptr [edi + 0xa8]
	cmp eax, 0x80808080
	je L14809e
	test al, 0x80
	jne L148081
	{load} mov dl, al
L148081:
	test ah, 0x80
	jne L148088
	{load} mov dh, ah
L148088:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148094
	{load} mov dl, al
L148094:
	test ah, 0x80
	jne L14809b
	{load} mov dh, ah
L14809b:
	rol edx, 0x10
L14809e:
	mov dword ptr [edi + 0xa8], edx
	mov eax, dword ptr [esi + 0xac]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1480e3
	mov edx, dword ptr [edi + 0xac]
	cmp eax, 0x80808080
	je L1480e3
	test al, 0x80
	jne L1480c6
	{load} mov dl, al
L1480c6:
	test ah, 0x80
	jne L1480cd
	{load} mov dh, ah
L1480cd:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1480d9
	{load} mov dl, al
L1480d9:
	test ah, 0x80
	jne L1480e0
	{load} mov dh, ah
L1480e0:
	rol edx, 0x10
L1480e3:
	mov dword ptr [edi + 0xac], edx
	mov eax, dword ptr [esi + 0xb0]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148128
	mov edx, dword ptr [edi + 0xb0]
	cmp eax, 0x80808080
	je L148128
	test al, 0x80
	jne L14810b
	{load} mov dl, al
L14810b:
	test ah, 0x80
	jne L148112
	{load} mov dh, ah
L148112:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14811e
	{load} mov dl, al
L14811e:
	test ah, 0x80
	jne L148125
	{load} mov dh, ah
L148125:
	rol edx, 0x10
L148128:
	mov dword ptr [edi + 0xb0], edx
	mov eax, dword ptr [esi + 0xb4]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14816d
	mov edx, dword ptr [edi + 0xb4]
	cmp eax, 0x80808080
	je L14816d
	test al, 0x80
	jne L148150
	{load} mov dl, al
L148150:
	test ah, 0x80
	jne L148157
	{load} mov dh, ah
L148157:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148163
	{load} mov dl, al
L148163:
	test ah, 0x80
	jne L14816a
	{load} mov dh, ah
L14816a:
	rol edx, 0x10
L14816d:
	mov dword ptr [edi + 0xb4], edx
	mov eax, dword ptr [esi + 0xb8]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1481b2
	mov edx, dword ptr [edi + 0xb8]
	cmp eax, 0x80808080
	je L1481b2
	test al, 0x80
	jne L148195
	{load} mov dl, al
L148195:
	test ah, 0x80
	jne L14819c
	{load} mov dh, ah
L14819c:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1481a8
	{load} mov dl, al
L1481a8:
	test ah, 0x80
	jne L1481af
	{load} mov dh, ah
L1481af:
	rol edx, 0x10
L1481b2:
	mov dword ptr [edi + 0xb8], edx
	mov eax, dword ptr [esi + 0xbc]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1481f7
	mov edx, dword ptr [edi + 0xbc]
	cmp eax, 0x80808080
	je L1481f7
	test al, 0x80
	jne L1481da
	{load} mov dl, al
L1481da:
	test ah, 0x80
	jne L1481e1
	{load} mov dh, ah
L1481e1:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1481ed
	{load} mov dl, al
L1481ed:
	test ah, 0x80
	jne L1481f4
	{load} mov dh, ah
L1481f4:
	rol edx, 0x10
L1481f7:
	mov dword ptr [edi + 0xbc], edx
	mov eax, dword ptr [esi + 0xc0]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14823c
	mov edx, dword ptr [edi + 0xc0]
	cmp eax, 0x80808080
	je L14823c
	test al, 0x80
	jne L14821f
	{load} mov dl, al
L14821f:
	test ah, 0x80
	jne L148226
	{load} mov dh, ah
L148226:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148232
	{load} mov dl, al
L148232:
	test ah, 0x80
	jne L148239
	{load} mov dh, ah
L148239:
	rol edx, 0x10
L14823c:
	mov dword ptr [edi + 0xc0], edx
	mov eax, dword ptr [esi + 0xc4]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148281
	mov edx, dword ptr [edi + 0xc4]
	cmp eax, 0x80808080
	je L148281
	test al, 0x80
	jne L148264
	{load} mov dl, al
L148264:
	test ah, 0x80
	jne L14826b
	{load} mov dh, ah
L14826b:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148277
	{load} mov dl, al
L148277:
	test ah, 0x80
	jne L14827e
	{load} mov dh, ah
L14827e:
	rol edx, 0x10
L148281:
	mov dword ptr [edi + 0xc4], edx
	mov eax, dword ptr [esi + 0xc8]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1482c6
	mov edx, dword ptr [edi + 0xc8]
	cmp eax, 0x80808080
	je L1482c6
	test al, 0x80
	jne L1482a9
	{load} mov dl, al
L1482a9:
	test ah, 0x80
	jne L1482b0
	{load} mov dh, ah
L1482b0:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1482bc
	{load} mov dl, al
L1482bc:
	test ah, 0x80
	jne L1482c3
	{load} mov dh, ah
L1482c3:
	rol edx, 0x10
L1482c6:
	mov dword ptr [edi + 0xc8], edx
	mov eax, dword ptr [esi + 0xcc]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14830b
	mov edx, dword ptr [edi + 0xcc]
	cmp eax, 0x80808080
	je L14830b
	test al, 0x80
	jne L1482ee
	{load} mov dl, al
L1482ee:
	test ah, 0x80
	jne L1482f5
	{load} mov dh, ah
L1482f5:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148301
	{load} mov dl, al
L148301:
	test ah, 0x80
	jne L148308
	{load} mov dh, ah
L148308:
	rol edx, 0x10
L14830b:
	mov dword ptr [edi + 0xcc], edx
	mov eax, dword ptr [esi + 0xd0]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148350
	mov edx, dword ptr [edi + 0xd0]
	cmp eax, 0x80808080
	je L148350
	test al, 0x80
	jne L148333
	{load} mov dl, al
L148333:
	test ah, 0x80
	jne L14833a
	{load} mov dh, ah
L14833a:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148346
	{load} mov dl, al
L148346:
	test ah, 0x80
	jne L14834d
	{load} mov dh, ah
L14834d:
	rol edx, 0x10
L148350:
	mov dword ptr [edi + 0xd0], edx
	mov eax, dword ptr [esi + 0xd4]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148395
	mov edx, dword ptr [edi + 0xd4]
	cmp eax, 0x80808080
	je L148395
	test al, 0x80
	jne L148378
	{load} mov dl, al
L148378:
	test ah, 0x80
	jne L14837f
	{load} mov dh, ah
L14837f:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14838b
	{load} mov dl, al
L14838b:
	test ah, 0x80
	jne L148392
	{load} mov dh, ah
L148392:
	rol edx, 0x10
L148395:
	mov dword ptr [edi + 0xd4], edx
	mov eax, dword ptr [esi + 0xd8]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1483da
	mov edx, dword ptr [edi + 0xd8]
	cmp eax, 0x80808080
	je L1483da
	test al, 0x80
	jne L1483bd
	{load} mov dl, al
L1483bd:
	test ah, 0x80
	jne L1483c4
	{load} mov dh, ah
L1483c4:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1483d0
	{load} mov dl, al
L1483d0:
	test ah, 0x80
	jne L1483d7
	{load} mov dh, ah
L1483d7:
	rol edx, 0x10
L1483da:
	mov dword ptr [edi + 0xd8], edx
	mov eax, dword ptr [esi + 0xdc]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14841f
	mov edx, dword ptr [edi + 0xdc]
	cmp eax, 0x80808080
	je L14841f
	test al, 0x80
	jne L148402
	{load} mov dl, al
L148402:
	test ah, 0x80
	jne L148409
	{load} mov dh, ah
L148409:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148415
	{load} mov dl, al
L148415:
	test ah, 0x80
	jne L14841c
	{load} mov dh, ah
L14841c:
	rol edx, 0x10
L14841f:
	mov dword ptr [edi + 0xdc], edx
	mov eax, dword ptr [esi + 0xe0]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148464
	mov edx, dword ptr [edi + 0xe0]
	cmp eax, 0x80808080
	je L148464
	test al, 0x80
	jne L148447
	{load} mov dl, al
L148447:
	test ah, 0x80
	jne L14844e
	{load} mov dh, ah
L14844e:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14845a
	{load} mov dl, al
L14845a:
	test ah, 0x80
	jne L148461
	{load} mov dh, ah
L148461:
	rol edx, 0x10
L148464:
	mov dword ptr [edi + 0xe0], edx
	mov eax, dword ptr [esi + 0xe4]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1484a9
	mov edx, dword ptr [edi + 0xe4]
	cmp eax, 0x80808080
	je L1484a9
	test al, 0x80
	jne L14848c
	{load} mov dl, al
L14848c:
	test ah, 0x80
	jne L148493
	{load} mov dh, ah
L148493:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14849f
	{load} mov dl, al
L14849f:
	test ah, 0x80
	jne L1484a6
	{load} mov dh, ah
L1484a6:
	rol edx, 0x10
L1484a9:
	mov dword ptr [edi + 0xe4], edx
	mov eax, dword ptr [esi + 0xe8]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1484ee
	mov edx, dword ptr [edi + 0xe8]
	cmp eax, 0x80808080
	je L1484ee
	test al, 0x80
	jne L1484d1
	{load} mov dl, al
L1484d1:
	test ah, 0x80
	jne L1484d8
	{load} mov dh, ah
L1484d8:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1484e4
	{load} mov dl, al
L1484e4:
	test ah, 0x80
	jne L1484eb
	{load} mov dh, ah
L1484eb:
	rol edx, 0x10
L1484ee:
	mov dword ptr [edi + 0xe8], edx
	mov eax, dword ptr [esi + 0xec]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148533
	mov edx, dword ptr [edi + 0xec]
	cmp eax, 0x80808080
	je L148533
	test al, 0x80
	jne L148516
	{load} mov dl, al
L148516:
	test ah, 0x80
	jne L14851d
	{load} mov dh, ah
L14851d:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148529
	{load} mov dl, al
L148529:
	test ah, 0x80
	jne L148530
	{load} mov dh, ah
L148530:
	rol edx, 0x10
L148533:
	mov dword ptr [edi + 0xec], edx
	mov eax, dword ptr [esi + 0xf0]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148578
	mov edx, dword ptr [edi + 0xf0]
	cmp eax, 0x80808080
	je L148578
	test al, 0x80
	jne L14855b
	{load} mov dl, al
L14855b:
	test ah, 0x80
	jne L148562
	{load} mov dh, ah
L148562:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14856e
	{load} mov dl, al
L14856e:
	test ah, 0x80
	jne L148575
	{load} mov dh, ah
L148575:
	rol edx, 0x10
L148578:
	mov dword ptr [edi + 0xf0], edx
	mov eax, dword ptr [esi + 0xf4]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1485bd
	mov edx, dword ptr [edi + 0xf4]
	cmp eax, 0x80808080
	je L1485bd
	test al, 0x80
	jne L1485a0
	{load} mov dl, al
L1485a0:
	test ah, 0x80
	jne L1485a7
	{load} mov dh, ah
L1485a7:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1485b3
	{load} mov dl, al
L1485b3:
	test ah, 0x80
	jne L1485ba
	{load} mov dh, ah
L1485ba:
	rol edx, 0x10
L1485bd:
	mov dword ptr [edi + 0xf4], edx
	mov eax, dword ptr [esi + 0xf8]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148602
	mov edx, dword ptr [edi + 0xf8]
	cmp eax, 0x80808080
	je L148602
	test al, 0x80
	jne L1485e5
	{load} mov dl, al
L1485e5:
	test ah, 0x80
	jne L1485ec
	{load} mov dh, ah
L1485ec:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1485f8
	{load} mov dl, al
L1485f8:
	test ah, 0x80
	jne L1485ff
	{load} mov dh, ah
L1485ff:
	rol edx, 0x10
L148602:
	mov dword ptr [edi + 0xf8], edx
	mov eax, dword ptr [esi + 0xfc]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148647
	mov edx, dword ptr [edi + 0xfc]
	cmp eax, 0x80808080
	je L148647
	test al, 0x80
	jne L14862a
	{load} mov dl, al
L14862a:
	test ah, 0x80
	jne L148631
	{load} mov dh, ah
L148631:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14863d
	{load} mov dl, al
L14863d:
	test ah, 0x80
	jne L148644
	{load} mov dh, ah
L148644:
	rol edx, 0x10
L148647:
	mov dword ptr [edi + 0xfc], edx
	mov eax, dword ptr [esi + 0x100]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14868c
	mov edx, dword ptr [edi + 0x100]
	cmp eax, 0x80808080
	je L14868c
	test al, 0x80
	jne L14866f
	{load} mov dl, al
L14866f:
	test ah, 0x80
	jne L148676
	{load} mov dh, ah
L148676:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148682
	{load} mov dl, al
L148682:
	test ah, 0x80
	jne L148689
	{load} mov dh, ah
L148689:
	rol edx, 0x10
L14868c:
	mov dword ptr [edi + 0x100], edx
	mov eax, dword ptr [esi + 0x104]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1486d1
	mov edx, dword ptr [edi + 0x104]
	cmp eax, 0x80808080
	je L1486d1
	test al, 0x80
	jne L1486b4
	{load} mov dl, al
L1486b4:
	test ah, 0x80
	jne L1486bb
	{load} mov dh, ah
L1486bb:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1486c7
	{load} mov dl, al
L1486c7:
	test ah, 0x80
	jne L1486ce
	{load} mov dh, ah
L1486ce:
	rol edx, 0x10
L1486d1:
	mov dword ptr [edi + 0x104], edx
	mov eax, dword ptr [esi + 0x108]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148716
	mov edx, dword ptr [edi + 0x108]
	cmp eax, 0x80808080
	je L148716
	test al, 0x80
	jne L1486f9
	{load} mov dl, al
L1486f9:
	test ah, 0x80
	jne L148700
	{load} mov dh, ah
L148700:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L14870c
	{load} mov dl, al
L14870c:
	test ah, 0x80
	jne L148713
	{load} mov dh, ah
L148713:
	rol edx, 0x10
L148716:
	mov dword ptr [edi + 0x108], edx
	mov eax, dword ptr [esi + 0x10c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14875b
	mov edx, dword ptr [edi + 0x10c]
	cmp eax, 0x80808080
	je L14875b
	test al, 0x80
	jne L14873e
	{load} mov dl, al
L14873e:
	test ah, 0x80
	jne L148745
	{load} mov dh, ah
L148745:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148751
	{load} mov dl, al
L148751:
	test ah, 0x80
	jne L148758
	{load} mov dh, ah
L148758:
	rol edx, 0x10
L14875b:
	mov dword ptr [edi + 0x10c], edx
	mov eax, dword ptr [esi + 0x110]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1487a0
	mov edx, dword ptr [edi + 0x110]
	cmp eax, 0x80808080
	je L1487a0
	test al, 0x80
	jne L148783
	{load} mov dl, al
L148783:
	test ah, 0x80
	jne L14878a
	{load} mov dh, ah
L14878a:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148796
	{load} mov dl, al
L148796:
	test ah, 0x80
	jne L14879d
	{load} mov dh, ah
L14879d:
	rol edx, 0x10
L1487a0:
	mov dword ptr [edi + 0x110], edx
	mov eax, dword ptr [esi + 0x114]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1487e5
	mov edx, dword ptr [edi + 0x114]
	cmp eax, 0x80808080
	je L1487e5
	test al, 0x80
	jne L1487c8
	{load} mov dl, al
L1487c8:
	test ah, 0x80
	jne L1487cf
	{load} mov dh, ah
L1487cf:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1487db
	{load} mov dl, al
L1487db:
	test ah, 0x80
	jne L1487e2
	{load} mov dh, ah
L1487e2:
	rol edx, 0x10
L1487e5:
	mov dword ptr [edi + 0x114], edx
	mov eax, dword ptr [esi + 0x118]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14882a
	mov edx, dword ptr [edi + 0x118]
	cmp eax, 0x80808080
	je L14882a
	test al, 0x80
	jne L14880d
	{load} mov dl, al
L14880d:
	test ah, 0x80
	jne L148814
	{load} mov dh, ah
L148814:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148820
	{load} mov dl, al
L148820:
	test ah, 0x80
	jne L148827
	{load} mov dh, ah
L148827:
	rol edx, 0x10
L14882a:
	mov dword ptr [edi + 0x118], edx
	mov eax, dword ptr [esi + 0x11c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14886f
	mov edx, dword ptr [edi + 0x11c]
	cmp eax, 0x80808080
	je L14886f
	test al, 0x80
	jne L148852
	{load} mov dl, al
L148852:
	test ah, 0x80
	jne L148859
	{load} mov dh, ah
L148859:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148865
	{load} mov dl, al
L148865:
	test ah, 0x80
	jne L14886c
	{load} mov dh, ah
L14886c:
	rol edx, 0x10
L14886f:
	mov dword ptr [edi + 0x11c], edx
	mov eax, dword ptr [esi + 0x120]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1488b4
	mov edx, dword ptr [edi + 0x120]
	cmp eax, 0x80808080
	je L1488b4
	test al, 0x80
	jne L148897
	{load} mov dl, al
L148897:
	test ah, 0x80
	jne L14889e
	{load} mov dh, ah
L14889e:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1488aa
	{load} mov dl, al
L1488aa:
	test ah, 0x80
	jne L1488b1
	{load} mov dh, ah
L1488b1:
	rol edx, 0x10
L1488b4:
	mov dword ptr [edi + 0x120], edx
	mov eax, dword ptr [esi + 0x124]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1488f9
	mov edx, dword ptr [edi + 0x124]
	cmp eax, 0x80808080
	je L1488f9
	test al, 0x80
	jne L1488dc
	{load} mov dl, al
L1488dc:
	test ah, 0x80
	jne L1488e3
	{load} mov dh, ah
L1488e3:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1488ef
	{load} mov dl, al
L1488ef:
	test ah, 0x80
	jne L1488f6
	{load} mov dh, ah
L1488f6:
	rol edx, 0x10
L1488f9:
	mov dword ptr [edi + 0x124], edx
	mov eax, dword ptr [esi + 0x128]
	{load} mov edx, eax
	test eax, 0x80808080
	je L14893e
	mov edx, dword ptr [edi + 0x128]
	cmp eax, 0x80808080
	je L14893e
	test al, 0x80
	jne L148921
	{load} mov dl, al
L148921:
	test ah, 0x80
	jne L148928
	{load} mov dh, ah
L148928:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148934
	{load} mov dl, al
L148934:
	test ah, 0x80
	jne L14893b
	{load} mov dh, ah
L14893b:
	rol edx, 0x10
L14893e:
	mov dword ptr [edi + 0x128], edx
	mov eax, dword ptr [esi + 0x12c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148983
	mov edx, dword ptr [edi + 0x12c]
	cmp eax, 0x80808080
	je L148983
	test al, 0x80
	jne L148966
	{load} mov dl, al
L148966:
	test ah, 0x80
	jne L14896d
	{load} mov dh, ah
L14896d:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148979
	{load} mov dl, al
L148979:
	test ah, 0x80
	jne L148980
	{load} mov dh, ah
L148980:
	rol edx, 0x10
L148983:
	mov dword ptr [edi + 0x12c], edx
	mov eax, dword ptr [esi + 0x130]
	{load} mov edx, eax
	test eax, 0x80808080
	je L1489c8
	mov edx, dword ptr [edi + 0x130]
	cmp eax, 0x80808080
	je L1489c8
	test al, 0x80
	jne L1489ab
	{load} mov dl, al
L1489ab:
	test ah, 0x80
	jne L1489b2
	{load} mov dh, ah
L1489b2:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L1489be
	{load} mov dl, al
L1489be:
	test ah, 0x80
	jne L1489c5
	{load} mov dh, ah
L1489c5:
	rol edx, 0x10
L1489c8:
	mov dword ptr [edi + 0x130], edx
	mov eax, dword ptr [esi + 0x134]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148a0d
	mov edx, dword ptr [edi + 0x134]
	cmp eax, 0x80808080
	je L148a0d
	test al, 0x80
	jne L1489f0
	{load} mov dl, al
L1489f0:
	test ah, 0x80
	jne L1489f7
	{load} mov dh, ah
L1489f7:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148a03
	{load} mov dl, al
L148a03:
	test ah, 0x80
	jne L148a0a
	{load} mov dh, ah
L148a0a:
	rol edx, 0x10
L148a0d:
	mov dword ptr [edi + 0x134], edx
	mov eax, dword ptr [esi + 0x138]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148a52
	mov edx, dword ptr [edi + 0x138]
	cmp eax, 0x80808080
	je L148a52
	test al, 0x80
	jne L148a35
	{load} mov dl, al
L148a35:
	test ah, 0x80
	jne L148a3c
	{load} mov dh, ah
L148a3c:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148a48
	{load} mov dl, al
L148a48:
	test ah, 0x80
	jne L148a4f
	{load} mov dh, ah
L148a4f:
	rol edx, 0x10
L148a52:
	mov dword ptr [edi + 0x138], edx
	mov eax, dword ptr [esi + 0x13c]
	{load} mov edx, eax
	test eax, 0x80808080
	je L148a97
	mov edx, dword ptr [edi + 0x13c]
	cmp eax, 0x80808080
	je L148a97
	test al, 0x80
	jne L148a7a
	{load} mov dl, al
L148a7a:
	test ah, 0x80
	jne L148a81
	{load} mov dh, ah
L148a81:
	ror eax, 0x10
	ror edx, 0x10
	test al, 0x80
	jne L148a8d
	{load} mov dl, al
L148a8d:
	test ah, 0x80
	jne L148a94
	{load} mov dh, ah
L148a94:
	rol edx, 0x10
L148a97:
	mov dword ptr [edi + 0x13c], edx
	add esi, 0x280
	add edi, 0x140
	dec ecx
	jne L147630
	popad
	ret

/* 0x148ab2 */
.globl gfx_overlay_rows
gfx_overlay_rows:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	{load} mov ecx, ebx
	jmp L148abb
L148abb:
	jmp L148abd
L148abd:
	jmp L148ac0
	nop
L148ac0:
	mov eax, dword ptr [esi]
	{load} or eax, eax
	je L148af6
	{load} or ax, ax
	je L148adb
	{load} or al, al
	jne L148ad1
	mov al, byte ptr [edi]
L148ad1:
	{load} or ah, ah
	jne L148ad8
	mov ah, byte ptr [edi + 1]
L148ad8:
	mov word ptr [edi], ax
L148adb:
	mov ax, word ptr [esi + 2]
	{load} or ax, ax
	je L148af6
	{load} or al, al
	jne L148aeb
	mov al, byte ptr [edi + 2]
L148aeb:
	{load} or ah, ah
	jne L148af2
	mov ah, byte ptr [edi + 3]
L148af2:
	mov word ptr [edi + 2], ax
L148af6:
	mov eax, dword ptr [esi + 4]
	{load} or eax, eax
	je L148b2f
	{load} or ax, ax
	je L148b14
	{load} or al, al
	jne L148b09
	mov al, byte ptr [edi + 4]
L148b09:
	{load} or ah, ah
	jne L148b10
	mov ah, byte ptr [edi + 5]
L148b10:
	mov word ptr [edi + 4], ax
L148b14:
	mov ax, word ptr [esi + 6]
	{load} or ax, ax
	je L148b2f
	{load} or al, al
	jne L148b24
	mov al, byte ptr [edi + 6]
L148b24:
	{load} or ah, ah
	jne L148b2b
	mov ah, byte ptr [edi + 7]
L148b2b:
	mov word ptr [edi + 6], ax
L148b2f:
	mov eax, dword ptr [esi + 8]
	{load} or eax, eax
	je L148b68
	{load} or ax, ax
	je L148b4d
	{load} or al, al
	jne L148b42
	mov al, byte ptr [edi + 8]
L148b42:
	{load} or ah, ah
	jne L148b49
	mov ah, byte ptr [edi + 9]
L148b49:
	mov word ptr [edi + 8], ax
L148b4d:
	mov ax, word ptr [esi + 0xa]
	{load} or ax, ax
	je L148b68
	{load} or al, al
	jne L148b5d
	mov al, byte ptr [edi + 0xa]
L148b5d:
	{load} or ah, ah
	jne L148b64
	mov ah, byte ptr [edi + 0xb]
L148b64:
	mov word ptr [edi + 0xa], ax
L148b68:
	mov eax, dword ptr [esi + 0xc]
	{load} or eax, eax
	je L148ba1
	{load} or ax, ax
	je L148b86
	{load} or al, al
	jne L148b7b
	mov al, byte ptr [edi + 0xc]
L148b7b:
	{load} or ah, ah
	jne L148b82
	mov ah, byte ptr [edi + 0xd]
L148b82:
	mov word ptr [edi + 0xc], ax
L148b86:
	mov ax, word ptr [esi + 0xe]
	{load} or ax, ax
	je L148ba1
	{load} or al, al
	jne L148b96
	mov al, byte ptr [edi + 0xe]
L148b96:
	{load} or ah, ah
	jne L148b9d
	mov ah, byte ptr [edi + 0xf]
L148b9d:
	mov word ptr [edi + 0xe], ax
L148ba1:
	mov eax, dword ptr [esi + 0x10]
	{load} or eax, eax
	je L148bda
	{load} or ax, ax
	je L148bbf
	{load} or al, al
	jne L148bb4
	mov al, byte ptr [edi + 0x10]
L148bb4:
	{load} or ah, ah
	jne L148bbb
	mov ah, byte ptr [edi + 0x11]
L148bbb:
	mov word ptr [edi + 0x10], ax
L148bbf:
	mov ax, word ptr [esi + 0x12]
	{load} or ax, ax
	je L148bda
	{load} or al, al
	jne L148bcf
	mov al, byte ptr [edi + 0x12]
L148bcf:
	{load} or ah, ah
	jne L148bd6
	mov ah, byte ptr [edi + 0x13]
L148bd6:
	mov word ptr [edi + 0x12], ax
L148bda:
	mov eax, dword ptr [esi + 0x14]
	{load} or eax, eax
	je L148c13
	{load} or ax, ax
	je L148bf8
	{load} or al, al
	jne L148bed
	mov al, byte ptr [edi + 0x14]
L148bed:
	{load} or ah, ah
	jne L148bf4
	mov ah, byte ptr [edi + 0x15]
L148bf4:
	mov word ptr [edi + 0x14], ax
L148bf8:
	mov ax, word ptr [esi + 0x16]
	{load} or ax, ax
	je L148c13
	{load} or al, al
	jne L148c08
	mov al, byte ptr [edi + 0x16]
L148c08:
	{load} or ah, ah
	jne L148c0f
	mov ah, byte ptr [edi + 0x17]
L148c0f:
	mov word ptr [edi + 0x16], ax
L148c13:
	mov eax, dword ptr [esi + 0x18]
	{load} or eax, eax
	je L148c4c
	{load} or ax, ax
	je L148c31
	{load} or al, al
	jne L148c26
	mov al, byte ptr [edi + 0x18]
L148c26:
	{load} or ah, ah
	jne L148c2d
	mov ah, byte ptr [edi + 0x19]
L148c2d:
	mov word ptr [edi + 0x18], ax
L148c31:
	mov ax, word ptr [esi + 0x1a]
	{load} or ax, ax
	je L148c4c
	{load} or al, al
	jne L148c41
	mov al, byte ptr [edi + 0x1a]
L148c41:
	{load} or ah, ah
	jne L148c48
	mov ah, byte ptr [edi + 0x1b]
L148c48:
	mov word ptr [edi + 0x1a], ax
L148c4c:
	mov eax, dword ptr [esi + 0x1c]
	{load} or eax, eax
	je L148c85
	{load} or ax, ax
	je L148c6a
	{load} or al, al
	jne L148c5f
	mov al, byte ptr [edi + 0x1c]
L148c5f:
	{load} or ah, ah
	jne L148c66
	mov ah, byte ptr [edi + 0x1d]
L148c66:
	mov word ptr [edi + 0x1c], ax
L148c6a:
	mov ax, word ptr [esi + 0x1e]
	{load} or ax, ax
	je L148c85
	{load} or al, al
	jne L148c7a
	mov al, byte ptr [edi + 0x1e]
L148c7a:
	{load} or ah, ah
	jne L148c81
	mov ah, byte ptr [edi + 0x1f]
L148c81:
	mov word ptr [edi + 0x1e], ax
L148c85:
	mov eax, dword ptr [esi + 0x20]
	{load} or eax, eax
	je L148cbe
	{load} or ax, ax
	je L148ca3
	{load} or al, al
	jne L148c98
	mov al, byte ptr [edi + 0x20]
L148c98:
	{load} or ah, ah
	jne L148c9f
	mov ah, byte ptr [edi + 0x21]
L148c9f:
	mov word ptr [edi + 0x20], ax
L148ca3:
	mov ax, word ptr [esi + 0x22]
	{load} or ax, ax
	je L148cbe
	{load} or al, al
	jne L148cb3
	mov al, byte ptr [edi + 0x22]
L148cb3:
	{load} or ah, ah
	jne L148cba
	mov ah, byte ptr [edi + 0x23]
L148cba:
	mov word ptr [edi + 0x22], ax
L148cbe:
	mov eax, dword ptr [esi + 0x24]
	{load} or eax, eax
	je L148cf7
	{load} or ax, ax
	je L148cdc
	{load} or al, al
	jne L148cd1
	mov al, byte ptr [edi + 0x24]
L148cd1:
	{load} or ah, ah
	jne L148cd8
	mov ah, byte ptr [edi + 0x25]
L148cd8:
	mov word ptr [edi + 0x24], ax
L148cdc:
	mov ax, word ptr [esi + 0x26]
	{load} or ax, ax
	je L148cf7
	{load} or al, al
	jne L148cec
	mov al, byte ptr [edi + 0x26]
L148cec:
	{load} or ah, ah
	jne L148cf3
	mov ah, byte ptr [edi + 0x27]
L148cf3:
	mov word ptr [edi + 0x26], ax
L148cf7:
	mov eax, dword ptr [esi + 0x28]
	{load} or eax, eax
	je L148d30
	{load} or ax, ax
	je L148d15
	{load} or al, al
	jne L148d0a
	mov al, byte ptr [edi + 0x28]
L148d0a:
	{load} or ah, ah
	jne L148d11
	mov ah, byte ptr [edi + 0x29]
L148d11:
	mov word ptr [edi + 0x28], ax
L148d15:
	mov ax, word ptr [esi + 0x2a]
	{load} or ax, ax
	je L148d30
	{load} or al, al
	jne L148d25
	mov al, byte ptr [edi + 0x2a]
L148d25:
	{load} or ah, ah
	jne L148d2c
	mov ah, byte ptr [edi + 0x2b]
L148d2c:
	mov word ptr [edi + 0x2a], ax
L148d30:
	mov eax, dword ptr [esi + 0x2c]
	{load} or eax, eax
	je L148d69
	{load} or ax, ax
	je L148d4e
	{load} or al, al
	jne L148d43
	mov al, byte ptr [edi + 0x2c]
L148d43:
	{load} or ah, ah
	jne L148d4a
	mov ah, byte ptr [edi + 0x2d]
L148d4a:
	mov word ptr [edi + 0x2c], ax
L148d4e:
	mov ax, word ptr [esi + 0x2e]
	{load} or ax, ax
	je L148d69
	{load} or al, al
	jne L148d5e
	mov al, byte ptr [edi + 0x2e]
L148d5e:
	{load} or ah, ah
	jne L148d65
	mov ah, byte ptr [edi + 0x2f]
L148d65:
	mov word ptr [edi + 0x2e], ax
L148d69:
	mov eax, dword ptr [esi + 0x30]
	{load} or eax, eax
	je L148da2
	{load} or ax, ax
	je L148d87
	{load} or al, al
	jne L148d7c
	mov al, byte ptr [edi + 0x30]
L148d7c:
	{load} or ah, ah
	jne L148d83
	mov ah, byte ptr [edi + 0x31]
L148d83:
	mov word ptr [edi + 0x30], ax
L148d87:
	mov ax, word ptr [esi + 0x32]
	{load} or ax, ax
	je L148da2
	{load} or al, al
	jne L148d97
	mov al, byte ptr [edi + 0x32]
L148d97:
	{load} or ah, ah
	jne L148d9e
	mov ah, byte ptr [edi + 0x33]
L148d9e:
	mov word ptr [edi + 0x32], ax
L148da2:
	mov eax, dword ptr [esi + 0x34]
	{load} or eax, eax
	je L148ddb
	{load} or ax, ax
	je L148dc0
	{load} or al, al
	jne L148db5
	mov al, byte ptr [edi + 0x34]
L148db5:
	{load} or ah, ah
	jne L148dbc
	mov ah, byte ptr [edi + 0x35]
L148dbc:
	mov word ptr [edi + 0x34], ax
L148dc0:
	mov ax, word ptr [esi + 0x36]
	{load} or ax, ax
	je L148ddb
	{load} or al, al
	jne L148dd0
	mov al, byte ptr [edi + 0x36]
L148dd0:
	{load} or ah, ah
	jne L148dd7
	mov ah, byte ptr [edi + 0x37]
L148dd7:
	mov word ptr [edi + 0x36], ax
L148ddb:
	mov eax, dword ptr [esi + 0x38]
	{load} or eax, eax
	je L148e14
	{load} or ax, ax
	je L148df9
	{load} or al, al
	jne L148dee
	mov al, byte ptr [edi + 0x38]
L148dee:
	{load} or ah, ah
	jne L148df5
	mov ah, byte ptr [edi + 0x39]
L148df5:
	mov word ptr [edi + 0x38], ax
L148df9:
	mov ax, word ptr [esi + 0x3a]
	{load} or ax, ax
	je L148e14
	{load} or al, al
	jne L148e09
	mov al, byte ptr [edi + 0x3a]
L148e09:
	{load} or ah, ah
	jne L148e10
	mov ah, byte ptr [edi + 0x3b]
L148e10:
	mov word ptr [edi + 0x3a], ax
L148e14:
	mov eax, dword ptr [esi + 0x3c]
	{load} or eax, eax
	je L148e4d
	{load} or ax, ax
	je L148e32
	{load} or al, al
	jne L148e27
	mov al, byte ptr [edi + 0x3c]
L148e27:
	{load} or ah, ah
	jne L148e2e
	mov ah, byte ptr [edi + 0x3d]
L148e2e:
	mov word ptr [edi + 0x3c], ax
L148e32:
	mov ax, word ptr [esi + 0x3e]
	{load} or ax, ax
	je L148e4d
	{load} or al, al
	jne L148e42
	mov al, byte ptr [edi + 0x3e]
L148e42:
	{load} or ah, ah
	jne L148e49
	mov ah, byte ptr [edi + 0x3f]
L148e49:
	mov word ptr [edi + 0x3e], ax
L148e4d:
	mov eax, dword ptr [esi + 0x40]
	{load} or eax, eax
	je L148e86
	{load} or ax, ax
	je L148e6b
	{load} or al, al
	jne L148e60
	mov al, byte ptr [edi + 0x40]
L148e60:
	{load} or ah, ah
	jne L148e67
	mov ah, byte ptr [edi + 0x41]
L148e67:
	mov word ptr [edi + 0x40], ax
L148e6b:
	mov ax, word ptr [esi + 0x42]
	{load} or ax, ax
	je L148e86
	{load} or al, al
	jne L148e7b
	mov al, byte ptr [edi + 0x42]
L148e7b:
	{load} or ah, ah
	jne L148e82
	mov ah, byte ptr [edi + 0x43]
L148e82:
	mov word ptr [edi + 0x42], ax
L148e86:
	mov eax, dword ptr [esi + 0x44]
	{load} or eax, eax
	je L148ebf
	{load} or ax, ax
	je L148ea4
	{load} or al, al
	jne L148e99
	mov al, byte ptr [edi + 0x44]
L148e99:
	{load} or ah, ah
	jne L148ea0
	mov ah, byte ptr [edi + 0x45]
L148ea0:
	mov word ptr [edi + 0x44], ax
L148ea4:
	mov ax, word ptr [esi + 0x46]
	{load} or ax, ax
	je L148ebf
	{load} or al, al
	jne L148eb4
	mov al, byte ptr [edi + 0x46]
L148eb4:
	{load} or ah, ah
	jne L148ebb
	mov ah, byte ptr [edi + 0x47]
L148ebb:
	mov word ptr [edi + 0x46], ax
L148ebf:
	mov eax, dword ptr [esi + 0x48]
	{load} or eax, eax
	je L148ef8
	{load} or ax, ax
	je L148edd
	{load} or al, al
	jne L148ed2
	mov al, byte ptr [edi + 0x48]
L148ed2:
	{load} or ah, ah
	jne L148ed9
	mov ah, byte ptr [edi + 0x49]
L148ed9:
	mov word ptr [edi + 0x48], ax
L148edd:
	mov ax, word ptr [esi + 0x4a]
	{load} or ax, ax
	je L148ef8
	{load} or al, al
	jne L148eed
	mov al, byte ptr [edi + 0x4a]
L148eed:
	{load} or ah, ah
	jne L148ef4
	mov ah, byte ptr [edi + 0x4b]
L148ef4:
	mov word ptr [edi + 0x4a], ax
L148ef8:
	mov eax, dword ptr [esi + 0x4c]
	{load} or eax, eax
	je L148f31
	{load} or ax, ax
	je L148f16
	{load} or al, al
	jne L148f0b
	mov al, byte ptr [edi + 0x4c]
L148f0b:
	{load} or ah, ah
	jne L148f12
	mov ah, byte ptr [edi + 0x4d]
L148f12:
	mov word ptr [edi + 0x4c], ax
L148f16:
	mov ax, word ptr [esi + 0x4e]
	{load} or ax, ax
	je L148f31
	{load} or al, al
	jne L148f26
	mov al, byte ptr [edi + 0x4e]
L148f26:
	{load} or ah, ah
	jne L148f2d
	mov ah, byte ptr [edi + 0x4f]
L148f2d:
	mov word ptr [edi + 0x4e], ax
L148f31:
	mov eax, dword ptr [esi + 0x50]
	{load} or eax, eax
	je L148f6a
	{load} or ax, ax
	je L148f4f
	{load} or al, al
	jne L148f44
	mov al, byte ptr [edi + 0x50]
L148f44:
	{load} or ah, ah
	jne L148f4b
	mov ah, byte ptr [edi + 0x51]
L148f4b:
	mov word ptr [edi + 0x50], ax
L148f4f:
	mov ax, word ptr [esi + 0x52]
	{load} or ax, ax
	je L148f6a
	{load} or al, al
	jne L148f5f
	mov al, byte ptr [edi + 0x52]
L148f5f:
	{load} or ah, ah
	jne L148f66
	mov ah, byte ptr [edi + 0x53]
L148f66:
	mov word ptr [edi + 0x52], ax
L148f6a:
	mov eax, dword ptr [esi + 0x54]
	{load} or eax, eax
	je L148fa3
	{load} or ax, ax
	je L148f88
	{load} or al, al
	jne L148f7d
	mov al, byte ptr [edi + 0x54]
L148f7d:
	{load} or ah, ah
	jne L148f84
	mov ah, byte ptr [edi + 0x55]
L148f84:
	mov word ptr [edi + 0x54], ax
L148f88:
	mov ax, word ptr [esi + 0x56]
	{load} or ax, ax
	je L148fa3
	{load} or al, al
	jne L148f98
	mov al, byte ptr [edi + 0x56]
L148f98:
	{load} or ah, ah
	jne L148f9f
	mov ah, byte ptr [edi + 0x57]
L148f9f:
	mov word ptr [edi + 0x56], ax
L148fa3:
	mov eax, dword ptr [esi + 0x58]
	{load} or eax, eax
	je L148fdc
	{load} or ax, ax
	je L148fc1
	{load} or al, al
	jne L148fb6
	mov al, byte ptr [edi + 0x58]
L148fb6:
	{load} or ah, ah
	jne L148fbd
	mov ah, byte ptr [edi + 0x59]
L148fbd:
	mov word ptr [edi + 0x58], ax
L148fc1:
	mov ax, word ptr [esi + 0x5a]
	{load} or ax, ax
	je L148fdc
	{load} or al, al
	jne L148fd1
	mov al, byte ptr [edi + 0x5a]
L148fd1:
	{load} or ah, ah
	jne L148fd8
	mov ah, byte ptr [edi + 0x5b]
L148fd8:
	mov word ptr [edi + 0x5a], ax
L148fdc:
	mov eax, dword ptr [esi + 0x5c]
	{load} or eax, eax
	je L149015
	{load} or ax, ax
	je L148ffa
	{load} or al, al
	jne L148fef
	mov al, byte ptr [edi + 0x5c]
L148fef:
	{load} or ah, ah
	jne L148ff6
	mov ah, byte ptr [edi + 0x5d]
L148ff6:
	mov word ptr [edi + 0x5c], ax
L148ffa:
	mov ax, word ptr [esi + 0x5e]
	{load} or ax, ax
	je L149015
	{load} or al, al
	jne L14900a
	mov al, byte ptr [edi + 0x5e]
L14900a:
	{load} or ah, ah
	jne L149011
	mov ah, byte ptr [edi + 0x5f]
L149011:
	mov word ptr [edi + 0x5e], ax
L149015:
	mov eax, dword ptr [esi + 0x60]
	{load} or eax, eax
	je L14904e
	{load} or ax, ax
	je L149033
	{load} or al, al
	jne L149028
	mov al, byte ptr [edi + 0x60]
L149028:
	{load} or ah, ah
	jne L14902f
	mov ah, byte ptr [edi + 0x61]
L14902f:
	mov word ptr [edi + 0x60], ax
L149033:
	mov ax, word ptr [esi + 0x62]
	{load} or ax, ax
	je L14904e
	{load} or al, al
	jne L149043
	mov al, byte ptr [edi + 0x62]
L149043:
	{load} or ah, ah
	jne L14904a
	mov ah, byte ptr [edi + 0x63]
L14904a:
	mov word ptr [edi + 0x62], ax
L14904e:
	mov eax, dword ptr [esi + 0x64]
	{load} or eax, eax
	je L149087
	{load} or ax, ax
	je L14906c
	{load} or al, al
	jne L149061
	mov al, byte ptr [edi + 0x64]
L149061:
	{load} or ah, ah
	jne L149068
	mov ah, byte ptr [edi + 0x65]
L149068:
	mov word ptr [edi + 0x64], ax
L14906c:
	mov ax, word ptr [esi + 0x66]
	{load} or ax, ax
	je L149087
	{load} or al, al
	jne L14907c
	mov al, byte ptr [edi + 0x66]
L14907c:
	{load} or ah, ah
	jne L149083
	mov ah, byte ptr [edi + 0x67]
L149083:
	mov word ptr [edi + 0x66], ax
L149087:
	mov eax, dword ptr [esi + 0x68]
	{load} or eax, eax
	je L1490c0
	{load} or ax, ax
	je L1490a5
	{load} or al, al
	jne L14909a
	mov al, byte ptr [edi + 0x68]
L14909a:
	{load} or ah, ah
	jne L1490a1
	mov ah, byte ptr [edi + 0x69]
L1490a1:
	mov word ptr [edi + 0x68], ax
L1490a5:
	mov ax, word ptr [esi + 0x6a]
	{load} or ax, ax
	je L1490c0
	{load} or al, al
	jne L1490b5
	mov al, byte ptr [edi + 0x6a]
L1490b5:
	{load} or ah, ah
	jne L1490bc
	mov ah, byte ptr [edi + 0x6b]
L1490bc:
	mov word ptr [edi + 0x6a], ax
L1490c0:
	mov eax, dword ptr [esi + 0x6c]
	{load} or eax, eax
	je L1490f9
	{load} or ax, ax
	je L1490de
	{load} or al, al
	jne L1490d3
	mov al, byte ptr [edi + 0x6c]
L1490d3:
	{load} or ah, ah
	jne L1490da
	mov ah, byte ptr [edi + 0x6d]
L1490da:
	mov word ptr [edi + 0x6c], ax
L1490de:
	mov ax, word ptr [esi + 0x6e]
	{load} or ax, ax
	je L1490f9
	{load} or al, al
	jne L1490ee
	mov al, byte ptr [edi + 0x6e]
L1490ee:
	{load} or ah, ah
	jne L1490f5
	mov ah, byte ptr [edi + 0x6f]
L1490f5:
	mov word ptr [edi + 0x6e], ax
L1490f9:
	mov eax, dword ptr [esi + 0x70]
	{load} or eax, eax
	je L149132
	{load} or ax, ax
	je L149117
	{load} or al, al
	jne L14910c
	mov al, byte ptr [edi + 0x70]
L14910c:
	{load} or ah, ah
	jne L149113
	mov ah, byte ptr [edi + 0x71]
L149113:
	mov word ptr [edi + 0x70], ax
L149117:
	mov ax, word ptr [esi + 0x72]
	{load} or ax, ax
	je L149132
	{load} or al, al
	jne L149127
	mov al, byte ptr [edi + 0x72]
L149127:
	{load} or ah, ah
	jne L14912e
	mov ah, byte ptr [edi + 0x73]
L14912e:
	mov word ptr [edi + 0x72], ax
L149132:
	mov eax, dword ptr [esi + 0x74]
	{load} or eax, eax
	je L14916b
	{load} or ax, ax
	je L149150
	{load} or al, al
	jne L149145
	mov al, byte ptr [edi + 0x74]
L149145:
	{load} or ah, ah
	jne L14914c
	mov ah, byte ptr [edi + 0x75]
L14914c:
	mov word ptr [edi + 0x74], ax
L149150:
	mov ax, word ptr [esi + 0x76]
	{load} or ax, ax
	je L14916b
	{load} or al, al
	jne L149160
	mov al, byte ptr [edi + 0x76]
L149160:
	{load} or ah, ah
	jne L149167
	mov ah, byte ptr [edi + 0x77]
L149167:
	mov word ptr [edi + 0x76], ax
L14916b:
	mov eax, dword ptr [esi + 0x78]
	{load} or eax, eax
	je L1491a4
	{load} or ax, ax
	je L149189
	{load} or al, al
	jne L14917e
	mov al, byte ptr [edi + 0x78]
L14917e:
	{load} or ah, ah
	jne L149185
	mov ah, byte ptr [edi + 0x79]
L149185:
	mov word ptr [edi + 0x78], ax
L149189:
	mov ax, word ptr [esi + 0x7a]
	{load} or ax, ax
	je L1491a4
	{load} or al, al
	jne L149199
	mov al, byte ptr [edi + 0x7a]
L149199:
	{load} or ah, ah
	jne L1491a0
	mov ah, byte ptr [edi + 0x7b]
L1491a0:
	mov word ptr [edi + 0x7a], ax
L1491a4:
	mov eax, dword ptr [esi + 0x7c]
	{load} or eax, eax
	je L1491dd
	{load} or ax, ax
	je L1491c2
	{load} or al, al
	jne L1491b7
	mov al, byte ptr [edi + 0x7c]
L1491b7:
	{load} or ah, ah
	jne L1491be
	mov ah, byte ptr [edi + 0x7d]
L1491be:
	mov word ptr [edi + 0x7c], ax
L1491c2:
	mov ax, word ptr [esi + 0x7e]
	{load} or ax, ax
	je L1491dd
	{load} or al, al
	jne L1491d2
	mov al, byte ptr [edi + 0x7e]
L1491d2:
	{load} or ah, ah
	jne L1491d9
	mov ah, byte ptr [edi + 0x7f]
L1491d9:
	mov word ptr [edi + 0x7e], ax
L1491dd:
	mov eax, dword ptr [esi + 0x80]
	{load} or eax, eax
	je L14922e
	{load} or ax, ax
	je L149207
	{load} or al, al
	jne L1491f6
	mov al, byte ptr [edi + 0x80]
L1491f6:
	{load} or ah, ah
	jne L149200
	mov ah, byte ptr [edi + 0x81]
L149200:
	mov word ptr [edi + 0x80], ax
L149207:
	mov ax, word ptr [esi + 0x82]
	{load} or ax, ax
	je L14922e
	{load} or al, al
	jne L14921d
	mov al, byte ptr [edi + 0x82]
L14921d:
	{load} or ah, ah
	jne L149227
	mov ah, byte ptr [edi + 0x83]
L149227:
	mov word ptr [edi + 0x82], ax
L14922e:
	mov eax, dword ptr [esi + 0x84]
	{load} or eax, eax
	je L14927f
	{load} or ax, ax
	je L149258
	{load} or al, al
	jne L149247
	mov al, byte ptr [edi + 0x84]
L149247:
	{load} or ah, ah
	jne L149251
	mov ah, byte ptr [edi + 0x85]
L149251:
	mov word ptr [edi + 0x84], ax
L149258:
	mov ax, word ptr [esi + 0x86]
	{load} or ax, ax
	je L14927f
	{load} or al, al
	jne L14926e
	mov al, byte ptr [edi + 0x86]
L14926e:
	{load} or ah, ah
	jne L149278
	mov ah, byte ptr [edi + 0x87]
L149278:
	mov word ptr [edi + 0x86], ax
L14927f:
	mov eax, dword ptr [esi + 0x88]
	{load} or eax, eax
	je L1492d0
	{load} or ax, ax
	je L1492a9
	{load} or al, al
	jne L149298
	mov al, byte ptr [edi + 0x88]
L149298:
	{load} or ah, ah
	jne L1492a2
	mov ah, byte ptr [edi + 0x89]
L1492a2:
	mov word ptr [edi + 0x88], ax
L1492a9:
	mov ax, word ptr [esi + 0x8a]
	{load} or ax, ax
	je L1492d0
	{load} or al, al
	jne L1492bf
	mov al, byte ptr [edi + 0x8a]
L1492bf:
	{load} or ah, ah
	jne L1492c9
	mov ah, byte ptr [edi + 0x8b]
L1492c9:
	mov word ptr [edi + 0x8a], ax
L1492d0:
	mov eax, dword ptr [esi + 0x8c]
	{load} or eax, eax
	je L149321
	{load} or ax, ax
	je L1492fa
	{load} or al, al
	jne L1492e9
	mov al, byte ptr [edi + 0x8c]
L1492e9:
	{load} or ah, ah
	jne L1492f3
	mov ah, byte ptr [edi + 0x8d]
L1492f3:
	mov word ptr [edi + 0x8c], ax
L1492fa:
	mov ax, word ptr [esi + 0x8e]
	{load} or ax, ax
	je L149321
	{load} or al, al
	jne L149310
	mov al, byte ptr [edi + 0x8e]
L149310:
	{load} or ah, ah
	jne L14931a
	mov ah, byte ptr [edi + 0x8f]
L14931a:
	mov word ptr [edi + 0x8e], ax
L149321:
	mov eax, dword ptr [esi + 0x90]
	{load} or eax, eax
	je L149372
	{load} or ax, ax
	je L14934b
	{load} or al, al
	jne L14933a
	mov al, byte ptr [edi + 0x90]
L14933a:
	{load} or ah, ah
	jne L149344
	mov ah, byte ptr [edi + 0x91]
L149344:
	mov word ptr [edi + 0x90], ax
L14934b:
	mov ax, word ptr [esi + 0x92]
	{load} or ax, ax
	je L149372
	{load} or al, al
	jne L149361
	mov al, byte ptr [edi + 0x92]
L149361:
	{load} or ah, ah
	jne L14936b
	mov ah, byte ptr [edi + 0x93]
L14936b:
	mov word ptr [edi + 0x92], ax
L149372:
	mov eax, dword ptr [esi + 0x94]
	{load} or eax, eax
	je L1493c3
	{load} or ax, ax
	je L14939c
	{load} or al, al
	jne L14938b
	mov al, byte ptr [edi + 0x94]
L14938b:
	{load} or ah, ah
	jne L149395
	mov ah, byte ptr [edi + 0x95]
L149395:
	mov word ptr [edi + 0x94], ax
L14939c:
	mov ax, word ptr [esi + 0x96]
	{load} or ax, ax
	je L1493c3
	{load} or al, al
	jne L1493b2
	mov al, byte ptr [edi + 0x96]
L1493b2:
	{load} or ah, ah
	jne L1493bc
	mov ah, byte ptr [edi + 0x97]
L1493bc:
	mov word ptr [edi + 0x96], ax
L1493c3:
	mov eax, dword ptr [esi + 0x98]
	{load} or eax, eax
	je L149414
	{load} or ax, ax
	je L1493ed
	{load} or al, al
	jne L1493dc
	mov al, byte ptr [edi + 0x98]
L1493dc:
	{load} or ah, ah
	jne L1493e6
	mov ah, byte ptr [edi + 0x99]
L1493e6:
	mov word ptr [edi + 0x98], ax
L1493ed:
	mov ax, word ptr [esi + 0x9a]
	{load} or ax, ax
	je L149414
	{load} or al, al
	jne L149403
	mov al, byte ptr [edi + 0x9a]
L149403:
	{load} or ah, ah
	jne L14940d
	mov ah, byte ptr [edi + 0x9b]
L14940d:
	mov word ptr [edi + 0x9a], ax
L149414:
	mov eax, dword ptr [esi + 0x9c]
	{load} or eax, eax
	je L149465
	{load} or ax, ax
	je L14943e
	{load} or al, al
	jne L14942d
	mov al, byte ptr [edi + 0x9c]
L14942d:
	{load} or ah, ah
	jne L149437
	mov ah, byte ptr [edi + 0x9d]
L149437:
	mov word ptr [edi + 0x9c], ax
L14943e:
	mov ax, word ptr [esi + 0x9e]
	{load} or ax, ax
	je L149465
	{load} or al, al
	jne L149454
	mov al, byte ptr [edi + 0x9e]
L149454:
	{load} or ah, ah
	jne L14945e
	mov ah, byte ptr [edi + 0x9f]
L14945e:
	mov word ptr [edi + 0x9e], ax
L149465:
	mov eax, dword ptr [esi + 0xa0]
	{load} or eax, eax
	je L1494b6
	{load} or ax, ax
	je L14948f
	{load} or al, al
	jne L14947e
	mov al, byte ptr [edi + 0xa0]
L14947e:
	{load} or ah, ah
	jne L149488
	mov ah, byte ptr [edi + 0xa1]
L149488:
	mov word ptr [edi + 0xa0], ax
L14948f:
	mov ax, word ptr [esi + 0xa2]
	{load} or ax, ax
	je L1494b6
	{load} or al, al
	jne L1494a5
	mov al, byte ptr [edi + 0xa2]
L1494a5:
	{load} or ah, ah
	jne L1494af
	mov ah, byte ptr [edi + 0xa3]
L1494af:
	mov word ptr [edi + 0xa2], ax
L1494b6:
	mov eax, dword ptr [esi + 0xa4]
	{load} or eax, eax
	je L149507
	{load} or ax, ax
	je L1494e0
	{load} or al, al
	jne L1494cf
	mov al, byte ptr [edi + 0xa4]
L1494cf:
	{load} or ah, ah
	jne L1494d9
	mov ah, byte ptr [edi + 0xa5]
L1494d9:
	mov word ptr [edi + 0xa4], ax
L1494e0:
	mov ax, word ptr [esi + 0xa6]
	{load} or ax, ax
	je L149507
	{load} or al, al
	jne L1494f6
	mov al, byte ptr [edi + 0xa6]
L1494f6:
	{load} or ah, ah
	jne L149500
	mov ah, byte ptr [edi + 0xa7]
L149500:
	mov word ptr [edi + 0xa6], ax
L149507:
	mov eax, dword ptr [esi + 0xa8]
	{load} or eax, eax
	je L149558
	{load} or ax, ax
	je L149531
	{load} or al, al
	jne L149520
	mov al, byte ptr [edi + 0xa8]
L149520:
	{load} or ah, ah
	jne L14952a
	mov ah, byte ptr [edi + 0xa9]
L14952a:
	mov word ptr [edi + 0xa8], ax
L149531:
	mov ax, word ptr [esi + 0xaa]
	{load} or ax, ax
	je L149558
	{load} or al, al
	jne L149547
	mov al, byte ptr [edi + 0xaa]
L149547:
	{load} or ah, ah
	jne L149551
	mov ah, byte ptr [edi + 0xab]
L149551:
	mov word ptr [edi + 0xaa], ax
L149558:
	mov eax, dword ptr [esi + 0xac]
	{load} or eax, eax
	je L1495a9
	{load} or ax, ax
	je L149582
	{load} or al, al
	jne L149571
	mov al, byte ptr [edi + 0xac]
L149571:
	{load} or ah, ah
	jne L14957b
	mov ah, byte ptr [edi + 0xad]
L14957b:
	mov word ptr [edi + 0xac], ax
L149582:
	mov ax, word ptr [esi + 0xae]
	{load} or ax, ax
	je L1495a9
	{load} or al, al
	jne L149598
	mov al, byte ptr [edi + 0xae]
L149598:
	{load} or ah, ah
	jne L1495a2
	mov ah, byte ptr [edi + 0xaf]
L1495a2:
	mov word ptr [edi + 0xae], ax
L1495a9:
	mov eax, dword ptr [esi + 0xb0]
	{load} or eax, eax
	je L1495fa
	{load} or ax, ax
	je L1495d3
	{load} or al, al
	jne L1495c2
	mov al, byte ptr [edi + 0xb0]
L1495c2:
	{load} or ah, ah
	jne L1495cc
	mov ah, byte ptr [edi + 0xb1]
L1495cc:
	mov word ptr [edi + 0xb0], ax
L1495d3:
	mov ax, word ptr [esi + 0xb2]
	{load} or ax, ax
	je L1495fa
	{load} or al, al
	jne L1495e9
	mov al, byte ptr [edi + 0xb2]
L1495e9:
	{load} or ah, ah
	jne L1495f3
	mov ah, byte ptr [edi + 0xb3]
L1495f3:
	mov word ptr [edi + 0xb2], ax
L1495fa:
	mov eax, dword ptr [esi + 0xb4]
	{load} or eax, eax
	je L14964b
	{load} or ax, ax
	je L149624
	{load} or al, al
	jne L149613
	mov al, byte ptr [edi + 0xb4]
L149613:
	{load} or ah, ah
	jne L14961d
	mov ah, byte ptr [edi + 0xb5]
L14961d:
	mov word ptr [edi + 0xb4], ax
L149624:
	mov ax, word ptr [esi + 0xb6]
	{load} or ax, ax
	je L14964b
	{load} or al, al
	jne L14963a
	mov al, byte ptr [edi + 0xb6]
L14963a:
	{load} or ah, ah
	jne L149644
	mov ah, byte ptr [edi + 0xb7]
L149644:
	mov word ptr [edi + 0xb6], ax
L14964b:
	mov eax, dword ptr [esi + 0xb8]
	{load} or eax, eax
	je L14969c
	{load} or ax, ax
	je L149675
	{load} or al, al
	jne L149664
	mov al, byte ptr [edi + 0xb8]
L149664:
	{load} or ah, ah
	jne L14966e
	mov ah, byte ptr [edi + 0xb9]
L14966e:
	mov word ptr [edi + 0xb8], ax
L149675:
	mov ax, word ptr [esi + 0xba]
	{load} or ax, ax
	je L14969c
	{load} or al, al
	jne L14968b
	mov al, byte ptr [edi + 0xba]
L14968b:
	{load} or ah, ah
	jne L149695
	mov ah, byte ptr [edi + 0xbb]
L149695:
	mov word ptr [edi + 0xba], ax
L14969c:
	mov eax, dword ptr [esi + 0xbc]
	{load} or eax, eax
	je L1496ed
	{load} or ax, ax
	je L1496c6
	{load} or al, al
	jne L1496b5
	mov al, byte ptr [edi + 0xbc]
L1496b5:
	{load} or ah, ah
	jne L1496bf
	mov ah, byte ptr [edi + 0xbd]
L1496bf:
	mov word ptr [edi + 0xbc], ax
L1496c6:
	mov ax, word ptr [esi + 0xbe]
	{load} or ax, ax
	je L1496ed
	{load} or al, al
	jne L1496dc
	mov al, byte ptr [edi + 0xbe]
L1496dc:
	{load} or ah, ah
	jne L1496e6
	mov ah, byte ptr [edi + 0xbf]
L1496e6:
	mov word ptr [edi + 0xbe], ax
L1496ed:
	mov eax, dword ptr [esi + 0xc0]
	{load} or eax, eax
	je L14973e
	{load} or ax, ax
	je L149717
	{load} or al, al
	jne L149706
	mov al, byte ptr [edi + 0xc0]
L149706:
	{load} or ah, ah
	jne L149710
	mov ah, byte ptr [edi + 0xc1]
L149710:
	mov word ptr [edi + 0xc0], ax
L149717:
	mov ax, word ptr [esi + 0xc2]
	{load} or ax, ax
	je L14973e
	{load} or al, al
	jne L14972d
	mov al, byte ptr [edi + 0xc2]
L14972d:
	{load} or ah, ah
	jne L149737
	mov ah, byte ptr [edi + 0xc3]
L149737:
	mov word ptr [edi + 0xc2], ax
L14973e:
	mov eax, dword ptr [esi + 0xc4]
	{load} or eax, eax
	je L14978f
	{load} or ax, ax
	je L149768
	{load} or al, al
	jne L149757
	mov al, byte ptr [edi + 0xc4]
L149757:
	{load} or ah, ah
	jne L149761
	mov ah, byte ptr [edi + 0xc5]
L149761:
	mov word ptr [edi + 0xc4], ax
L149768:
	mov ax, word ptr [esi + 0xc6]
	{load} or ax, ax
	je L14978f
	{load} or al, al
	jne L14977e
	mov al, byte ptr [edi + 0xc6]
L14977e:
	{load} or ah, ah
	jne L149788
	mov ah, byte ptr [edi + 0xc7]
L149788:
	mov word ptr [edi + 0xc6], ax
L14978f:
	mov eax, dword ptr [esi + 0xc8]
	{load} or eax, eax
	je L1497e0
	{load} or ax, ax
	je L1497b9
	{load} or al, al
	jne L1497a8
	mov al, byte ptr [edi + 0xc8]
L1497a8:
	{load} or ah, ah
	jne L1497b2
	mov ah, byte ptr [edi + 0xc9]
L1497b2:
	mov word ptr [edi + 0xc8], ax
L1497b9:
	mov ax, word ptr [esi + 0xca]
	{load} or ax, ax
	je L1497e0
	{load} or al, al
	jne L1497cf
	mov al, byte ptr [edi + 0xca]
L1497cf:
	{load} or ah, ah
	jne L1497d9
	mov ah, byte ptr [edi + 0xcb]
L1497d9:
	mov word ptr [edi + 0xca], ax
L1497e0:
	mov eax, dword ptr [esi + 0xcc]
	{load} or eax, eax
	je L149831
	{load} or ax, ax
	je L14980a
	{load} or al, al
	jne L1497f9
	mov al, byte ptr [edi + 0xcc]
L1497f9:
	{load} or ah, ah
	jne L149803
	mov ah, byte ptr [edi + 0xcd]
L149803:
	mov word ptr [edi + 0xcc], ax
L14980a:
	mov ax, word ptr [esi + 0xce]
	{load} or ax, ax
	je L149831
	{load} or al, al
	jne L149820
	mov al, byte ptr [edi + 0xce]
L149820:
	{load} or ah, ah
	jne L14982a
	mov ah, byte ptr [edi + 0xcf]
L14982a:
	mov word ptr [edi + 0xce], ax
L149831:
	mov eax, dword ptr [esi + 0xd0]
	{load} or eax, eax
	je L149882
	{load} or ax, ax
	je L14985b
	{load} or al, al
	jne L14984a
	mov al, byte ptr [edi + 0xd0]
L14984a:
	{load} or ah, ah
	jne L149854
	mov ah, byte ptr [edi + 0xd1]
L149854:
	mov word ptr [edi + 0xd0], ax
L14985b:
	mov ax, word ptr [esi + 0xd2]
	{load} or ax, ax
	je L149882
	{load} or al, al
	jne L149871
	mov al, byte ptr [edi + 0xd2]
L149871:
	{load} or ah, ah
	jne L14987b
	mov ah, byte ptr [edi + 0xd3]
L14987b:
	mov word ptr [edi + 0xd2], ax
L149882:
	mov eax, dword ptr [esi + 0xd4]
	{load} or eax, eax
	je L1498d3
	{load} or ax, ax
	je L1498ac
	{load} or al, al
	jne L14989b
	mov al, byte ptr [edi + 0xd4]
L14989b:
	{load} or ah, ah
	jne L1498a5
	mov ah, byte ptr [edi + 0xd5]
L1498a5:
	mov word ptr [edi + 0xd4], ax
L1498ac:
	mov ax, word ptr [esi + 0xd6]
	{load} or ax, ax
	je L1498d3
	{load} or al, al
	jne L1498c2
	mov al, byte ptr [edi + 0xd6]
L1498c2:
	{load} or ah, ah
	jne L1498cc
	mov ah, byte ptr [edi + 0xd7]
L1498cc:
	mov word ptr [edi + 0xd6], ax
L1498d3:
	mov eax, dword ptr [esi + 0xd8]
	{load} or eax, eax
	je L149924
	{load} or ax, ax
	je L1498fd
	{load} or al, al
	jne L1498ec
	mov al, byte ptr [edi + 0xd8]
L1498ec:
	{load} or ah, ah
	jne L1498f6
	mov ah, byte ptr [edi + 0xd9]
L1498f6:
	mov word ptr [edi + 0xd8], ax
L1498fd:
	mov ax, word ptr [esi + 0xda]
	{load} or ax, ax
	je L149924
	{load} or al, al
	jne L149913
	mov al, byte ptr [edi + 0xda]
L149913:
	{load} or ah, ah
	jne L14991d
	mov ah, byte ptr [edi + 0xdb]
L14991d:
	mov word ptr [edi + 0xda], ax
L149924:
	mov eax, dword ptr [esi + 0xdc]
	{load} or eax, eax
	je L149975
	{load} or ax, ax
	je L14994e
	{load} or al, al
	jne L14993d
	mov al, byte ptr [edi + 0xdc]
L14993d:
	{load} or ah, ah
	jne L149947
	mov ah, byte ptr [edi + 0xdd]
L149947:
	mov word ptr [edi + 0xdc], ax
L14994e:
	mov ax, word ptr [esi + 0xde]
	{load} or ax, ax
	je L149975
	{load} or al, al
	jne L149964
	mov al, byte ptr [edi + 0xde]
L149964:
	{load} or ah, ah
	jne L14996e
	mov ah, byte ptr [edi + 0xdf]
L14996e:
	mov word ptr [edi + 0xde], ax
L149975:
	mov eax, dword ptr [esi + 0xe0]
	{load} or eax, eax
	je L1499c6
	{load} or ax, ax
	je L14999f
	{load} or al, al
	jne L14998e
	mov al, byte ptr [edi + 0xe0]
L14998e:
	{load} or ah, ah
	jne L149998
	mov ah, byte ptr [edi + 0xe1]
L149998:
	mov word ptr [edi + 0xe0], ax
L14999f:
	mov ax, word ptr [esi + 0xe2]
	{load} or ax, ax
	je L1499c6
	{load} or al, al
	jne L1499b5
	mov al, byte ptr [edi + 0xe2]
L1499b5:
	{load} or ah, ah
	jne L1499bf
	mov ah, byte ptr [edi + 0xe3]
L1499bf:
	mov word ptr [edi + 0xe2], ax
L1499c6:
	mov eax, dword ptr [esi + 0xe4]
	{load} or eax, eax
	je L149a17
	{load} or ax, ax
	je L1499f0
	{load} or al, al
	jne L1499df
	mov al, byte ptr [edi + 0xe4]
L1499df:
	{load} or ah, ah
	jne L1499e9
	mov ah, byte ptr [edi + 0xe5]
L1499e9:
	mov word ptr [edi + 0xe4], ax
L1499f0:
	mov ax, word ptr [esi + 0xe6]
	{load} or ax, ax
	je L149a17
	{load} or al, al
	jne L149a06
	mov al, byte ptr [edi + 0xe6]
L149a06:
	{load} or ah, ah
	jne L149a10
	mov ah, byte ptr [edi + 0xe7]
L149a10:
	mov word ptr [edi + 0xe6], ax
L149a17:
	mov eax, dword ptr [esi + 0xe8]
	{load} or eax, eax
	je L149a68
	{load} or ax, ax
	je L149a41
	{load} or al, al
	jne L149a30
	mov al, byte ptr [edi + 0xe8]
L149a30:
	{load} or ah, ah
	jne L149a3a
	mov ah, byte ptr [edi + 0xe9]
L149a3a:
	mov word ptr [edi + 0xe8], ax
L149a41:
	mov ax, word ptr [esi + 0xea]
	{load} or ax, ax
	je L149a68
	{load} or al, al
	jne L149a57
	mov al, byte ptr [edi + 0xea]
L149a57:
	{load} or ah, ah
	jne L149a61
	mov ah, byte ptr [edi + 0xeb]
L149a61:
	mov word ptr [edi + 0xea], ax
L149a68:
	mov eax, dword ptr [esi + 0xec]
	{load} or eax, eax
	je L149ab9
	{load} or ax, ax
	je L149a92
	{load} or al, al
	jne L149a81
	mov al, byte ptr [edi + 0xec]
L149a81:
	{load} or ah, ah
	jne L149a8b
	mov ah, byte ptr [edi + 0xed]
L149a8b:
	mov word ptr [edi + 0xec], ax
L149a92:
	mov ax, word ptr [esi + 0xee]
	{load} or ax, ax
	je L149ab9
	{load} or al, al
	jne L149aa8
	mov al, byte ptr [edi + 0xee]
L149aa8:
	{load} or ah, ah
	jne L149ab2
	mov ah, byte ptr [edi + 0xef]
L149ab2:
	mov word ptr [edi + 0xee], ax
L149ab9:
	mov eax, dword ptr [esi + 0xf0]
	{load} or eax, eax
	je L149b0a
	{load} or ax, ax
	je L149ae3
	{load} or al, al
	jne L149ad2
	mov al, byte ptr [edi + 0xf0]
L149ad2:
	{load} or ah, ah
	jne L149adc
	mov ah, byte ptr [edi + 0xf1]
L149adc:
	mov word ptr [edi + 0xf0], ax
L149ae3:
	mov ax, word ptr [esi + 0xf2]
	{load} or ax, ax
	je L149b0a
	{load} or al, al
	jne L149af9
	mov al, byte ptr [edi + 0xf2]
L149af9:
	{load} or ah, ah
	jne L149b03
	mov ah, byte ptr [edi + 0xf3]
L149b03:
	mov word ptr [edi + 0xf2], ax
L149b0a:
	mov eax, dword ptr [esi + 0xf4]
	{load} or eax, eax
	je L149b5b
	{load} or ax, ax
	je L149b34
	{load} or al, al
	jne L149b23
	mov al, byte ptr [edi + 0xf4]
L149b23:
	{load} or ah, ah
	jne L149b2d
	mov ah, byte ptr [edi + 0xf5]
L149b2d:
	mov word ptr [edi + 0xf4], ax
L149b34:
	mov ax, word ptr [esi + 0xf6]
	{load} or ax, ax
	je L149b5b
	{load} or al, al
	jne L149b4a
	mov al, byte ptr [edi + 0xf6]
L149b4a:
	{load} or ah, ah
	jne L149b54
	mov ah, byte ptr [edi + 0xf7]
L149b54:
	mov word ptr [edi + 0xf6], ax
L149b5b:
	mov eax, dword ptr [esi + 0xf8]
	{load} or eax, eax
	je L149bac
	{load} or ax, ax
	je L149b85
	{load} or al, al
	jne L149b74
	mov al, byte ptr [edi + 0xf8]
L149b74:
	{load} or ah, ah
	jne L149b7e
	mov ah, byte ptr [edi + 0xf9]
L149b7e:
	mov word ptr [edi + 0xf8], ax
L149b85:
	mov ax, word ptr [esi + 0xfa]
	{load} or ax, ax
	je L149bac
	{load} or al, al
	jne L149b9b
	mov al, byte ptr [edi + 0xfa]
L149b9b:
	{load} or ah, ah
	jne L149ba5
	mov ah, byte ptr [edi + 0xfb]
L149ba5:
	mov word ptr [edi + 0xfa], ax
L149bac:
	mov eax, dword ptr [esi + 0xfc]
	{load} or eax, eax
	je L149bfd
	{load} or ax, ax
	je L149bd6
	{load} or al, al
	jne L149bc5
	mov al, byte ptr [edi + 0xfc]
L149bc5:
	{load} or ah, ah
	jne L149bcf
	mov ah, byte ptr [edi + 0xfd]
L149bcf:
	mov word ptr [edi + 0xfc], ax
L149bd6:
	mov ax, word ptr [esi + 0xfe]
	{load} or ax, ax
	je L149bfd
	{load} or al, al
	jne L149bec
	mov al, byte ptr [edi + 0xfe]
L149bec:
	{load} or ah, ah
	jne L149bf6
	mov ah, byte ptr [edi + 0xff]
L149bf6:
	mov word ptr [edi + 0xfe], ax
L149bfd:
	mov eax, dword ptr [esi + 0x100]
	{load} or eax, eax
	je L149c4e
	{load} or ax, ax
	je L149c27
	{load} or al, al
	jne L149c16
	mov al, byte ptr [edi + 0x100]
L149c16:
	{load} or ah, ah
	jne L149c20
	mov ah, byte ptr [edi + 0x101]
L149c20:
	mov word ptr [edi + 0x100], ax
L149c27:
	mov ax, word ptr [esi + 0x102]
	{load} or ax, ax
	je L149c4e
	{load} or al, al
	jne L149c3d
	mov al, byte ptr [edi + 0x102]
L149c3d:
	{load} or ah, ah
	jne L149c47
	mov ah, byte ptr [edi + 0x103]
L149c47:
	mov word ptr [edi + 0x102], ax
L149c4e:
	mov eax, dword ptr [esi + 0x104]
	{load} or eax, eax
	je L149c9f
	{load} or ax, ax
	je L149c78
	{load} or al, al
	jne L149c67
	mov al, byte ptr [edi + 0x104]
L149c67:
	{load} or ah, ah
	jne L149c71
	mov ah, byte ptr [edi + 0x105]
L149c71:
	mov word ptr [edi + 0x104], ax
L149c78:
	mov ax, word ptr [esi + 0x106]
	{load} or ax, ax
	je L149c9f
	{load} or al, al
	jne L149c8e
	mov al, byte ptr [edi + 0x106]
L149c8e:
	{load} or ah, ah
	jne L149c98
	mov ah, byte ptr [edi + 0x107]
L149c98:
	mov word ptr [edi + 0x106], ax
L149c9f:
	mov eax, dword ptr [esi + 0x108]
	{load} or eax, eax
	je L149cf0
	{load} or ax, ax
	je L149cc9
	{load} or al, al
	jne L149cb8
	mov al, byte ptr [edi + 0x108]
L149cb8:
	{load} or ah, ah
	jne L149cc2
	mov ah, byte ptr [edi + 0x109]
L149cc2:
	mov word ptr [edi + 0x108], ax
L149cc9:
	mov ax, word ptr [esi + 0x10a]
	{load} or ax, ax
	je L149cf0
	{load} or al, al
	jne L149cdf
	mov al, byte ptr [edi + 0x10a]
L149cdf:
	{load} or ah, ah
	jne L149ce9
	mov ah, byte ptr [edi + 0x10b]
L149ce9:
	mov word ptr [edi + 0x10a], ax
L149cf0:
	mov eax, dword ptr [esi + 0x10c]
	{load} or eax, eax
	je L149d41
	{load} or ax, ax
	je L149d1a
	{load} or al, al
	jne L149d09
	mov al, byte ptr [edi + 0x10c]
L149d09:
	{load} or ah, ah
	jne L149d13
	mov ah, byte ptr [edi + 0x10d]
L149d13:
	mov word ptr [edi + 0x10c], ax
L149d1a:
	mov ax, word ptr [esi + 0x10e]
	{load} or ax, ax
	je L149d41
	{load} or al, al
	jne L149d30
	mov al, byte ptr [edi + 0x10e]
L149d30:
	{load} or ah, ah
	jne L149d3a
	mov ah, byte ptr [edi + 0x10f]
L149d3a:
	mov word ptr [edi + 0x10e], ax
L149d41:
	mov eax, dword ptr [esi + 0x110]
	{load} or eax, eax
	je L149d92
	{load} or ax, ax
	je L149d6b
	{load} or al, al
	jne L149d5a
	mov al, byte ptr [edi + 0x110]
L149d5a:
	{load} or ah, ah
	jne L149d64
	mov ah, byte ptr [edi + 0x111]
L149d64:
	mov word ptr [edi + 0x110], ax
L149d6b:
	mov ax, word ptr [esi + 0x112]
	{load} or ax, ax
	je L149d92
	{load} or al, al
	jne L149d81
	mov al, byte ptr [edi + 0x112]
L149d81:
	{load} or ah, ah
	jne L149d8b
	mov ah, byte ptr [edi + 0x113]
L149d8b:
	mov word ptr [edi + 0x112], ax
L149d92:
	mov eax, dword ptr [esi + 0x114]
	{load} or eax, eax
	je L149de3
	{load} or ax, ax
	je L149dbc
	{load} or al, al
	jne L149dab
	mov al, byte ptr [edi + 0x114]
L149dab:
	{load} or ah, ah
	jne L149db5
	mov ah, byte ptr [edi + 0x115]
L149db5:
	mov word ptr [edi + 0x114], ax
L149dbc:
	mov ax, word ptr [esi + 0x116]
	{load} or ax, ax
	je L149de3
	{load} or al, al
	jne L149dd2
	mov al, byte ptr [edi + 0x116]
L149dd2:
	{load} or ah, ah
	jne L149ddc
	mov ah, byte ptr [edi + 0x117]
L149ddc:
	mov word ptr [edi + 0x116], ax
L149de3:
	mov eax, dword ptr [esi + 0x118]
	{load} or eax, eax
	je L149e34
	{load} or ax, ax
	je L149e0d
	{load} or al, al
	jne L149dfc
	mov al, byte ptr [edi + 0x118]
L149dfc:
	{load} or ah, ah
	jne L149e06
	mov ah, byte ptr [edi + 0x119]
L149e06:
	mov word ptr [edi + 0x118], ax
L149e0d:
	mov ax, word ptr [esi + 0x11a]
	{load} or ax, ax
	je L149e34
	{load} or al, al
	jne L149e23
	mov al, byte ptr [edi + 0x11a]
L149e23:
	{load} or ah, ah
	jne L149e2d
	mov ah, byte ptr [edi + 0x11b]
L149e2d:
	mov word ptr [edi + 0x11a], ax
L149e34:
	mov eax, dword ptr [esi + 0x11c]
	{load} or eax, eax
	je L149e85
	{load} or ax, ax
	je L149e5e
	{load} or al, al
	jne L149e4d
	mov al, byte ptr [edi + 0x11c]
L149e4d:
	{load} or ah, ah
	jne L149e57
	mov ah, byte ptr [edi + 0x11d]
L149e57:
	mov word ptr [edi + 0x11c], ax
L149e5e:
	mov ax, word ptr [esi + 0x11e]
	{load} or ax, ax
	je L149e85
	{load} or al, al
	jne L149e74
	mov al, byte ptr [edi + 0x11e]
L149e74:
	{load} or ah, ah
	jne L149e7e
	mov ah, byte ptr [edi + 0x11f]
L149e7e:
	mov word ptr [edi + 0x11e], ax
L149e85:
	mov eax, dword ptr [esi + 0x120]
	{load} or eax, eax
	je L149ed6
	{load} or ax, ax
	je L149eaf
	{load} or al, al
	jne L149e9e
	mov al, byte ptr [edi + 0x120]
L149e9e:
	{load} or ah, ah
	jne L149ea8
	mov ah, byte ptr [edi + 0x121]
L149ea8:
	mov word ptr [edi + 0x120], ax
L149eaf:
	mov ax, word ptr [esi + 0x122]
	{load} or ax, ax
	je L149ed6
	{load} or al, al
	jne L149ec5
	mov al, byte ptr [edi + 0x122]
L149ec5:
	{load} or ah, ah
	jne L149ecf
	mov ah, byte ptr [edi + 0x123]
L149ecf:
	mov word ptr [edi + 0x122], ax
L149ed6:
	mov eax, dword ptr [esi + 0x124]
	{load} or eax, eax
	je L149f27
	{load} or ax, ax
	je L149f00
	{load} or al, al
	jne L149eef
	mov al, byte ptr [edi + 0x124]
L149eef:
	{load} or ah, ah
	jne L149ef9
	mov ah, byte ptr [edi + 0x125]
L149ef9:
	mov word ptr [edi + 0x124], ax
L149f00:
	mov ax, word ptr [esi + 0x126]
	{load} or ax, ax
	je L149f27
	{load} or al, al
	jne L149f16
	mov al, byte ptr [edi + 0x126]
L149f16:
	{load} or ah, ah
	jne L149f20
	mov ah, byte ptr [edi + 0x127]
L149f20:
	mov word ptr [edi + 0x126], ax
L149f27:
	mov eax, dword ptr [esi + 0x128]
	{load} or eax, eax
	je L149f78
	{load} or ax, ax
	je L149f51
	{load} or al, al
	jne L149f40
	mov al, byte ptr [edi + 0x128]
L149f40:
	{load} or ah, ah
	jne L149f4a
	mov ah, byte ptr [edi + 0x129]
L149f4a:
	mov word ptr [edi + 0x128], ax
L149f51:
	mov ax, word ptr [esi + 0x12a]
	{load} or ax, ax
	je L149f78
	{load} or al, al
	jne L149f67
	mov al, byte ptr [edi + 0x12a]
L149f67:
	{load} or ah, ah
	jne L149f71
	mov ah, byte ptr [edi + 0x12b]
L149f71:
	mov word ptr [edi + 0x12a], ax
L149f78:
	mov eax, dword ptr [esi + 0x12c]
	{load} or eax, eax
	je L149fc9
	{load} or ax, ax
	je L149fa2
	{load} or al, al
	jne L149f91
	mov al, byte ptr [edi + 0x12c]
L149f91:
	{load} or ah, ah
	jne L149f9b
	mov ah, byte ptr [edi + 0x12d]
L149f9b:
	mov word ptr [edi + 0x12c], ax
L149fa2:
	mov ax, word ptr [esi + 0x12e]
	{load} or ax, ax
	je L149fc9
	{load} or al, al
	jne L149fb8
	mov al, byte ptr [edi + 0x12e]
L149fb8:
	{load} or ah, ah
	jne L149fc2
	mov ah, byte ptr [edi + 0x12f]
L149fc2:
	mov word ptr [edi + 0x12e], ax
L149fc9:
	mov eax, dword ptr [esi + 0x130]
	{load} or eax, eax
	je L14a01a
	{load} or ax, ax
	je L149ff3
	{load} or al, al
	jne L149fe2
	mov al, byte ptr [edi + 0x130]
L149fe2:
	{load} or ah, ah
	jne L149fec
	mov ah, byte ptr [edi + 0x131]
L149fec:
	mov word ptr [edi + 0x130], ax
L149ff3:
	mov ax, word ptr [esi + 0x132]
	{load} or ax, ax
	je L14a01a
	{load} or al, al
	jne L14a009
	mov al, byte ptr [edi + 0x132]
L14a009:
	{load} or ah, ah
	jne L14a013
	mov ah, byte ptr [edi + 0x133]
L14a013:
	mov word ptr [edi + 0x132], ax
L14a01a:
	mov eax, dword ptr [esi + 0x134]
	{load} or eax, eax
	je L14a06b
	{load} or ax, ax
	je L14a044
	{load} or al, al
	jne L14a033
	mov al, byte ptr [edi + 0x134]
L14a033:
	{load} or ah, ah
	jne L14a03d
	mov ah, byte ptr [edi + 0x135]
L14a03d:
	mov word ptr [edi + 0x134], ax
L14a044:
	mov ax, word ptr [esi + 0x136]
	{load} or ax, ax
	je L14a06b
	{load} or al, al
	jne L14a05a
	mov al, byte ptr [edi + 0x136]
L14a05a:
	{load} or ah, ah
	jne L14a064
	mov ah, byte ptr [edi + 0x137]
L14a064:
	mov word ptr [edi + 0x136], ax
L14a06b:
	mov eax, dword ptr [esi + 0x138]
	{load} or eax, eax
	je L14a0bc
	{load} or ax, ax
	je L14a095
	{load} or al, al
	jne L14a084
	mov al, byte ptr [edi + 0x138]
L14a084:
	{load} or ah, ah
	jne L14a08e
	mov ah, byte ptr [edi + 0x139]
L14a08e:
	mov word ptr [edi + 0x138], ax
L14a095:
	mov ax, word ptr [esi + 0x13a]
	{load} or ax, ax
	je L14a0bc
	{load} or al, al
	jne L14a0ab
	mov al, byte ptr [edi + 0x13a]
L14a0ab:
	{load} or ah, ah
	jne L14a0b5
	mov ah, byte ptr [edi + 0x13b]
L14a0b5:
	mov word ptr [edi + 0x13a], ax
L14a0bc:
	mov eax, dword ptr [esi + 0x13c]
	{load} or eax, eax
	je L14a10d
	{load} or ax, ax
	je L14a0e6
	{load} or al, al
	jne L14a0d5
	mov al, byte ptr [edi + 0x13c]
L14a0d5:
	{load} or ah, ah
	jne L14a0df
	mov ah, byte ptr [edi + 0x13d]
L14a0df:
	mov word ptr [edi + 0x13c], ax
L14a0e6:
	mov ax, word ptr [esi + 0x13e]
	{load} or ax, ax
	je L14a10d
	{load} or al, al
	jne L14a0fc
	mov al, byte ptr [edi + 0x13e]
L14a0fc:
	{load} or ah, ah
	jne L14a106
	mov ah, byte ptr [edi + 0x13f]
L14a106:
	mov word ptr [edi + 0x13e], ax
L14a10d:
	add esi, 0x140
	add edi, 0x140
	dec ecx
	jne L148ac0
	popad
	ret

/* 0x14a122 */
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

/* 0x14a1db */
.globl gfx_blit_glyph10
gfx_blit_glyph10:
	pushad
	{load} mov esi, eax
	{load} mov edi, edx
	cmp ebx, 0
	jle L14a288
	{load} or ecx, ecx
	jne L14a288
L14a1f1:
	mov ax, word ptr [esi]
	{load} or ax, ax
	je L14a209
	{load} or al, al
	jne L14a1ff
	mov al, byte ptr [edi]
L14a1ff:
	{load} or ah, ah
	jne L14a206
	mov ah, byte ptr [edi + 1]
L14a206:
	mov word ptr [edi], ax
L14a209:
	mov ax, word ptr [esi + 2]
	{load} or ax, ax
	je L14a224
	{load} or al, al
	jne L14a219
	mov al, byte ptr [edi + 2]
L14a219:
	{load} or ah, ah
	jne L14a220
	mov ah, byte ptr [edi + 3]
L14a220:
	mov word ptr [edi + 2], ax
L14a224:
	mov ax, word ptr [esi + 4]
	{load} or ax, ax
	je L14a23f
	{load} or al, al
	jne L14a234
	mov al, byte ptr [edi + 4]
L14a234:
	{load} or ah, ah
	jne L14a23b
	mov ah, byte ptr [edi + 5]
L14a23b:
	mov word ptr [edi + 4], ax
L14a23f:
	mov ax, word ptr [esi + 6]
	{load} or ax, ax
	je L14a25a
	{load} or al, al
	jne L14a24f
	mov al, byte ptr [edi + 6]
L14a24f:
	{load} or ah, ah
	jne L14a256
	mov ah, byte ptr [edi + 7]
L14a256:
	mov word ptr [edi + 6], ax
L14a25a:
	mov ax, word ptr [esi + 8]
	{load} or ax, ax
	je L14a275
	{load} or al, al
	jne L14a26a
	mov al, byte ptr [edi + 8]
L14a26a:
	{load} or ah, ah
	jne L14a271
	mov ah, byte ptr [edi + 9]
L14a271:
	mov word ptr [edi + 8], ax
L14a275:
	add esi, 0x140
	add edi, 0x140
	dec ebx
	jne L14a1f1
L14a288:
	popad
	ret
