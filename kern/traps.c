#include <env.h>
#include <pmap.h>
#include <printk.h>
#include <trap.h>

extern void handle_int(void);
extern void handle_tlb(void);
extern void handle_sys(void);
extern void handle_mod(void);
extern void handle_reserved(void);
extern void handle_adel(void);
extern void handle_ades(void);

void (*exception_handlers[32])(void) = {
    [0 ... 31] = handle_reserved,
    [0] = handle_int,
    [2 ... 3] = handle_tlb,
    [4] = handle_adel,
    [5] = handle_ades,
#if !defined(LAB) || LAB >= 4
    [1] = handle_mod,
    [8] = handle_sys,
#endif
};

/* Overview:
 *   The fallback handler when an unknown exception code is encountered.
 *   'genex.S' wraps this function in 'handle_reserved'.
 */
void do_reserved(struct Trapframe *tf) {
	print_tf(tf);
	panic("Unknown ExcCode %2d", (tf->cp0_cause >> 2) & 0x1f);
}

void do_adel(struct Trapframe *tf) {
	u_long epc = tf->cp0_epc;
        u_long badvaddr = tf->cp0_badvaddr;

	struct Page *pp = page_lookup(curenv->env_pgdir, epc, NULL);
	u_long va = page2kva(pp) + (epc & (PAGE_SIZE - 1));	
	u_long *inst = (u_long*) va;
	u_long old_inst = *inst;
	u_long old_addr = old_inst & 0xffff;
	u_long new_addr = old_addr - (badvaddr & 0x3);
	u_long new_inst = ((old_inst >> 16) << 16) | (new_addr & 0xffff);
	*inst = new_inst;	

	printk("AdEL handled, new imm is : %04x\n", new_inst & 0xffff);	
}

void do_ades(struct Trapframe *tf) {
        u_long epc = tf->cp0_epc;
        u_long badvaddr = tf->cp0_badvaddr;

        struct Page *pp = page_lookup(curenv->env_pgdir, epc, NULL);
        u_long va = page2kva(pp) + (epc & (PAGE_SIZE - 1));
        u_long *inst = (u_long*) va;
        u_long old_inst = *inst;
        u_long old_addr = old_inst & 0xffff;
        u_long new_addr = old_addr - (badvaddr & 0x3);
        u_long new_inst = ((old_inst >> 16) << 16) | (new_addr & 0xffff);
        *inst = new_inst;	
	
	printk("AdES handled, new imm is : %04x\n", new_inst & 0xffff);
}
