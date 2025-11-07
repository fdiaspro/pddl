#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define DEVICE "/dev/fakekbd"

int main() {
    int fd;
    char buffer[100];
    ssize_t bytes_read;

    fd = open(DEVICE, O_RDONLY);
    if (fd < 0) {
        perror("Errore nell'apertura del dispositivo");
        return 1;
    }

    bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("Errore nella lettura");
        close(fd);
        return 1;
    }

    buffer[bytes_read] = '\0';  // Terminazione stringa
    printf("Messaggio letto da %s: %s\n", DEVICE, buffer);

    close(fd);
    return 0;
}
