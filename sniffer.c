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
		if( frame_len == 98 )
		{
			printf("%x", frame[ 0 ]);
			for( int i = 1; i < 6; i++ )
				printf( ":%x", frame[ i ] );
			printf("\n");

			printf("%x", frame[ 6 ]);
			for( int i = 7; i < 12; i++ )
				printf( ":%x", frame[ i ] );
			printf("\n");
			printf("%02x%02x\n", frame[ 12 ], frame[ 13 ]);
		}

	}
	
	close( sockfd );

	return 0;
}
