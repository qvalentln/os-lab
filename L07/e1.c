#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>

int main() {

	int fd[2];
	pid_t pid;

	if(pipe(fd) < 0) {
		perror("pipe");
		return errno;
	}

	pid = fork();
	if(pid < 0) return errno;

	if(pid == 0) {
		// child
		
		close(fd[1]);

		int num = 0;
		long long sum = 0;
		ssize_t bytes_read;

		while((bytes_read = read(fd[0], &num, sizeof(int))) > 0) {
			if(bytes_read != sizeof(int)) {
				fprintf(stderr, "citire incompleta");
				return 1;
			}
			sum += num;
		}

		if(bytes_read < 0) {
			perror("eroare la citire pipe child");
			close(fd[0]);
			return 1;
		}

		
		close(fd[0]);
		printf("chld: suma lor este %lld \n", sum);

		return 0;
	}
	else {
		// parent

		close(fd[0]);

		int n;

		scanf("%d", &n);

		int arr[n];
		for(int i=0;i<n;++i) scanf("%d", &arr[i]);

		ssize_t write_need = (ssize_t)(n * sizeof(int));
		ssize_t written = write(fd[1], arr, (ssize_t)write_need);

		if(written != write_need) {
			perror("eroare la scriere pipe parr");
			close(fd[1]);
			wait(NULL);
			return 1;
		}

		
		close(fd[1]);

		wait(NULL);
		return 0;
	}
}
