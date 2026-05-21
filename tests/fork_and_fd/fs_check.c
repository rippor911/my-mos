#include <lib.h>

static void read_expect(int fd, const char *want, int n) {
	char buf[16];
	int r;

	user_assert(n < (int)sizeof(buf));
	memset(buf, 0, sizeof(buf));
	if ((r = read(fd, buf, n)) != n) {
		user_panic("read returned %d, expected %d", r, n);
	}
	if (strcmp(buf, want) != 0) {
		user_panic("read got '%s', expected '%s'", buf, want);
	}
}

int main() {
	u_int parent;
	u_int from;
	int child;
	int fd;
	int r;

	if ((fd = open("/newmotd", O_RDONLY)) < 0) {
		user_panic("open /newmotd: %d", fd);
	}

	read_expect(fd, "This ", 5);
	debugf("parent offset before fork is good\n");

	parent = syscall_getenvid();
	if ((child = fork()) < 0) {
		user_panic("fork: %d", child);
	}

	if (child == 0) {
		read_expect(fd, "is", 2);
		debugf("child inherited fd and offset\n");
		ipc_send(parent, 0, 0, 0);
		return 0;
	}

	ipc_recv(&from, 0, 0);
	if (from != (u_int)child) {
		user_panic("unexpected ipc sender: %08x", from);
	}

	read_expect(fd, " ", 1);
	debugf("parent observed child-updated offset\n");

	if ((r = close(fd)) < 0) {
		user_panic("close /newmotd: %d", r);
	}

	debugf("fork fd sharing test is good\n");
	return 0;
}
