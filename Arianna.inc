; Arianna Pena Acosta
; Course: CYB2010
; 12/07/2026

.data

;-------------------- Encryption/Decryption Output -----------------
;-------------------------------------------------------------------
; Encryption and decryption messages
users_encryption BYTE "Enter a message to encrypt: ",0
user_key BYTE "Enter a key: ",0
show_encryption BYTE "Encrypted message: ",0
show_decryption BYTE "Decrypted message: ",0

; Key input buffer
keyBuffer BYTE 20 DUP(?)

; New line
newLine BYTE 0dh,0ah,0
;-------------------------------------------------------------------

;-------------------- Pop Up Message -------------------------------
;-------------------------------------------------------------------
; A pop up messages to the user.
successTitle BYTE "Successful!",0
encrypt_popup BYTE "Encrypted message was saved.",0
decrypt_popup BYTE "Message was decrypted.",0
;-------------------------------------------------------------------

.code

;-------------------- Encryption -------------------------------
;----------------------------------------------------------------

Process_Encrypt proc
    ; ask and then get the users message.
    INVOKE WriteConsole,
        consoleHandle,
        ADDR users_encryption,
        (LENGTHOF users_encryption)-1,
        ADDR bytesWritten,
        0

    ; read message for the user...
    INVOKE ReadConsole,
        stdInHandle,
        ADDR buffer,
        BUFFER_MAX,
        ADDR inputRead,
        0

    ; ensures encrypted messages only uses the actual message!
    mov eax, inputRead
    sub eax, 2
    mov bufferSize, eax

    ; ask and then get the users key.
    INVOKE WriteConsole,
        consoleHandle,
        ADDR user_key,
        (LENGTHOF user_key)-1,
        ADDR bytesWritten,
        0

    ; read key from user
    INVOKE ReadConsole,
        stdInHandle,
        ADDR keyBuffer,
        20,
        ADDR inputRead,
        0

    ; convert key from text to number
    mov ecx, inputRead
    sub ecx, 2
    mov esi, 0
    mov eax, 0

ConvertEncryptKey:
    cmp esi, ecx
    jge EncryptKeyDone

    movzx edx, BYTE PTR keyBuffer[esi]
    sub edx, '0'
    imul eax, 10
    add eax, edx

    inc esi
    jmp ConvertEncryptKey

EncryptKeyDone:
    mov key, eax

    ; have the values for Kats xorText.
    mov ebx, OFFSET buffer ; calls kat xorText
    mov ecx, bufferSize
    mov eax, key
    call xorText

    ; shows the user their encrypted message
    INVOKE WriteConsole,
        consoleHandle,
        ADDR show_encryption,
        (LENGTHOF show_encryption)-1,
        ADDR bytesWritten,
        0

    ; shows the user their encrypted message
    INVOKE WriteConsole,
        consoleHandle,
        ADDR buffer,
        bufferSize,
        ADDR bytesWritten,
        0

    INVOKE WriteConsole,
        consoleHandle,
        ADDR newLine,
        2,
        ADDR bytesWritten,
        0

    ; ask the user for thier filename using Kat's procedure.
    call getReadFilename

    ; create the users file once file name is enterd.
    INVOKE CreateFile,
        ADDR filename,
        GENERIC_WRITE,
        DO_NOT_SHARE,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        0

    cmp eax, -1
    je EncryptFailed

    ; write the encrypted message to the user.
    mov filehandle, eax
    INVOKE WriteFile,
        filehandle,
        ADDR buffer,
        bufferSize,
        ADDR bytesWritten,
        0

    ; close file...
    INVOKE CloseHandle, filehandle

    ; The pop up
    INVOKE MessageBox,
        NULL,
        ADDR encrypt_popup,
        ADDR successTitle,
        MB_OK

    ret

EncryptFailed:
    ; the error popup using Kat exit messages in her .inc
    INVOKE MessageBox,
        NULL,
        ADDR failedMsg,
        ADDR failedTitle,
        MB_OK
    ret
Process_Encrypt endp
;----------------------------------------------------------------

;-------------------- Decryption -------------------------------
;----------------------------------------------------------------
Process_Decrypt proc

    ; have the filename using Kat procedure.
    ; get filename from user.
    call getReadFilename

    ; get the key from the user.
    INVOKE WriteConsole,
        consoleHandle,
        ADDR user_key,
        (LENGTHOF user_key)-1,
        ADDR bytesWritten,
        0

    ; read key from user
    INVOKE ReadConsole,
        stdInHandle,
        ADDR keyBuffer,
        20,
        ADDR inputRead,
        0

    ; convert key from text to number
    mov ecx, inputRead
    sub ecx, 2
    mov esi, 0
    mov eax, 0

ConvertDecryptKey:
    cmp esi, ecx
    jge DecryptKeyDone

    movzx edx, BYTE PTR keyBuffer[esi]
    sub edx, '0'
    imul eax, 10
    add eax, edx

    inc esi
    jmp ConvertDecryptKey

DecryptKeyDone:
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

    cmp eax, -1
    je Decrypt_Error
    mov filehandle, eax

    ; read encrypted message to the user.
    INVOKE ReadFile,
        filehandle,
        ADDR buffer,
        BUFFER_MAX,
        ADDR bytesRead,
        0

    mov eax, bytesRead
    mov bufferSize, eax

    ; decrypt the messahe to user using Kat procedure.
    mov ebx, OFFSET buffer
    mov ecx, bufferSize
    mov eax, key

    ; decrypting the message to the user.
    call xorText

    ; show the user their decrypted message.
    INVOKE WriteConsole,
        consoleHandle,
        ADDR show_decryption,
        (LENGTHOF show_decryption)-1,
        ADDR bytesWritten,
        0

    ; display decrypted message to user.
    INVOKE WriteConsole,
        consoleHandle,
        ADDR buffer,
        bufferSize,
        ADDR bytesWritten,
        0

    INVOKE WriteConsole,
        consoleHandle,
        ADDR newLine,
        2,
        ADDR bytesWritten,
        0

    ; close the file...
    INVOKE CloseHandle, filehandle

    ; pop up worked for the user.
    INVOKE MessageBox,
        NULL,
        ADDR decrypt_popup,
        ADDR successTitle,
        MB_OK
    ret

; Kat's faile message
Decrypt_Error:
    ; Error pop up
    INVOKE MessageBox, ;using kats message
        NULL,
        ADDR failedMsg,
        ADDR failedTitle,
        MB_OK
    ret
Process_Decrypt endp
;----------------------------------------------------------------
