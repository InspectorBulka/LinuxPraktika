#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/export.h>

static int device_file_major_number = 0;
static const char device_name[] = "Simple-driver";

static const char g_s_Hello_World_string[] =
    "Hello world from kernel mode!\n";

static const ssize_t g_s_Hello_World_size =
    sizeof(g_s_Hello_World_string);

static ssize_t device_file_read(struct file *file_ptr,
                                char __user *user_buffer,
                                size_t count,
                                loff_t *position)
{
    printk(KERN_NOTICE
           "Simple-driver: Device file is read at offset = %i, "
           "read bytes count = %u\n",
           (int)*position,
           (unsigned int)count);

    /* Если позиция за концом строки — читать нечего */
    if (*position >= g_s_Hello_World_size)
        return 0;

    /* Не читать больше, чем есть */
    if (*position + count > g_s_Hello_World_size)
        count = g_s_Hello_World_size - *position;

    /* Копирование из буфера ядра в буфер пользователя */
    if (copy_to_user(user_buffer,
                     g_s_Hello_World_string + *position,
                     count) != 0)
        return -EFAULT;

    *position += count;
    return count;
}

static struct file_operations simple_driver_fops = {
    .owner = THIS_MODULE,
    .read  = device_file_read,
};

static int register_device(void)
{
    int result = 0;

    printk(KERN_NOTICE "Simple-driver: register_device() is called\n");

    result = register_chrdev(0, device_name, &simple_driver_fops);

    if (result < 0) {
        printk(KERN_WARNING
               "Simple-driver: can't register character device, error code = %i\n",
               result);
        return result;
    }

    device_file_major_number = result;

    printk(KERN_NOTICE
           "Simple-driver: registered character device with major number = %i "
           "and minor numbers 0...255\n",
           device_file_major_number);

    return 0;
}

static void unregister_device(void)
{
    printk(KERN_NOTICE "Simple-driver: unregister_device() is called\n");

    if (device_file_major_number != 0) {
        unregister_chrdev(device_file_major_number, device_name);
    }
}

static int my_init(void)
{
    int result = register_device();

    if (result < 0)
        return result;

    return 0;
}

static void my_exit(void)
{
    unregister_device();
}

module_init(my_init);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Student");
MODULE_DESCRIPTION("Simple character device driver");
