#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <pthread.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

typedef struct {
	int udp_socket;
	struct sockaddr_in dest_addr;
	char nickname[50];
} SendArgs;

typedef struct {
	int udp_socket;
} GetArgs;

void *getMSG(void *arg) {
	GetArgs *getMes = (GetArgs *)arg;	
	char buf[1100];
	ssize_t n;
	char *sep;

	while(1) {
		n = recvfrom(getMes->udp_socket, buf, sizeof(buf) - 1, 0, NULL, NULL);
		if(n > 0) {
			buf[n] = '\0';
			sep = strchr(buf, '|');
			if(sep != NULL) {
				*sep = '\0';
				printf("[%s]: %s\n", buf, sep + 1);
			}

		}
		
	}
	return NULL;
}

void *sendMSG(void *arg) {
	SendArgs *data = (SendArgs *)arg;
	char msg[1024];
	char packet[1100];
	while(1) {
		fgets(msg, sizeof(msg), stdin);
		msg[strcspn(msg, "\n")] = '\0';

		if(strcmp(msg, "/exit") == 0) {
			exit(0);
		}
		
		snprintf(packet, sizeof(packet), "%s|%s", data->nickname, msg);

		sendto(data->udp_socket, packet, strlen(packet), 0, (struct sockaddr *)&data->dest_addr, sizeof(data->dest_addr));
		
	}
	return NULL;
}

int main(int argc, char *argv[]) {
	if(argc != 3) {
		printf("Error!\n");
		return 1;
	}

	int udp_socket = socket(AF_INET, SOCK_DGRAM, 0);
	if(udp_socket == -1) {
		perror("Error!");
		return 1;
	}

        struct sockaddr_in addr;
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(atoi(argv[1]));
	addr.sin_addr.s_addr = htonl(INADDR_ANY);

	struct sockaddr_in dest_addr;
	memset(&dest_addr, 0, sizeof(dest_addr));
	dest_addr.sin_family = AF_INET;
	dest_addr.sin_port = htons(atoi(argv[2]));
	inet_pton(AF_INET, "127.0.0.1", &dest_addr.sin_addr);


	if(bind(udp_socket, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
		perror("Error!");
		return 1;
	}
	
	printf("Write your nickname: ");

	SendArgs sendArgs;
	sendArgs.udp_socket = udp_socket;
	sendArgs.dest_addr = dest_addr;
	fgets(sendArgs.nickname, sizeof(sendArgs.nickname), stdin);
	
	sendArgs.nickname[strcspn(sendArgs.nickname, "\n")] = '\0';


	GetArgs getArgs;
	getArgs.udp_socket = udp_socket;
	
	pthread_t getThread;
	pthread_t sendThread;

	pthread_create(&getThread, NULL, getMSG, &getArgs);
	pthread_create(&sendThread, NULL, sendMSG, &sendArgs);

	pthread_join(getThread, NULL);
	pthread_join(sendThread, NULL);

	return 0;
}
