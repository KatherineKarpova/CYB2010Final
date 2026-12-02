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
    mov key, eax

    ; prepare values for xorText
    mov ebx, offset buffer
    mov ecx, bufferSize
    mov eax, key

    ; encrypt the message
    call xorText

    ; ask and then get the users filename
    mov edx, offset users_filename
    call WriteString
    mov edx, offset filename
    mov ecx, BUFFER_MAX
    call ReadString

    ; create the users file
    INVOKE CreateFile,
        ADDR filename,
        GENERIC_WRITE,
        DO_NOT_SHARE,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        0

    mov filehandle, eax

    ; write encrypted message
    mov ecx, bufferSize

    INVOKE WriteFile,
        filehandle,
        ADDR buffer,
        ecx,
        ADDR bytesWritten,
        0

    ; close file
    mov eax, filehandle
    call CloseFile
    ret
Process_Encrypt endp
;----------------------------------------------------------------

;-------------------- Decryption -------------------------------
;----------------------------------------------------------------
Process_Decrypt proc
    ; get filename from user
    mov edx, offset decrypt_filename
    call WriteString
    mov edx, offset filename
    mov ecx, BUFFER_MAX
    call ReadString

    ; get the key from the user
    mov edx, offset user_key
    call WriteString
    call ReadDec
    mov key, eax

    ; open file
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

    ; read encrypted message
    INVOKE ReadFile,
        filehandle,
        ADDR buffer,
        BUFFER_MAX,
        ADDR bytesRead,
        0

    ; store number of characters read
    mov eax, bytesRead
    mov bufferSize, eax

    ; prepare values for xorText
    mov ebx, offset buffer
    mov ecx, bufferSize
    mov eax, key

    ; decrypt the message
    call xorText

    ; get console handle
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
;----------------------------------------------------------------
