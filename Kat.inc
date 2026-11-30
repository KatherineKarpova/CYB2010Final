.data 
quitMsg byte "Exiting Program.",0
requestFilename byte "Please enter the filename: ",0

.code 

;----------------------------------------------------------------
Process_Brute proc
; enter file with encrypted message 
; tries to decrypt the message by brute force 
; by incrementing the key each loop starting a 1
;----------------------------------------------------------------
	mov edx, offset requestFilename
	call WriteString
	
	; read the file from the user

	mov edx, offset filename
	mov ecx, BUFFER_MAX
	call ReadString

	INVOKE CreateFile,
	ADDR filename,
	GENERIC_READ,
	DO_NOT_SHARE,
	NULL,
	OPEN_EXISTING,
	FILE_ATTRIBUTE_NORMAL,
	0

	INVOKE ReadFile,
	filehandle,
	ADDR readBuffer,
	READ_MAX,
	ADDR bytesRead,		; number of bytes actually read
	0

	mov KEY, 1			; use value in eax as the key
	L1:
		
	ret
Process_Brute endp
;----------------------------------------------------------------

;----------------------------------------------------------------
xorText proc
; xor each character stored in buffer with the key
; uses bufSize as the number of characters to process
; stores the changed characters back in buffer
;----------------------------------------------------------------
	push esi
	push ecx

	mov ecx, bufSize		; loop once for each char in the str
	mov esi, 0				; start at the first char in buffer

	XorChar:
		xor buffer[esi], KEY	; encrypt or decrypt current char
		inc esi					; move to the next char
		loop XorChar

	pop ecx
	pop esi
	
	ret
xorText endp


;-----------------------------------------------------------------
Process_Quit proc
; receives nothing
; prints "Exiting Program"
; exits the programw with exit code 0
;-----------------------------------------------------------------
	mov edx, offset quitMsg
	call WriteString
	invoke ExitProcess, 0
	
Process_Quit endp

