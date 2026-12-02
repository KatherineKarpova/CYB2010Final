.data

;-------------------- Encryption -------------------------------
;----------------------------------------------------------------
; Encrypting the message to the user once they enter the number '1'
users_encryption BYTE "Enter a message to encrypt: ",0
user_key BYTE "Enter a key: ",0
users_filename BYTE "Enter a filename: ",0
;----------------------------------------------------------------

;-------------------- Decryption -------------------------------
;----------------------------------------------------------------
; Decrypting the message to the user once they enter the number '2'
decrypt_filename BYTE "Enter the filename with your 'encrypted' message: ",0
;----------------------------------------------------------------

.code

;-------------------- Encryption -------------------------------
;----------------------------------------------------------------
Process_Encrypt proc
    ; ask and then get the users message. 
    mov edx, offset users_encryption
    call WriteString
    mov edx, offset buffer
    mov ecx, BUFFER_MAX
    call ReadString
    mov bufferSize, eax

    ; ask and then get the users key. 
    mov edx, offset user_key
    call WriteString
    call ReadDec
    mov key, eax

    ; have the values for Kats xorText. 
    mov ebx, offset buffer ; calls kat xorText
    mov ecx, bufferSize ; calls kat xorText
    mov eax, key ; calls kat xorText 
    call xorText

    ; ask and then get the users filename
    mov edx, offset users_filename
    call WriteString
    mov edx, offset filename
    mov ecx, BUFFER_MAX
    call ReadString

    ; create the users file once file name is enterd. 
    INVOKE CreateFile,
        ADDR filename,
        GENERIC_WRITE,
        DO_NOT_SHARE,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        0
    mov filehandle, eax

    ; write the encrypted message to the user. 
    mov ecx, bufferSize

    INVOKE WriteFile,
        filehandle,
        ADDR buffer,
        ecx,
        ADDR bytesWritten,
        0

    ; close the file...
    mov eax, filehandle
    call CloseFile
    ret
Process_Encrypt endp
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

    ; get the key from the user. 
    mov edx, offset user_key
    call WriteString
    call ReadDec
    mov key, eax

    ; open the file...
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

    ; read encrypted message to the user. 
    INVOKE ReadFile,
        filehandle,
        ADDR buffer,
        BUFFER_MAX,
        ADDR bytesRead,
        0

    ; store number of characters read from user. 
    mov eax, bytesRead
    mov bufferSize, eax
    mov ebx, offset buffer
    mov ecx, bufferSize
    mov eax, key

    ; decrypting the message to the user. 
    call xorText

    ; console/handle...
    INVOKE GetStdHandle, STD_OUTPUT_HANDLE
    mov consoleHandle, eax

    ; display decrypted message to user. 
    INVOKE WriteConsole,
        consoleHandle,
        ADDR buffer,
        bytesRead,
        ADDR bytesWritten,
        0

    ; close the file...
    mov eax, filehandle
    call CloseFile
    ret
Process_Decrypt endp
;----------------------------------------------------------------
