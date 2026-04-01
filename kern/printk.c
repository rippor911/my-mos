#include <print.h>
#include <printk.h>
#include <trap.h>

/* Lab 1 Key Code "outputk" */
void outputk(void *data, const char *buf, size_t len) {
	for (int i = 0; i < len; i++) {
		printcharc(buf[i]);
	}
}
/* End of Key Code "outputk" */

/* Lab 1 Key Code "printk" */
void printk(const char *fmt, ...) {
	va_list ap;
	va_start(ap, fmt);
	vprintfmt(outputk, NULL, fmt, ap);
	va_end(ap);
}
/* End of Key Code "printk" */

void print_tf(struct Trapframe *tf) {
	for (int i = 0; i < sizeof(tf->regs) / sizeof(tf->regs[0]); i++) {
		printk("$%2d = %08x\n", i, tf->regs[i]);
	}
	printk("HI  = %08x\n", tf->hi);
	printk("LO  = %08x\n\n", tf->lo);
	printk("CP0.SR    = %08x\n", tf->cp0_status);
	printk("CP0.BadV  = %08x\n", tf->cp0_badvaddr);
	printk("CP0.Cause = %08x\n", tf->cp0_cause);
	printk("CP0.EPC   = %08x\n", tf->cp0_epc);
}

// kern/printk.c
// 帮助函数，用于从控制台获取长度为 len 的字符，并写入 buf 中。
void inputk(void *data, char *buf, size_t len) {
    for (int i = 0; i < len; i++) {
        // 1. 轮询等待键盘输入，没有输入就死等
        while ((buf[i] = scancharc()) == '\0') {
        }

        // 2. 统一回车符：将 '\r' 转成 '\n'，方便后续的 vscanfmt 识别空白符
        if (buf[i] == '\r') {
            buf[i] = '\n';
        }

        // 3. 终端回显：读到了什么，就立刻印在屏幕上
        printcharc(buf[i]);
    }
}

int scank(const char *fmt, ...) {
    /* ---------------------------------- */
    /* Lab 1-extra: Your code here. (1/4)      */
    /* 提示：
       1. 仿照 printk 的实现，使用 va_list 处理可变参数。
       2. 调用 vscanfmt（传入刚写好的 inputk 回调函数）。
       3. 本函数的返回值 ret 应为 vscanfmt 的执行结果。
    */
    /* ---------------------------------- */
        va_list ap;
        va_start(ap, fmt);
        int ret = vscanfmt(inputk, NULL, fmt, ap);
        va_end(ap);
	return ret;
}
