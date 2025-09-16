#include <Windows.h>
#include <stdio.h>
#include <string.h>

#define PIPE_NAME "\\\\.\\pipe\\pipa"

HANDLE ConnectPipe() {
    // Подключаемся к пайпу
    HANDLE hPipe = CreateFileA(
        PIPE_NAME,
        GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );
    
    if (hPipe == INVALID_HANDLE_VALUE) {
        printf("CreateFile failed. Error: %d\n", GetLastError());
        exit(1);
    }
    
    return hPipe;
}

int main() {
    HANDLE hPipe;
    DWORD bytesWritten;
    char message[256];
    
    printf("Connecting to pipe...\n");
    
    // Подключаемся к пайпу
    hPipe = ConnectPipe();
    
    printf("Connected! Type messages to send (type 'stop' to exit):\n");
    
    // Отправляем сообщения пока не введено "stop"
    while (1) {
        printf("Enter message: ");
        fgets(message, sizeof(message), stdin);
        
        // Убираем символ новой строки
        message[strcspn(message, "\n")] = '\0';
        
        // Пишем данные в пайп
        if (!WriteFile(hPipe, message, strlen(message), &bytesWritten, NULL)) {
            printf("WriteFile failed. Error: %d\n", GetLastError());
            break;
        } else {
            printf("Sent: %s (%d bytes)\n", message, bytesWritten);
        }
        
        // Проверяем на команду stop
        if (strcmp(message, "stop") == 0) {
            printf("Stop command sent. Exiting...\n");
            break;
        }
    }
    
    CloseHandle(hPipe);
    printf("Client stopped.\n");
    return 0;
}