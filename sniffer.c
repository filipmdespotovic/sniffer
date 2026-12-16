#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <linux/if_ether.h>
#include <unistd.h>

#define BUF_SIZE 65536

int main()
{
	int sockfd = socket( AF_PACKET, SOCK_RAW, htons( ETH_P_ALL ) );
	if( sockfd == -1 )
	{
		perror( "socket" );
		return 1;
	}

	unsigned char frame[ BUF_SIZE ];
	while( 1 )
	{
		ssize_t frame_len = recvfrom( sockfd, frame, sizeof( frame ), 0, NULL, NULL );
		if( frame_len == -1 )
		{
			perror( "recvfrom" );
			break;
		}
		printf( "%zd\n", frame_len );
	}
	
	close( sockfd );

	return 0;
}
