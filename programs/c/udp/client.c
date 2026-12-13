#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    char name[100], buf[1000];
    struct sockaddr_in a = {AF_INET, htons(8080)};

    int s = socket(AF_INET, SOCK_DGRAM, 0);

    printf("Enter file name: ");
    scanf("%99s", name);
    sendto(s, name, strlen(name), 0, (struct sockaddr *)&a, sizeof(a));

    recvfrom(s, buf, sizeof(buf), 0, NULL, NULL);
    printf("%s\n", buf);
    close(s);
}
