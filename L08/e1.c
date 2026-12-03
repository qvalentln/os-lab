#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/wait.h>

#define BUF_SIZE 256

int main() {
	int sv[2];

	if(socketpair(AF_UNIX, SOCK_STREAM, 0, sv) < 0) {
		perror("socket");
		return errno;
	}

	pid_t pid = fork();
	if(pid < 0) {
		perror("fork");
		return errno;
	}

	else if(pid == 0) {
		// child
		close(sv[1]);

		char msg_send[BUF_SIZE] = {0};
		char msg_rv[BUF_SIZE] = {0};

		FILE* f = fopen("mesaj_copil.txt", "r");

		if(f == NULL) {
			perror("fopen");
			exit(1);
		}

		fgets(msg_send, sizeof(msg_send), f);

		fclose(f);

		printf("chld: send msg to parr..\n");

		write(sv[0], msg_send, strlen(msg_send) + 1);

		read(sv[0], msg_rv, sizeof(msg_rv));

		printf("chld: received from parr: %s \n", msg_rv);

		close(sv[0]);
		exit(0);	
	}

	else {

		close(sv[0]);
		char msg_send[BUF_SIZE] = {0};
		char msg_rv[BUF_SIZE] = {0};

		read(sv[1], msg_rv, sizeof(msg_rv));
		printf("parr: received from chld .. %s", msg_rv);

		FILE* f = fopen("mesaj_parinte.txt", "r");

		if(f == NULL) {
			perror("fopen parent");
			close(sv[1]);
			wait(NULL);
			return 1;
		}

		fgets(msg_send, sizeof(msg_send), f);

		fclose(f);

		printf("parr: sending msg to chld... \n");

		write(sv[1], msg_send, strlen(msg_send) + 1);

		close(sv[1]);

		wait(NULL);
		
	}

	return 0;
	
}
