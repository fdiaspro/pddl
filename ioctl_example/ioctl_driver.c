#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "ioctl_dev"
#define MAJOR_NUM 230

#define IOCTL_RESET       _IO(MAJOR_NUM, 0)
#define IOCTL_SET_VALUE   _IOW(MAJOR_NUM, 1, int)
#define IOCTL_GET_VALUE   _IOR(MAJOR_NUM, 2, int)

static int value = 0;

static long device_ioctl(struct file *file, unsigned int cmd, unsigned long arg) {
    int temp;

    switch (cmd) {
        case IOCTL_RESET:
            value = 0;
            printk(KERN_INFO "IOCTL: reset\n");
            break;

        case IOCTL_SET_VALUE:
            if (copy_from_user(&temp, (int __user *)arg, sizeof(int)))
                return -EFAULT;
            value = temp;
            printk(KERN_INFO "IOCTL: set value to %d\n", value);
            break;

        case IOCTL_GET_VALUE:
            if (copy_to_user((int __user *)arg, &value, sizeof(int)))
                return -EFAULT;
            printk(KERN_INFO "IOCTL: get value %d\n", value);
            break;

        default:
            return -EINVAL;
    }

    return 0;
}

static int device_open(struct inode *inode, struct file *file) {
    printk(KERN_INFO "IOCTL device opened\n");
    return 0;
}

static int device_release(struct inode *inode, struct file *file) {
    printk(KERN_INFO "IOCTL device closed\n");
    return 0;
}

static struct file_operations fops = {
    .open = device_open,
    .release = device_release,
    .unlocked_ioctl = device_ioctl
};

static int __init ioctl_init(void) {
    int ret = register_chrdev(MAJOR_NUM, DEVICE_NAME, &fops);
    if (ret < 0) {
        printk(KERN_ALERT "Failed to register device\n");
        return ret;
    }
    printk(KERN_INFO "IOCTL driver loaded with major %d\n", MAJOR_NUM);
    return 0;
}

static void __exit ioctl_exit(void) {
    unregister_chrdev(MAJOR_NUM, DEVICE_NAME);
    printk(KERN_INFO "IOCTL driver unloaded\n");
}

module_init(ioctl_init);
module_exit(ioctl_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Franco Diaspro");
MODULE_DESCRIPTION("Driver con IOCTL");
