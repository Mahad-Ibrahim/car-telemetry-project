#include <stdio.h>
#include <unistd.h>
#include <net/if.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <string.h>

#define ESP_SOCK_PATH "/tmp/file"
#define CAN_FRAME_SIZE sizeof(struct can_frame)

int main(void)
{

	int			sfd, r_len;
	socklen_t		sock_addr_size;
	struct	sockaddr_un	esp_addr;
	struct	can_frame	frame;

	sfd = socket(AF_UNIX, SOCK_SEQPACKET, 0);
	if (sfd == -1) {
		perror("Socket: ");
		goto EXIT;
	}

	sock_addr_size = sizeof(esp_addr);
	memset(&esp_addr, 0, sock_addr_size);
	esp_addr.sun_family = AF_UNIX;
	strncpy(esp_addr.sun_path, ESP_SOCK_PATH,
		sizeof(esp_addr.sun_path) - 1);


	if (connect(sfd, (struct sockaddr *) &esp_addr, sock_addr_size) == -1) {
		perror("Connect: ");
		goto EXIT;
	}

	for(;;) {
		r_len = read(sfd, &frame, CAN_FRAME_SIZE);
		if (r_len <= 0) {
			perror("Read:");
			goto EXIT;
		}

		if (r_len != CAN_FRAME_SIZE) {
			printf("Bad Frame, improper size, skipping.\n");
			continue;
		}

		/*	LLM Generated	*/
		printf("%03X [%d]", frame.can_id & CAN_EFF_MASK, frame.len);
		for (int i = 0; i < frame.len && i < CAN_MAX_DLEN ; i++)
			printf(" %02X", frame.data[i]);
		printf("\n");
		/*	-----	*/
	}


EXIT:
	close(sfd);
	return -1;
}

