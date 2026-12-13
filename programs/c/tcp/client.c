#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    char name[100], buf[1000];
    struct sockaddr_in a = {AF_INET, htons(8080)};

    int s = socket(AF_INET, SOCK_STREAM, 0);
    connect(s, (struct sockaddr *)&a, sizeof(a));

    printf("Enter file name: ");
    scanf("%99s", name);
    write(s, name, strlen(name));

    recv(s, buf, sizeof(buf), MSG_WAITALL);
    printf("%s\n", buf);
    close(s);
}
