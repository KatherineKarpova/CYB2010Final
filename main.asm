; Project Name: Final
; Authors: Kat Karpova and Arianna Pena Acosta

.386
.model flat,stdcall
.stack 4096
ExitProcess proto,dwExitCode:dword
INCLUDE Irvine32.inc

.data

BUFFER_MAX = 1024						; max characters the user can type
filename byte(BUFFER_MAX + 1) DUP(?)

; handles
filehandle DWORD 0						; memory address for file
consoleHandle HANDLE 0					; handle to standard output device (DWORD)
stdInHandle HANDLE ?					; handle to standard input device

; buffer related data
buffer BYTE (BUFFER_MAX+2) DUP(?)		; +2 leaves room for 0Dh and 0Ah
bufferSize DWORD ?						; size of the string in buffer including 0Dh and 0Ah
bytesRead DWORD ?						; number of bytes read from the file
bytesWritten DWORD ?	

; messages to display to the user
nextActionMsg byte "Would you like to encrypt a new string [1], decrypt an existing string [2], brute force a string [3], or Quit [0]? ",0
quitMsg byte "Exiting Program.",0

key dword ?

CaseTable BYTE '1'
	DWORD Process_Encrypt
	EntrySize = ($ - CaseTable)
	BYTE '2'
	DWORD Process_Decrypt
	BYTE '3'
	DWORD Process_Brute
	BYTE '0'
	DWORD Process_Quit

NumberOfEntries = ($ - Casetable) / EntrySize

INCLUDE Kat.inc
INCLUDE Arianna.inc
.code
main proc
	; store both handles for writing to and reading from the console here so all proc can use them
	invoke GetStdHandle, STD_OUTPUT_HANDLE
	mov consoleHandle, eax
	invoke GetStdHandle, STD_INPUT_HANDLE
	mov stdInHandle, eax
Menu:
	call crlf
	call inputNextAction 
	jmp Menu

main endp

;-----------------------------------------------------------------
inputNextAction proc
; asks user to type 1, 2, 3, or 0 to select the next process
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

;-----------------------------Quit--------------------------------
;----------------------------------------------------------------
Process_Quit proc
; receives nothing
; prints "Exiting Program"
; exits the program with exit code 0
;-----------------------------------------------------------------
	INVOKE WriteConsole, 
	consoleHandle,
	ADDR quitMsg,
	(LENGTHOf quitMsg)-1,
	ADDR bytesWritten,
	0

	invoke ExitProcess, 0
	ret	
Process_Quit endp

end main
