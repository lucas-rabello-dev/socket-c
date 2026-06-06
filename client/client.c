#include "../include/socketutils.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 8080

int main(void) {
	int socketfd = createTCPIpv4Socket();
	
	char* ip = "127.0.0.1";

	struct sockaddr_in* address = createIPv4Address(ip, PORT);

	int connectStatus = connect(socketfd, (struct sockaddr *)address, sizeof(*address));

	if (connectStatus == 0) {
		printf("connection was successful \n");
	}

	char* line = NULL;
	size_t line_size = 0; // initial value
	char name[] = "client";
	char buffer[1024];

	printf("commands: exit -> to exit\n");
	while (1) {	
		printf("%s >>> ", name);
		ssize_t charCount = getline(&line, &line_size, stdin);

		if (charCount > 0) {
			if (strcmp(line, "exit\n") == 0) {
				break;
			}
			ssize_t amountWasSend = send(socketfd, line, charCount, 0);
		}
		ssize_t amountRecived = recv(socketfd, buffer, 1024, 0);

		if (amountRecived > 0) {
			buffer[amountRecived] = 0;
			printf("Response was: %s\n", buffer);
		}

		if (amountRecived == 0) {
			break;
		}
	}

	close(socketfd);

	return 0;
}
