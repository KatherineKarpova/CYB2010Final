; Project Name: Final

.386
.model flat,stdcall
.stack 4096
ExitProcess proto,dwExitCode:dword

.data

BUFFER_MAX = 1024						; max characters the user can type							; size of the buffer used to read the whole file back

filehandle DWORD 0						; memory address for file
buffer BYTE (BUFFER_MAX+2) DUP(?)		; +2 leaves room for 0Dh and 0Ah
bufferSize DWORD ?						; size of the string in buffer including 0Dh and 0Ah
bytesRead DWORD ?						; number of bytes read from the file
bytesWritten DWORD ?	
consoleHandle HANDLE 0					; handle to standard output device (DWORD)

; messages to display to the user

nextActionMsg byte "Would you like to encrypt a new string [E], decrypt an existing string [D], brute force a string [B], or Quit [Q]? ",0

CaseTable BYTE 'E'
	DWORD Process_Encrypt
	EntrySize = ($ - CaseTable)
	BYTE 'D'
	DWORD Process_Decrypt
	BYTE 'B'
	DWORD Process_Brute
	BYTE 'Q'
	DWORD Process_Quit

NumberOfEntries = ($ - Casetable) / EntrySize

.code
main proc
	
Menu:
	call crlf
	call inputNextAction 
	jmp Menu

	invoke ExitProcess,0
main endp

;-----------------------------------------------------------------
inputNextAction proc
; asks user to type E, D, B, or Q to select the next process
; reads the character from the keyboard in al
; searches CaseTable for a matching option
; calls the procedure associated with that option
;-----------------------------------------------------------------
	mov edx, offset nextActionMsg
	call WriteString
	call crlf
	call ReadChar
	mov ebx, offset CaseTable	; ebx points to first byte element in the table
	mov ecx, NumberOfEntries	; loop through all entries until match found

L1: cmp al, [ebx]			; compare char from keyboard to value of first element in table
	jne L2					; if not equal, jump to next element/loop
	call near ptr [ebx+1]	; otherwise, call procedure for that value
	jmp L3
L2: add ebx,EntrySize
	loop L1
L3:
	ret
inputNextAction endp
end main