#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "ioctl_struct_dev"
#define MAJOR_NUM 231

#define IOCTL_SET_CONFIG _IOW(MAJOR_NUM, 1, struct config)
#define IOCTL_GET_CONFIG _IOR(MAJOR_NUM, 2, struct config)

struct config {
    int mode;
    int threshold;
};

static struct config current_config = {0, 0};

static long device_ioctl(struct file *file, unsigned int cmd, unsigned long arg) {
    struct config temp;

    switch (cmd) {
        case IOCTL_SET_CONFIG:
            if (copy_from_user(&temp, (struct config __user *)arg, sizeof(struct config)))
                return -EFAULT;
            current_config = temp;
            printk(KERN_INFO "IOCTL: set config mode=%d threshold=%d\n", temp.mode, temp.threshold);
            break;

        case IOCTL_GET_CONFIG:
            if (copy_to_user((struct config __user *)arg, &current_config, sizeof(struct config)))
                return -EFAULT;
            printk(KERN_INFO "IOCTL: get config mode=%d threshold=%d\n", current_config.mode, current_config.threshold);
            break;

        default:
            return -EINVAL;
    }

    return 0;
}

static int device_open(struct inode *inode, struct file *file) {
    return 0;
}

static int device_release(struct inode *inode, struct file *file) {
    return 0;
}

static struct file_operations fops = {
    .open = device_open,
    .release = device_release,
    .unlocked_ioctl = device_ioctl
};

static int __init ioctl_struct_init(void) {
    int ret = register_chrdev(MAJOR_NUM, DEVICE_NAME, &fops);
    if (ret < 0) {
        printk(KERN_ALERT "Impossibile registrare il dispositivo\n");
        return ret;
    }
    printk(KERN_INFO "Driver IOCTL con struttura caricato\n");
    return 0;
}

static void __exit ioctl_struct_exit(void) {
    unregister_chrdev(MAJOR_NUM, DEVICE_NAME);
    printk(KERN_INFO "Driver IOCTL con struttura rimosso\n");
}

module_init(ioctl_struct_init);
module_exit(ioctl_struct_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Franco Diaspro");
MODULE_DESCRIPTION("Driver con IOCTL e struttura complessa");

