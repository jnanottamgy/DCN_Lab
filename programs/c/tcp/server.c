#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    char name[100] = "", buf[1000] = "File not found";
    struct sockaddr_in a = {AF_INET, htons(8080)};

    int s = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    bind(s, (struct sockaddr *)&a, sizeof(a));
    listen(s, 1);
    int c = accept(s, NULL, NULL);

    read(c, name, 99);
    FILE *f = fopen(name, "r");
    if (f) {
        int n = fread(buf, 1, 999, f);
        buf[n] = '\0';
        fclose(f);
    }
    write(c, buf, sizeof(buf));
    close(c);
}
