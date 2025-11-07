#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define DEVICE "/dev/ioctl_struct_dev"
#define MAJOR_NUM 231

#define IOCTL_SET_CONFIG _IOW(MAJOR_NUM, 1, struct config)
#define IOCTL_GET_CONFIG _IOR(MAJOR_NUM, 2, struct config)

struct config {
    int mode;
    int threshold;
};

int main() {
    int fd;
    struct config cfg;

    fd = open(DEVICE, O_RDWR);
    if (fd < 0) {
        perror("Errore apertura dispositivo");
        return 1;
    }

    cfg.mode = 3;
    cfg.threshold = 75;

    ioctl(fd, IOCTL_SET_CONFIG, &cfg);

    cfg.mode = 0;
    cfg.threshold = 0;

    ioctl(fd, IOCTL_GET_CONFIG, &cfg);
    printf("Configurazione letta: mode=%d, threshold=%d\n", cfg.mode, cfg.threshold);

    close(fd);
    return 0;
}

