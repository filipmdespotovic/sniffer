#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <linux/if_ether.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <linux/if_packet.h>
#include <net/if.h>

#define BUF_SIZE 65536

void print_mac( const unsigned char *frame, int start )
{
	printf("%02x", frame[ start ]);
	for( int i = start + 1; i < start + 6; i++ )
		printf( ":%02x", frame[ i ] );
}

void print_ethernet( const unsigned char *frame, ssize_t len )
{
	if( len < 14 )
	{
		printf("truncated frame, length %zd\n", len);
		return;
	}
	print_mac( frame, 6 );
	printf(" > " );
	print_mac( frame, 0 );

	uint16_t ethertype_raw;
	memcpy( &ethertype_raw, &frame[ 12 ], sizeof( ethertype_raw ) );
	uint16_t ethertype = ntohs( ethertype_raw );
	
	const char *name;
	switch ( ethertype )
	{
		case 0x0800:
			name = "IPv4";
			break;
		case 0x0806:
			name = "ARP";
			break;
		case 0x86dd:
			name = "IPv6";
			break;
		default:
			name = "unknown";
	}
	printf(", %-4s (0x%04x), length %zd\n", name, ethertype, len );
}

int bind_to_interface( int sockfd, const char *name )
{
	unsigned int ifindex = if_nametoindex( name );
	if( ifindex == 0 )
	{
		perror("if_nametoindex");
		return -1;
	}
	struct sockaddr_ll addr;
	memset( &addr, 0, sizeof( addr ) );
	addr.sll_family = AF_PACKET;
	addr.sll_protocol = htons( ETH_P_ALL );
	addr.sll_ifindex = ifindex;
	if( bind( sockfd, ( struct sockaddr *)&addr, sizeof( addr ) ) == -1 )
	{
		perror("bind");
		return -1;
	}
	return 0;
}


int main()
{
	int sockfd = socket( AF_PACKET, SOCK_RAW, htons( ETH_P_ALL ) );
	if( sockfd == -1 )
	{
		perror( "socket" );
		return 1;
	}

	if( bind_to_interface( sockfd, "enp2s0" ) == -1 )
	{
		close( sockfd );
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
		print_ethernet( frame, frame_len );
	}
	
	close( sockfd );

	return 0;
}
