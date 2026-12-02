.data

;-------------------- Encryption -------------------------------
;----------------------------------------------------------------
; Encryption message to user
users_encryption BYTE "Enter a message to encrypt: ",0
user_key BYTE "Enter a key: ",0
users_filename BYTE "Enter a filename: ",0
;----------------------------------------------------------------

;-------------------- Decryption -------------------------------
;----------------------------------------------------------------
; Decryption message to user
decrypt_filename BYTE "Enter the filename with your 'encrypted' message: ",0
quit_msg BYTE "Exiting Program...",0
;----------------------------------------------------------------
.code

;-------------------- Encryption -------------------------------
;----------------------------------------------------------------
Process_Encrypt proc
    ; ask and then get the users message
    mov edx, offset users_encryption
    call WriteString

    mov edx, offset buffer
    mov ecx, BUFFER_MAX
    call ReadString
    mov bufferSize, eax

    ; ask and then get the users key
    mov edx, offset user_key
    call WriteString
    call ReadDec
    mov KEY, al

    ; take the users message and then encrypt it
    call xorText

    ; ask and then get the users filename
    mov edx, offset users_filename
    call WriteString

    mov edx, offset filename
    mov ecx, BUFFER_MAX
    call ReadString

    ; create the users file from filename
    INVOKE CreateFile,
        ADDR filename,
        GENERIC_WRITE,
        DO_NOT_SHARE,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        0

    mov filehandle, eax

    ; write encrypted message from the user
    mov ecx, bufferSize

    INVOKE WriteFile,
        filehandle,
        ADDR buffer,
        ecx,
        ADDR bytesWritten,
        0

    ; close file for user
    mov eax, filehandle
    call CloseFile

    ret

Process_Encrypt endp
;-------------------- Encryption -------------------------------
;----------------------------------------------------------------


;-------------------- Decryption -------------------------------
;----------------------------------------------------------------
Process_Decrypt proc
    ; get filename from user. 
    mov edx, offset decrypt_filename
    call WriteString
    mov edx, offset filename
    mov ecx, BUFFER_MAX
    call ReadString

    ; get the key from user. 
    mov edx, offset user_key
    call WriteString
    call ReadDec
    mov KEY, al

    ; open file that user picked. 
    INVOKE CreateFile,
        ADDR filename,
        GENERIC_READ,
        DO_NOT_SHARE,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        0
    mov filehandle, eax
    call WriteWindowsMsg

    ; read the encrypted message to user. 
    INVOKE ReadFile,
        filehandle,
        ADDR buffer,
        BUFFER_MAX,
        ADDR bytesRead,
        0

    ; Have the decrypt message for the user. 
    mov bufferSize, bytesRead
    call xorText

    ; handle & console
    INVOKE GetStdHandle, STD_OUTPUT_HANDLE
    mov consoleHandle, eax

    ; display decrypted message
    INVOKE WriteConsole,
        consoleHandle,
        ADDR buffer,
        bytesRead,
        ADDR bytesWritten,
        0

    ; close the file
    mov eax, filehandle
    call CloseFile
    ret
Process_Decrypt endp
;-------------------- Decryption -------------------------------
;----------------------------------------------------------------


;-------------------- xorText -----------------------------------
;----------------------------------------------------------------
xorText proc
    ; save 
    push esi 
    push ecx 

    ; users character number 
    mov ecx, bufferSize
    mov esi, 0 ; first character 

XorChar:
    ; XOR character with the users key. 
    mov al, KEY
    xor buffer[esi], al
    inc esi
    loop XorChar

    ;restore 
    pop ecx
    pop esi
    ret 
xorText endp
;-------------------- xorText -----------------------------------
;----------------------------------------------------------------


;-------------------- Quit Program -----------------------------
;----------------------------------------------------------------
Process_Quit proc
; exits the program

    mov edx, offset quit_msg
    call WriteString

    invoke ExitProcess, 0
Process_Quit endp
;-------------------- Quit Program -----------------------------
;----------------------------------------------------------------
