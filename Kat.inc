.data

READ_MAX = 15
SCREEN_MAX = 27		; best fit for the default size of my console when starting this program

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
; initialize key to 1 and increment until key = 255 or user quits
; print 15 characters of the string to the console after each attempt to decrypt
; irvine WriteString/WriteDec print the key and label output (an extra not required)
; everything else uses windows api calls
; returns nothing
;----------------------------------------------------------------
	
	; request/read the filename from the user and open the file

	call getReadFilename

	invoke CreateFile,
	addr filename,
	GENERIC_READ,
	DO_NOT_SHARE,
	NULL,
	OPEN_EXISTING,
	FILE_ATTRIBUTE_NORMAL,
	0

	; read the contents if the file opened successfully, else show pop-up error message and return

	cmp eax, -1	
	jne ReadContents
	invoke MessageBox,
	NULL, 
	addr failedMsg,
	addr failedTitle,
	MB_OK
	ret

ReadContents:

	mov filehandle, eax

	invoke ReadFile,
	filehandle,
	addr readBuffer,	; holds address for original encrypted message
	READ_MAX,
	addr bytesRead,		; holds address for number of bytes actually read
	0

	; store the number of bytes into bufferSize if bytes read > 0, else return
	cmp bytesRead, 0
	je Return
	mov eax, bytesRead
	mov bufferSize, eax
	add bufferSize, 2

	mov key, 0
	mov lineCount, 0

AttemptBrute:
	
	inc key

	; loop through the buffer that was read and store a new copy into the main buffer before every attempt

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

	; if a char is a control char, replace it with '~'
	; else skip it and move on to the next char
	; this implementation is because the control chars were interfering with printing 1 screen at a time

	mov esi, 0
CheckChar:					; ecx = bytesread because it was popped in xorText
	cmp buffer[esi], 20h	; 20h = space bar and is the first printable char in ascii
	jae NextChar
	mov buffer[esi], '~'

NextChar:
	inc esi
	loop CheckChar

	; add a new line at the end of the buffer 
	; esi = bytesRead from the end of the CheckChar loop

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
	addr buffer,
	bufferSize,
	addr bytesWritten,
	0

	inc lineCount				; increment line count after each one is printed

	cmp lineCount, SCREEN_MAX	; if the line count equals max set as constants, pause and reset counter to 0
	je WaitUser

	cmp key, 255				; if key >= 255, stop attempts, else try again
	jae Return
	
	jmp AttemptBrute

; pause the screen until the user presses Enter

WaitUser:
	invoke WriteConsole,
	consoleHandle, 
	addr waitUserMsg,
	lengthof waitUserMsg,
	addr bytesWritten,
	0

	invoke ReadConsole, 
	stdInHandle, 
	addr buffer,
	bufferSize, 
	addr inputRead, 0

	; q or Q returns to the menu, otherwise reset the line count and show the next screen

	cmp buffer, 'q'
	je Return
	cmp buffer, 'Q'
	je Return

	mov lineCount, 0
	jmp AttemptBrute
	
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
	cmp ecx, 0 ; skip loop if nothing to xor
	je XorDone
	mov esi, 0				; start at the first char in buffer

XorChar:
	xor [ebx + esi], al		; encrypt or decrypt current char
	inc esi					; move to the next char
	loop XorChar
XorDone:
	pop ecx
	pop esi
	
	ret
xorText endp
;----------------------------------------------------------------

;------------------Get/Read Filename From User-------------------
;----------------------------------------------------------------
getReadFilename proc
; requests a filename from the user via the console
; reads the input from keyboard
; stores it into the filename variable
;----------------------------------------------------------------
	invoke WriteConsole,
	consoleHandle, 
	addr requestFilename,
	(lengthof requestFilename)-1,
	addr bytesWritten,
	0

	invoke ReadConsole,
	stdInHandle,
	addr filename,
	BUFFER_MAX,
	addr inputRead,
	0

	; replace the 0dh with a 0 to terminate the string and remove the crlf ReadConsole added

	mov esi, inputRead
	mov filename[esi-2], 0

	ret
getReadFilename endp
;----------------------------------------------------------------
