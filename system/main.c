/*  main.c  - main */

#include <xinu.h>
#include <stdio.h>


void startNormalShell();

int main(int argc, char **argv) {
	kprintf("\033[3J\033[2J\033[H");

	startNormalShell();
	while (1);
	return OK;
}

void startNormalShell() {
	recvclr();
	while (TRUE) {
		kprintf("\033[3J\033[2J\033[H");
		resume(create(shell, 8192, 50, "shell", 1, CONSOLE));
		receive();
		// kprintf("\n\rMain process recreating shell\n\r");
	}
}
