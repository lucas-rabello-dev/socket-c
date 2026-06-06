#include "../include/socketutils.h"
#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080 

int main(void) {

	int serverSocketFD = createTCPIpv4Socket();

	char* ip = "127.0.0.1";

	struct sockaddr_in* serverAddress = createIPv4Address(ip, PORT);

	int result = bind(serverSocketFD, (struct sockaddr *)serverAddress, sizeof(*serverAddress));

	if (result == 0) {
		printf("socket was bound successfully \n");
	}

	int listenResult = listen(serverSocketFD, 2);

	struct sockaddr_in clientAddress;
	socklen_t clientAddressSize = sizeof(struct sockaddr_in);
	// esse FD eh o mesmo do arquivo do client.c
	int clientSocketFD = accept(serverSocketFD, (struct sockaddr *)&clientAddress, &clientAddressSize);
	
	char buffer[1024];
	char name[] = "server";

	char* line = NULL;
	size_t line_size = 0;

	printf("commands: exit -> to exit\n");
	while (1) {
		ssize_t amountRecived = recv(clientSocketFD, buffer, 1024, 0);

		if (amountRecived > 0) {
			buffer[amountRecived] = 0;
			printf("Response was: %s\n", buffer);
		}
		// if the client exit
		if (amountRecived ==  0) {
			break;
		}

		// input messages
		printf("%s >>> ", name);
		ssize_t charCount = getline(&line, &line_size, stdin);
		if (charCount > 0) {
			if (strcmp(line, "exit\n") == 0) {
				break;
			}
			ssize_t amountWasSend = send(clientSocketFD, line, charCount, 0);
		}
	}
	close(serverSocketFD);
	shutdown(serverSocketFD, SHUT_RDWR);

	return 0;
}
