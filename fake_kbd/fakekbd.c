#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "fakekbd"
#define BUF_LEN 80

static int major;
static char msg[BUF_LEN] = "Simulazione tastiera\n";
static int msg_len;

static int device_open(struct inode *inode, struct file *file) {
    msg_len = strlen(msg);
    printk(KERN_INFO "fakekbd: dispositivo aperto\n");
    return 0;
}

static int device_release(struct inode *inode, struct file *file) {
    printk(KERN_INFO "fakekbd: dispositivo chiuso\n");
    return 0;
}

static ssize_t device_read(struct file *filp, char __user *buffer, size_t length, loff_t *offset) {
    int bytes_read = 0;

    if (*offset >= msg_len)
        return 0;

    while (length && *offset < msg_len) {
        if (put_user(msg[*offset], buffer++))
            return -EFAULT;
        length--;
        (*offset)++;
        bytes_read++;
    }

    printk(KERN_INFO "fakekbd: letto %d byte\n", bytes_read);
    return bytes_read;
}

static struct file_operations fops = {
    .read = device_read,
    .open = device_open,
    .release = device_release
};

static int __init fakekbd_init(void) {
    major = register_chrdev(0, DEVICE_NAME, &fops);
    if (major < 0) {
        printk(KERN_ALERT "fakekbd: registrazione fallita\n");
        return major;
    }
    printk(KERN_INFO "fakekbd: driver caricato con major %d\n", major);
    return 0;
}

static void __exit fakekbd_exit(void) {
    unregister_chrdev(major, DEVICE_NAME);
    printk(KERN_INFO "fakekbd: driver rimosso\n");
}

module_init(fakekbd_init);
module_exit(fakekbd_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Franco Diaspro");
MODULE_DESCRIPTION("Driver simulato per tastiera");
