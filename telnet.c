#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <poll.h>
#include <arpa/inet.h>

#define PORT 80

int main(int argc, char const* argv[])
{
	
	int client_fd, connection;
	char *message = "GET /test HTTP/1.0\r\nHost: httpforever.com\r\n\r\n";
	char buffer[1024] = { 0 };
	struct sockaddr_in serv_addr;
	
	client_fd = socket(AF_INET, SOCK_STREAM, 0); 
    if (client_fd < 0) {
    
        fprintf(stderr, "Creating Socket Failed \n");
        return -1;
    }
    else{
    	fprintf(stderr, "Creating Socket successful \n");
    }
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    
    if (inet_pton(AF_INET, "146.190.62.39", &serv_addr.sin_addr) <= 0) {
    	fprintf(stderr, "\nInvalid address/ Address not supported \n");
        return -1;
    }
    connection = connect(client_fd, (struct sockaddr*)&serv_addr,sizeof(serv_addr));
    
    if(connection < 0){
		fprintf(stderr,"\n Connection Failed \n ");
		return -1;
	}
	
	send(client_fd, message, strlen(message), 0);
	fprintf(stdout,"Message sent \n");
	
	printf("\nReceiving:\n");
	while(1){
		
		int r = recv(client_fd, buffer, sizeof(buffer) -1, 0);
		if (r <= 0){
			break;
			
		}
		buffer[r] = 0;
		
		char *start = buffer;
		
		
		for(int line_number = 0; ; line_number++){
		
			char *p = strstr(start, "\r\n");
			if (p == NULL){
				printf("incomplete\n");
				break;
			} 
			
			*p = 0;
			
			if( strlen(start) == 0){
				printf("End of Header \n\n");
				start = p + 2; 
				break;
			}
			printf("line %d: %s\n",line_number,start);
			
			if(line_number == 0){
				//parse status cout as a number
				
				
			}
			else{
				//seperate name and value of the header line
				char *p1 = strstr(start, ": ");
				
				if( p1 != NULL){
					*p1 = 0; // set the end of first string 
					p1 = p1 + 2; //skip ": "
					printf("Header name |%s|\n", start);
					printf("Header Value |%s|\n",p1);
					
					
				
				}
				
				
			
			}
			start = p + 2; 
		}
		
		printf("Body\n");
		printf("%s\n",start);
		
	}
	
	
	close(client_fd);
	


	return 0;
}
