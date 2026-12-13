#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    char name[100] = "", buf[1000] = "File not found";
    struct sockaddr_in a = {AF_INET, htons(8080)}, c;
    socklen_t len = sizeof(c);

    int s = socket(AF_INET, SOCK_DGRAM, 0);
    bind(s, (struct sockaddr *)&a, sizeof(a));

    recvfrom(s, name, 99, 0, (struct sockaddr *)&c, &len);
    printf("Received from client: %s\n", name);   // ADDED: shows the data received
    FILE *f = fopen(name, "r");
    if (f) {
        int n = fread(buf, 1, 999, f);
        buf[n] = '\0';
        fclose(f);
    }
    sendto(s, buf, strlen(buf) + 1, 0, (struct sockaddr *)&c, len);
    close(s);
}
