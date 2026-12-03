#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

#define BUF_SIZE 256

int main() {
	mkfifo("fifo1", 0666);
	mkfifo("fifo2", 0666);

	printf("usera: conn... \n");

	int fd_out = open("fifo1", O_WRONLY);
	int fd_in = open("fifo2", O_RDONLY);

	printf("usera: conn done! \n");

	pid_t pid = fork();

	if(pid == 0) {
		// chld : read from kbd, write in fifo1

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
		// parr: read from fifo2, output on screen
		close(fd_out);


		char buf[BUF_SIZE];
		while(read(fd_in, buf, sizeof(buf)) > 0) {
			printf("userb: %s", buf);
		}
		close(fd_in);
	}

	return 0;

}
