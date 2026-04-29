#include <env.h>
#include <pmap.h>
#include <printk.h>

/* Overview:
 *   Implement a round-robin scheduling to select a runnable env and schedule it using 'env_run'.
 *
 * Post-Condition:
 *   If 'yield' is set (non-zero), 'curenv' should not be scheduled again unless it is the only
 *   runnable env.
 *
 * Hints:
 *   1. The variable 'count' used for counting slices should be defined as 'static'.
 *   2. Use variable 'env_sched_list', which contains and only contains all runnable envs.
 *   3. You shouldn't use any 'return' statement because this function is 'noreturn'.
 */
struct Env *last_rr_env = NULL;
int _check (struct Env* choose, struct Env* env) {
	if (choose->env_runtime_left > env->env_runtime_left) {
		return 1;
	} else if (choose->env_runtime_left == env->env_runtime_left) {
		if (choose->env_id > env->env_id) {
			return 1;
		}
	}
	return 0;
}
void schedule(int yield) {

	struct Env *choose = NULL;
	struct Env *env;
	LIST_FOREACH (env, &env_srtf_sched_list, env_srtf_sched_link) {
		if (env->env_runtime_left > 0) {
			if (choose == NULL) {
				choose = env;
			} else if (_check(choose, env)) {
				choose = env;
			}
		}
	}
	if (choose != NULL) {
		choose->env_runtime_left--;
		if (choose->env_runtime_left == 0) {
			LIST_REMOVE(choose, env_srtf_sched_link);
		}
		env_run(choose);
		return;
	}

	static int count = 0; // remaining time slices of current env
	struct Env *e = last_rr_env;

	/* We always decrease the 'count' by 1.
	 *
	 * If 'yield' is set, or 'count' has been decreased to 0, or 'e' (previous 'curenv') is
	 * 'NULL', or 'e' is not runnable, then we pick up a new env from 'env_sched_list' (list of
	 * all runnable envs), set 'count' to its priority, and schedule it with 'env_run'. **Panic
	 * if that list is empty**.
	 *
	 * (Note that if 'e' is still a runnable env, we should move it to the tail of
	 * 'env_sched_list' before picking up another env from its head, or we will schedule the
	 * head env repeatedly.)
	 *
	 * Otherwise, we simply schedule 'e' again.
	 *
	 * You may want to use macros below:
	 *   'TAILQ_FIRST', 'TAILQ_REMOVE', 'TAILQ_INSERT_TAIL'
	 */
	/* Exercise 3.12: Your code here. */

    	if (e == NULL || count == 0 || e->env_status != ENV_RUNNABLE || yield) {
        	if (e != NULL && e->env_status == ENV_RUNNABLE) {
            		TAILQ_REMOVE(&env_sched_list, e, env_sched_link);
            		TAILQ_INSERT_TAIL(&env_sched_list, e, env_sched_link);
        	}
        	e = TAILQ_FIRST(&env_sched_list);
        	if (e == NULL) {
			panic("schedule: no runnable envs\n");
		}
		count = e->env_pri;
    	}
        count--;
	last_rr_env = e;
    	env_run(e);
}
