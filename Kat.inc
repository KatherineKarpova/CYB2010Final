.data

READ_MAX = 15
SCREEN_MAX = 20

; strings to display
requestFilename byte "Please type the filename. Press Enter when finished: ",0
endl equ <0dh, 0ah>
waitUserMsg byte "Press Enter to continue. Press 'Q' and press Enter to quit.",endl
failedTitle byte "File failed to open.",0
failedMsg byte "Check that the file exists and is spelt correctly. ",0
keyMsg byte "Key: ",0
outputMsg byte "| Output: ",0

; numbers used
lineCount dword 0
inputRead dword ?
readBuffer byte (READ_MAX+2) DUP (?)

.code 

;---------------------Brute Force Decryption---------------------
;----------------------------------------------------------------
Process_Brute proc
; open file with encrypted message and read the contents
; initialize key to 1 and increment until the decrypted message is readable
; print 15 characters of the string to the console after each attempt to decrypt
; irvine is used for ReadString (ReadConsole adds a CR LF that breaks the filename)
; and for WriteString/WriteDec to show the key (not a required output, WriteConsole can't print a number)
; everything else uses windows api calls
; returns nothing
;----------------------------------------------------------------
	
	; request and read the file from the user

	invoke WriteConsole,
	consoleHandle, 
	ADDR requestFilename,
	(LENGTHOF requestFilename)-1,
	ADDR bytesWritten,
	0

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

	; if the file opened successfully, read the contents, else show pop-up message and return

	cmp eax, -1	
	jne ReadContents
	INVOKE MessageBox,
	NULL, 
	ADDR failedMsg,
	ADDR failedTitle,
	MB_OK
	jmp Return

ReadContents:

	mov filehandle, eax

	INVOKE ReadFile,
	filehandle,
	ADDR readBuffer,	; holds address for original encrypted message
	READ_MAX,
	ADDR bytesRead,		; holds address for number of bytes actually read
	0

	; store the size of the contents into bufferSize

	mov eax, bytesRead
	mov bufferSize, eax
	add bufferSize, 2

	mov key, 0
	mov lineCount, 0

AttemptBrute:
	
	inc key

	mov edx, 0
	mov esi, 0
	mov ecx, bytesRead

	CopyReadBytes:
		mov dl, readBuffer[esi]
		mov buffer[esi], dl
		inc esi
		loop CopyReadBytes

	; load ebx = output's buffer, ecx = bytes read, and al = current key
	; attempt decrypting the message and add new line at the end of the buffer

	mov ebx, offset buffer	
	mov ecx, bytesRead
	mov al, byte ptr key
	call xorText
	mov esi, bytesRead
	mov byte ptr buffer[esi], 0dh
	mov byte ptr buffer[esi+1], 0ah

	; print out the current key's value and the output doing xor with it produced

	mov edx, offset keyMsg
	call WriteString
	mov eax, key
	call WriteDec
	mov edx, offset outputMsg
	call WriteString

	invoke WriteConsole,
	consoleHandle, 
	ADDR buffer,
	bufferSize,
	ADDR bytesWritten,
	0

	inc lineCount	; increment line count after each one is printed

	cmp lineCount, SCREEN_MAX	; if the line count equals max set as constants, pause and reset counter to 0
	je WaitUser

	cmp key, 255				; if key >= 255, stop attempts, else try again
	jae Return
	
	jmp attemptBrute

WaitUser:
	invoke WriteConsole,
	consoleHandle, 
	ADDR waitUserMsg,
	LENGTHOF waitUserMsg,
	ADDR bytesWritten,
	0

	invoke ReadConsole, 
	stdInHandle, 
	addr buffer,
	bufferSize, 
	addr inputRead, 0

	cmp buffer, 'q'
	je Return
	cmp buffer, 'Q'
	je Return

	mov lineCount, 0
	jmp attemptBrute
	
Return:
	invoke CloseHandle, filehandle
	ret
Process_Brute endp
;----------------------------------------------------------------

;---------------------------Xor Text-----------------------------
;----------------------------------------------------------------
xorText proc
; receives ebx as buffer, ecx as the number of bytes, and al as key
; xor each character stored in the buffer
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

