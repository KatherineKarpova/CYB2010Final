.data 
READ_MAX = 15
SCREEN_MAX = 25
requestFilename byte "Please enter the filename: ",0
lineCount dword 0
stdInHandle handle ?
keyStr byte "Key: "
outputMsg byte " Output: "
inputRead dword ?
readBuffer byte (READ_MAX+2) DUP (?)
.code 

;----------------------------------------------------------------
Process_Brute proc
; open file with encrypted message and read the contents
; initialize key to 1 and increment until the decrypted message is readable
; print 15 characters of the string to the console after each decrypt attempt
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

	mov filehandle, eax

	INVOKE ReadFile,
	filehandle,
	ADDR readBuffer,	; holds address for original encrypted message
	READ_MAX,
	ADDR bytesRead,		; number of bytes actually read
	0
	
	; store both handles for writing to and reading from the console
	invoke GetStdHandle, STD_OUTPUT_HANDLE
	mov consoleHandle, eax
	invoke GetStdHandle, STD_INPUT_HANDLE
	mov stdInHandle, eax

	mov key, 0
	mov bufferSize, offset bytesRead
	add bufferSize, 2
AttemptBrute:
	inc key
	mov edx, 0
	mov esi, 0
	mov ecx, bytesRead
	copyRead:
		mov dl, readBuffer[esi]
		mov buffer[esi], dl
		inc esi
		loop copyRead

	; load ebx with buffer, ecx with 15 for how many chars to process, and al with current key
	mov ebx, offset buffer	
	mov ecx, bytesRead
	mov al, byte ptr key
	call xorText				; attempt decrypting the message and add new line at the end of the buffer
	mov esi, bytesRead
	mov byte ptr buffer[esi], 0dh
	mov byte ptr buffer[esi+1], 0ah

	invoke WriteConsole,
	consoleHandle, 
	ADDR buffer,
	bufferSize,
	ADDR bytesWritten,
	0

	inc lineCount
	cmp lineCount, SCREEN_MAX	; if the line count equals 55, pause and reset counter to 0
	je WaitUser

	cmp key, 255		; if key >= 255, stop attempts, else try again
	jae Return
	
	jmp attemptBrute
	

WaitUser:
	invoke ReadConsole, 
	stdInHandle, 
	addr buffer,
	bufferSize, 
	addr inputRead, 0

	cmp buffer, 'q'
	jmp Return
	cmp buffer, 'Q'
	jmp Return

	mov lineCount, 0
	jmp attemptBrute 
Return:
	invoke CloseHandle, filehandle
	ret
Process_Brute endp
;----------------------------------------------------------------

;----------------------------------------------------------------
xorText proc
; receives ebx as buffer, ecx as number of chars plus 2, and al as key
; xor each character stored
; uses bufferSize as the number of characters to process
; stores the changed characters back in buffer
;----------------------------------------------------------------
	push esi
	push ecx

	mov esi, 0					; start at the first char in buffer

	XorChar:
		xor [ebx + esi], al		; encrypt or decrypt current char
		inc esi					; move to the next char
		loop XorChar

	pop ecx
	pop esi
	
	ret
xorText endp

