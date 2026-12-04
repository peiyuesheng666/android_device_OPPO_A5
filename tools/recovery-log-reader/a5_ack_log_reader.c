// SPDX-License-Identifier: GPL-2.0-only
/* Temporary read-only copy of the ACK 1 MiB ramoops area from A5 Recovery.
 * The existing 4.19 Recovery does not reserve this RAM. Data may already have
 * been overwritten; the raw snapshot must never be treated as guaranteed.
 * No arbitrary address parameter, write operation or partition access exists.
 */
#include <linux/fs.h>
#include <linux/io.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/vmalloc.h>

#define A5_ACK_LOG_ADDRESS 0x93f00000
#define A5_ACK_LOG_BYTES 0x100000
static void *snapshot;

static ssize_t a5_read(struct file *file, char __user *buf, size_t size, loff_t *off)
{
	return simple_read_from_buffer(buf, size, off, snapshot, A5_ACK_LOG_BYTES);
}

static const struct file_operations a5_fops = {
	.owner = THIS_MODULE,
	.read = a5_read,
	.llseek = default_llseek,
};

static struct miscdevice a5_misc = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "a5_ack_log_snapshot",
	.fops = &a5_fops,
	.mode = 0400,
};

static int __init a5_init(void)
{
	void *mapping;
	int ret;

	snapshot = vzalloc(A5_ACK_LOG_BYTES);
	if (!snapshot)
		return -ENOMEM;
	mapping = memremap(A5_ACK_LOG_ADDRESS, A5_ACK_LOG_BYTES, MEMREMAP_WB);
	if (!mapping) {
		vfree(snapshot);
		return -ENOMEM;
	}
	memcpy(snapshot, mapping, A5_ACK_LOG_BYTES);
	memunmap(mapping);
	ret = misc_register(&a5_misc);
	if (ret)
		vfree(snapshot);
	return ret;
}

static void __exit a5_exit(void)
{
	misc_deregister(&a5_misc);
	vfree(snapshot);
}
module_init(a5_init);
module_exit(a5_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("A5 ACK ramoops read-only snapshot for the preserved Recovery");
