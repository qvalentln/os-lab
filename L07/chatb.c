#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

#define BUF_SIZE 256

int main() {
	mkfifo("fifo1", 0666);
	mkfifo("fifo2", 0666);

	printf("userb: conn... \n");

	int fd_in = open("fifo1", O_RDONLY);
	int fd_out = open("fifo2", O_WRONLY);

	printf("userb: conn done! \n");

	pid_t pid = fork();

	if(pid == 0) {
		// chld : read from kbd, write in fifo2

		close(fd_in);
		
		char msg[BUF_SIZE];

		while(1) {
			if(fgets(msg, sizeof(msg), stdin) != NULL) {
				write(fd_out, msg, strlen(msg) + 1);
			}
			else {
				break;
			}
		}
		close(fd_out);
		exit(0);
	}
	else {
		// parr: read from fifo1, output on screen

		close(fd_out);
		
		char buf[BUF_SIZE];
		while(read(fd_in, buf, sizeof(buf)) > 0) {
			printf("usera: %s", buf);
		}
		close(fd_in);
	}

	return 0;

}
