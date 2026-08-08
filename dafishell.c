#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <windows.h>

//Gets the last error code and inserts the corresponding error into message using FormatMessage() and prints.
void printLastError(void) {
    DWORD error = GetLastError();
    char message[256];

    FormatMessage(
        FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        error,
        0,
        message,
        sizeof(message),
        NULL
    );

    printf("Error: %s", message);
}
//Gets the name of a folder, recreates the full path and deletes all files and subdirectories with recursion.
void deleteFolder(char *b){
    char path[MAX_PATH];
    GetCurrentDirectory(MAX_PATH, path);
    if((strlen(path) + strlen(b))> MAX_PATH) {
        printf("Error: Path too long!");
    } else{
        char result[MAX_PATH + strlen(b)];
        snprintf(result, sizeof(result), "%s\\%s", path, b);
        if(!SetCurrentDirectory(result)) printLastError();
        else{
            WIN32_FIND_DATA FindFileData;
            HANDLE hFind = FindFirstFileA("*", &FindFileData);
            while (FindNextFileA(hFind, &FindFileData) != 0) {
                if (strcmp(FindFileData.cFileName, ".") != 0 && strcmp(FindFileData.cFileName, "..") != 0){
                    if(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) deleteFolder(FindFileData.cFileName);
                    else {
                        if(!DeleteFile(FindFileData.cFileName)) printLastError();
                    }
                }
            }
            FindClose(hFind);
            if(!SetCurrentDirectory(path)) printLastError();
            if(!RemoveDirectory(b)) printLastError();
        }
    }
}
//Main loop
int main(){
    printf("Dafi Shell\n");
    while(true){
        char input[MAX_PATH];
        char loc[MAX_PATH];
        GetCurrentDirectory(MAX_PATH, loc);
        printf("\n%s> ", loc);
        if(fgets(input, sizeof(input), stdin)!= NULL){
            input[strcspn(input, "\n")] = '\0';
            char commandLine[MAX_PATH];
            strcpy(commandLine, input);
            char *token = strtok(input, " ");
            if (token != NULL){
                if(!strcmp(token, "exit")) return 1;
                else if(!strcmp(token, "pwd")) printf("%s", loc);
                else if(!strcmp(token, "bark")) {
                    token = strtok(NULL, " "); 
                    while(token) {
                        printf("%s ", token);
                        token = strtok(NULL, " ");
                    }
                }
                else if(!strcmp(token, "cd")){
                    token = strtok(NULL, " "); 
                    if (token == NULL) {
                        printf("Usage: cd <directory>\n");
                    }
                    else if (!SetCurrentDirectory(token)) {
                        printLastError();
                    }
                }
                else if(!strcmp(token, "cat")){
                    token = strtok(NULL, " "); 
                    HANDLE h = CreateFileA(
                        token,
                        GENERIC_READ,
                        0,
                        NULL,
                        OPEN_EXISTING, 
                        FILE_ATTRIBUTE_NORMAL,
                        NULL
                    );
                    if (token == NULL) {
                        printf("Usage: cat <file>\n");
                    }
                    else if (h == INVALID_HANDLE_VALUE) {
                        printLastError();
                    }
                    else{
                        char buffer[1024];
                        DWORD bytesRead = 0;
                        while(ReadFile(h, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0){
                            buffer[bytesRead] = '\0';
                            printf("%s", buffer);
                        }
                    }
                    CloseHandle(h);
                }
                else if(!strcmp(token, "ls")){
                    token = strtok(NULL, " "); 
                    if (token == NULL) {
                        WIN32_FIND_DATA FindFileData;
                        HANDLE hFind = FindFirstFileA("*", &FindFileData);
                        while (FindNextFileA(hFind, &FindFileData) != 0) {
                            if (!(FindFileData.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN)) printf("%s \n", FindFileData.cFileName);
						}
                        FindClose(hFind);
                    }
                    else if (!strcmp(token, "-a")) {
                        WIN32_FIND_DATA FindFileData;
                        HANDLE hFind = FindFirstFileA("*", &FindFileData);
                        while (FindNextFileA(hFind, &FindFileData) != 0) {
							printf("%s \n", FindFileData.cFileName);
						}
                        FindClose(hFind);
                    }
                }
                else if(!strcmp(token, "touch")){
                    token = strtok(NULL, " "); 
                    if (token == NULL) {
                        printf("Usage: touch <filename>\n");
                    }
                    else{
                        HANDLE h = CreateFileA(
                            token,
                            GENERIC_READ | GENERIC_WRITE,
                            0,
                            NULL,
                            CREATE_NEW, 
                            FILE_ATTRIBUTE_NORMAL,
                            NULL
                        );
                        if (h == INVALID_HANDLE_VALUE) {
                            printLastError();
                        }
                        CloseHandle(h);
                    }
                }
                else if(!strcmp(token, "rm")){
                    token = strtok(NULL, " "); 
                    if (token == NULL) {
                        printf("Usage: rm <filename>\n");
                    }
                    else{
                        BOOL d = DeleteFile(token);
                        if (!d) {
                            printLastError();
                        }
                    }
                }
                else if(!strcmp(token, "cp")){
                    token = strtok(NULL, " ");
                    char *org = token;
                    token = strtok(NULL, " "); 
                    char *new = token;
                    if (org == NULL || new == NULL) {
                        printf("Usage: cp <filename> <new filename>\n");
                    }
                    else{
                        BOOL c = CopyFile(org, new, true);
                        if (!c) {
                            printLastError();
                        }
                    }
                }
                else if(!strcmp(token, "move")||!strcmp(token, "mv")){
                    token = strtok(NULL, " ");
                    char *org = token;
                    token = strtok(NULL, " "); 
                    char *new = token;
                    if (org == NULL || new == NULL) {
                        printf("Usage: move <filename> <new destination + filename>\n");
                    }
                    else{
                        BOOL m = MoveFile(org, new);
                        if (!m) {
                            printLastError();
                        }
                    }
                }
                else if(!strcmp(token, "mkdir")){
                    token = strtok(NULL, " "); 
                    char *a = token;
                    token = strtok(NULL, " ");
                    char *b = token;
                    if (a == NULL) {
                        printf("Usage: mkdir <flag(optional)> <filename>\n");
                    }
                    else if(b == NULL){
                        BOOL mk = CreateDirectory(a, NULL);
                        if (!mk) {
                            printLastError();
                        }
                    } else if(!strcmp(a, "-f")){
                        BOOL mkf = CreateDirectory(b, NULL);
                    } else if(!strcmp(a, "-p")){
                        char temp[MAX_PATH];
                        strncpy(temp, b, MAX_PATH);
                        temp[MAX_PATH -1] = '\0';

                        for (char *p = temp + 1; *p; p++)
                        {
                            if (*p == '\\' || *p == '/')
                            {
                                char old = *p;
                                *p = '\0';

                                CreateDirectoryA(temp, NULL);

                                *p = old;
                            }
                        }

                        CreateDirectoryA(temp, NULL);
                    }
                }
                else if(!strcmp(token, "rmdir")){
                    token = strtok(NULL, " "); 
                    char *a = token;
                    token = strtok(NULL, " ");
                    char *b = token;
                    if (a == NULL) {
                        printf("Usage: rmdir <flag(optional)> <filename>\n");
                    }
                    else if(b == NULL){
                        BOOL rm = RemoveDirectory(a);
                        if (!rm) {
                            printLastError();
                        }
                    } else if(!strcmp(a, "-f")){
                        if (!RemoveDirectoryA(b)){
                            if (GetLastError() == ERROR_DIR_NOT_EMPTY) deleteFolder(b);
                            else printLastError();
                        }
                    }
                }
                
                else{
                    STARTUPINFOA si = {0};
                    PROCESS_INFORMATION pi = {0};

                    si.cb = sizeof(si);
                    BOOL ok = CreateProcessA(
                      NULL,
                      commandLine,
                      NULL,
                      NULL,
                      false,
                      0,
                      NULL,
                      loc,
                      &si,
                      &pi
                    );
                    if(!ok) printLastError();
                    else{
                        WaitForSingleObject(pi.hProcess, INFINITE);

                        CloseHandle(pi.hThread);
                        CloseHandle(pi.hProcess);
                    }
                }
            }
        }
    }
}




