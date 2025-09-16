#include <Windows.h>
#include <stdio.h>
#include <string.h>

#define PIPE_NAME "\\\\.\\pipe\\pipa"

HANDLE NewPipe() {
    HANDLE hPipe = CreateNamedPipeA(
        PIPE_NAME,
        PIPE_ACCESS_INBOUND,
        PIPE_TYPE_BYTE | PIPE_WAIT,
        1,
        256,
        256,
        0,
        NULL
    );
    
    if (hPipe == INVALID_HANDLE_VALUE) {
        printf("CreateNamedPipe failed. Error: %d\n", GetLastError());
        exit(1);
    }
    
    return hPipe;
}

void WaitClientConnectPipe(HANDLE hPipe) {
    if (!ConnectNamedPipe(hPipe, NULL)) {
        printf("ConnectNamedPipe failed. Error: %d\n", GetLastError());
        CloseHandle(hPipe);
        exit(1);
    }
}

int main() {
    HANDLE hPipe;
    char buffer[256];
    DWORD bytesRead;
    int running = 1;
    
    printf("Server started. Creating named pipe...\n");
    
	// Создаем именованный пайп
	hPipe = NewPipe();
	
	printf("Waiting for client connection...\n");
	
	// Ждем подключения клиента
	WaitClientConnectPipe(hPipe);
	
	printf("Client connected! Waiting for data...\n");
	
	// Читаем данные из пайпа
	while (1) {
		if (ReadFile(hPipe, buffer, sizeof(buffer) - 1, &bytesRead, NULL)) {
			buffer[bytesRead] = '\0';
			printf("Received: %s\n", buffer);
			
			// Проверяем на команду stop
			if (strcmp(buffer, "stop") == 0) {
				printf("Stop command received. Shutting down...\n");
				running = 0;
				break;
			}
		} else {
			printf("ReadFile failed or client disconnected. Error: %d\n", GetLastError());
			break;
		}
	}
	
	// Закрываем пайп
	DisconnectNamedPipe(hPipe);
	CloseHandle(hPipe);
    
    printf("Server stopped.\n");
    return 0;
}