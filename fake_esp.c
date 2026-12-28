#include <stdio.h>
#include <stdlib.h>
#include <err.h>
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

	int			cfd, sfd, bind_val;
	socklen_t		sock_addr_size;
	struct	sockaddr_un	esp_addr;

	sfd = socket(AF_UNIX, SOCK_SEQPACKET, 0);
	if (sfd == -1) {
		perror("socket");
		goto EXIT;
	}

	sock_addr_size = sizeof(esp_addr);
	memset(&esp_addr, 0, sock_addr_size);
	esp_addr.sun_family = AF_UNIX;
	strncpy(esp_addr.sun_path, ESP_SOCK_PATH,
		sizeof(esp_addr.sun_path) - 1);

	unlink(ESP_SOCK_PATH);
	bind_val = bind(sfd, (struct sockaddr *) &esp_addr, sock_addr_size);
	if (bind_val == -1) {
		perror("bind");
		goto EXIT;
	}

	if (listen(sfd, 1) == -1) {
		perror("listening");
		goto EXIT;
	}

	for(;;) {
		
		cfd = accept(sfd, NULL, NULL);
		if (cfd == -1) {
			perror("accept");
			goto EXIT;
		}

		/*	LLM Generated	*/
		struct can_frame frame = {
			
			.len = 4,
			.data = { 0xDE, 0xAD, 0xBE, 0xEF },
		};

		for (;;) {
			if (send(cfd, &frame, sizeof(frame), MSG_NOSIGNAL) == -1) {
				warn("send");
				break;		/* client left */
			}
			sleep(1);
		}
		close(cfd);
		
		/*	----------	*/

	}


EXIT:

	if (close(sfd) == -1)
		err(EXIT_FAILURE, "close");
	if (unlink(ESP_SOCK_PATH) == -1)
		err(EXIT_FAILURE, "unlink");
	return -1;

}
