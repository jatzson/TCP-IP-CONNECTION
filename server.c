#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <poll.h>


#define PORT 8080
#define TIMEOUT 15000 // milliseconds

int main(int argc, char const* argv[])
{
    int server_fd, new_socket;
    ssize_t valread;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);
    char buffer[1024] = { 0 };
    //char* hello = "Hello from server";

    // Creating socket file descriptor
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        fprintf(stderr, "\nCreating Socket Failed \n");
        return -1;
    }

    // Forcefully attaching socket to the port 8080
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        //perror("setsockopt");
        fprintf(stderr, "setsockopt \n");
        return -1;
        //exit(EXIT_FAILURE);
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Forcefully attaching socket to the port 8080
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        fprintf(stderr, "\nBinding \n");
        return -1;
    }
    if (listen(server_fd, 3) < 0) {
        fprintf(stderr, "\nListen \n");
        return -1;
    }
    
    //create a loop so that server does not exit
    while(1){
    	
    	printf("Waiting for a new client\n");
    	if ((new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen)) < 0) {
        	fprintf(stderr, "\nAccept \n");
        return -1;
    	}
  	
  		while(1){
  			
  			//waiting for both socket and stdin
  			struct pollfd fds[2];  
    		int ret;
    		
    		// Set up pollfd struct for stdin (file descriptor 0)
    		fds[0].fd = STDIN_FILENO;  // Same as fd = 0
    		fds[0].events = POLLIN;    // Wait for data to read
  			
  			fds[1].fd = new_socket;
    		fds[1].events = POLLIN;    // Wait for data to read
    		
    		fprintf(stdout, "Waiting for input(timeout: %d sec)...\n", TIMEOUT / 1000);
    		// Wait for input or timeout
    		printf("what to send to client  > \n\n");
    		
    		ret = poll(fds, 2, TIMEOUT);
    		
    		fprintf(stdout, "Poll() returned %d \n", ret);
    		
    		if(ret < 0){
    		
    			fprintf(stderr, "POll Failed \n");
    			return 99;
    		}
    		
    		if(ret == 0){
    		
    			fprintf(stderr, "Poll timeout \n");
    			continue;
    		}
    		
    	
  			//reading from the client
  			if (fds[1].revents & POLLIN) {
  				fprintf(stdout, "Reading from client\n");
    			// subtract 1 for the null
    			// terminator at the end
    			valread = read(new_socket, buffer, 1024 - 1); 
    			fprintf(stdout, "Result of reading client %ld\n", valread);
    			if (valread == 0){
    				fprintf(stdout, "client is disconnected\n");
    				break;
    			}
    			if (valread > 0) {
        			buffer[valread] = '\0';
        			fprintf(stdout, "Client: %s\n", buffer);
     			}
     		}
     		
     		//this reading from stdin(from console)
     		if (fds[0].revents & POLLIN) {
  				fgets(buffer, sizeof(buffer) -1, stdin);
  				fprintf(stdout, "sent: %s\n", buffer);
    			
    			send(new_socket, buffer, strlen(buffer), 0);
    		}
    	}
	}
	
    // closing the connected socket
    close(new_socket);
  
    // closing the listening socket
    close(server_fd);
    
    return 0;

}

