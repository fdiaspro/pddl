#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/interrupt.h>
#include <linux/init.h>

#define TEST_IRQ 1  // Usa un IRQ libero per test

static int dev_id = 1234;  // Identificatore fittizio

static irqreturn_t keyboard_irq_handler(int irq, void *dev) {
    printk(KERN_INFO "keyboard_irq_handler: Interrupt ricevuto su IRQ %d\n", irq);
    return IRQ_HANDLED;
}

static int __init keyboard_driver_init(void) {
    int result;

    result = request_irq(TEST_IRQ, keyboard_irq_handler,
                         IRQF_SHARED, "keyboard_irq_handler", &dev_id);

    if (result) {
        printk(KERN_ERR "keyboard_irq_handler: Errore nella richiesta IRQ %d\n", TEST_IRQ);
        return result;
    }

    printk(KERN_INFO "keyboard_irq_handler: Driver caricato, IRQ %d registrato\n", TEST_IRQ);
    return 0;
}

static void __exit keyboard_driver_exit(void) {
    free_irq(TEST_IRQ, &dev_id);
    printk(KERN_INFO "keyboard_irq_handler: Driver rimosso\n");
}

module_init(keyboard_driver_init);
module_exit(keyboard_driver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Franco Diaspro");
MODULE_DESCRIPTION("Driver tastiera simulato con gestione interrupt su IRQ libero");
