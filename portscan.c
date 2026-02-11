#include <arpa/inet.h>
#include <getopt.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

int check_port( char *ip, int port );

int main( int argc, char *argv[] ) {

    char *address = "127.0.0.1";
    int start = 20;
    int  end = 80;
    int opt;

    int start_provided = 0;
    int end_provided = 0;

    while( ( opt = getopt( argc, argv, "i:s:e:h ") ) !=-1 ){
        switch (opt){

        case 'i':
            address = optarg;
            break;

        case 's':
            start = atoi( optarg );
            start_provided = 1;
            break;

        case 'e':
            end = atoi( optarg );
            end_provided = 1;
            break;

        case 'h':
            printf( "Usage: %s [-i IP] [-s start_port] [-e end_port]\n", argv[0] );
            printf( "Defaults: IP=127.0.0.1, start=20, end=80\n" );
            printf( "If only -s provided: scans just that port\n" );
            printf( "Example: %s -s 22 ( Scans only port 22 )", argv[0] );
            printf( "Example: %s -i 192.168.1.1 -s 1 -e 100\n", argv[0] );

            return 0;
        
        default:
            printf( "Use -h for help\n" );
            return 1;
        }
    }

    if( start_provided && !end_provided ){
        end = start;
    } else if( !start_provided && end_provided ) {
        start = 20;
    }
    
    printf( "Port Scanner Starting...\n" );
    printf( "Scanning %s ports %d-%d\n", address, start, end );

    for( int i = start; i <= end; i++ ) {
        int result = check_port( address, i );

        if( result == 1 ) {
            printf( "Port %d: OPEN\n", i );
        } else if( result == 0 ) {
            printf( "Port %d: CLOSED\n", i );
        } else {
            printf( "Error checking port\n" );
        }
    }

    

    return 0;
}

int check_port( char *ip, int port ) {
    int sock;
    struct sockaddr_in target;

    sock = socket( AF_INET, SOCK_STREAM, 0 );
    if( sock < 0 ){
        return -1; //connection failure
    }

    target.sin_family = AF_INET;
    target.sin_port = htons( port );
    target.sin_addr.s_addr = inet_addr( ip );

    if( connect( sock, ( struct sockaddr * ) &target, sizeof( target ) ) == 0 ) {
        close( sock );

        return 1; //open port
    }

    close( sock );

    return 0; //Closed port
    
}
