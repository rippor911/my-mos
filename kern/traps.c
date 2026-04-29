#include <env.h>
#include <pmap.h>
#include <printk.h>
#include <trap.h>

extern void handle_int(void);
extern void handle_tlb(void);
extern void handle_sys(void);
extern void handle_mod(void);
extern void handle_reserved(void);
// 声明 handle 函数
extern void handle_bp(void);

// exception_handlers 请按以下代码实现
void (*exception_handlers[32])(void) = {
    [0 ... 31] = handle_reserved,
    [0] = handle_int,
    [2 ... 3] = handle_tlb,
    [9] = handle_bp,
#if !defined(LAB) || LAB >= 4
    [1] = handle_mod,
    [8] = handle_sys,
#endif
};

u_long *va2instrAddr(unsigned long va) {
   /* 1. 查询 curenv 的页表获取虚拟地址对应页表项; */
   /* 2. 通过页表项和虚拟地址得到物理地址; */
   /* 3. 将该物理地址转化为 kseg0 区间中虚拟地址; */
   /* 可能会使用到的函数和宏：page_lookup, PTE_ADDR, KADDR */
   struct Page *pp = page_lookup(curenv->env_pgdir, va, NULL);
   return page2kva(pp) + (va & (PAGE_SIZE - 1));
}

void do_bp(struct Trapframe *tf) {
    /* 1. 获取 break 指令及其 code */
    /* 2. 分类处理异常 */
    u_long epc = tf->cp0_epc;
    u_long a0 = tf->regs[4];
    u_long *inst = va2instrAddr(epc);
    u_long *next_inst = va2instrAddr(epc + 4);
    int code = ((*inst) >> 6) & 0xfffff;

    switch (code) {
    case 0x0:
       // 处理用户断点
       printk("Break skip!\n");
       break;
    case 0x6:
       // 处理索引越界
       short imm = ((short)(*next_inst)) & 0xffff;
       short index = imm >> 2;
       short new_imm = imm;
       
       if (index < 0) {
           new_imm = 0;
       } else if (index >= a0) {
           new_imm = (short)((a0 - 1) << 2);
       }
       
       *next_inst = (*next_inst & (~0xffff)) | (new_imm & 0xffff);
       
       printk("Out of bounds handled, new imm is : %04x!\n", new_imm);	// new_imm为替换后的立即数
       break;
    case 0x7:
       // 处理除数为零
       u_long rt = ((*next_inst & 0x001f0000) >> 16);
       u_long div_num = tf->regs[rt];
       if (div_num == 0) {
           tf->regs[rt] = 2;
       }
       printk("Divide by zero handled!\n");
       break;
    }
    tf->cp0_epc = epc + 4;
    return;
}

/* Overview:
 *   The fallback handler when an unknown exception code is encountered.
 *   'genex.S' wraps this function in 'handle_reserved'.
 */
void do_reserved(struct Trapframe *tf) {
	print_tf(tf);
	panic("Unknown ExcCode %2d", (tf->cp0_cause >> 2) & 0x1f);
}
