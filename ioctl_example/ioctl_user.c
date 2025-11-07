#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define DEVICE "/dev/ioctl_dev"
#define MAJOR_NUM 230

#define IOCTL_RESET       _IO(MAJOR_NUM, 0)
#define IOCTL_SET_VALUE   _IOW(MAJOR_NUM, 1, int)
#define IOCTL_GET_VALUE   _IOR(MAJOR_NUM, 2, int)

int main() {
    int fd, val;

    fd = open(DEVICE, O_RDWR);
    if (fd < 0) {
        perror("Errore apertura dispositivo");
        return 1;
    }

    ioctl(fd, IOCTL_RESET);

    val = 22;
    ioctl(fd, IOCTL_SET_VALUE, &val);

    val = 0;
    ioctl(fd, IOCTL_GET_VALUE, &val);
    printf("Valore letto dal driver: %d\n", val);

    close(fd);
    return 0;
}

