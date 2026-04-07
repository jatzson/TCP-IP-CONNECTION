#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <poll.h>

#define PORT 8080
#define TIMEOUT 15000

int main(int argc, char const* argv[])
{
    int status, valread, client_fd;
    struct sockaddr_in serv_addr;
   // char* hello = "Hello from client";
    char buffer[1024] = { 0 };
    
    client_fd = socket(AF_INET, SOCK_STREAM, 0); //AF_INET it means its an IP socket, SOCK_STREAM means it is a TCP socket
    if (client_fd < 0) {
        fprintf(stderr, "\nCreating Socket Failed \n");
        return -1;
    }
    else{
    	fprintf(stderr, "\nCreating Socket successful \n");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary
    // form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
    	fprintf(stderr, "\nInvalid address/ Address not supported \n");
        return -1;
    }
	
	status = connect(client_fd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    if (status < 0) {
        fprintf(stderr, "\nConnection Failed \n");
        return -1;
    }
    else{
    	fprintf(stderr, "\nConected to server Port: %d\n", PORT);
    
    }
    
    while(1){
    	
    	printf("what to send to server  \n> ");
    	
    	struct pollfd fds[2] ;
    	int sub;
    	
    	fds[0].fd = STDIN_FILENO;
    	fds[0].events = POLLIN;
    	
    	fds[1].fd = client_fd;
    	fds[1].events = POLLIN;
    	
    	fprintf(stdout, "Waiting for input(timeout: %d sec)...\n", TIMEOUT / 1000);
    	
    	sub = poll(fds, 2, TIMEOUT);
    	fprintf(stdout, "Poll() returned %d \n", sub);
    	
    	
    	if(sub < 0){
    		fprintf(stderr, "Poll failed\n");
    		
    		return 99;
    	}
    		
    	if(sub == 0){
    		fprintf(stderr, "Poll timeout \n");
    		
    		continue;
    	}
    	
    	if (fds[1].revents & POLLIN) {
    		fprintf(stdout, "Reading from server\n");
    		
    		valread = read(client_fd, buffer, 1024 - 1);
    		fprintf(stdout, "Number of bytes read %d\n", valread); 
    		
    		buffer[valread] = 0;
    		fprintf(stdout, "Server:%s\n", buffer);
    		
    	}
    	if (fds[0].revents & POLLIN) {
    		fprintf(stdout, "Reading from console\n");
    		
    		fgets(buffer, sizeof(buffer) -1, stdin);
  			
    		// subtract 1 for the null
    		// terminator at the end
    		send(client_fd, buffer, strlen(buffer), 0);
    		fprintf(stdout, "sent: %s (%lu)\n", buffer, strlen(buffer));
    		
    		
    	}
	}
	
	//snprintf(buffer, sizeof(buffer) -1, "bye");
    		
    //send(client_fd, buffer, strlen(buffer), 0);
    //printf("sent: %s (%lu)\n", buffer, strlen(buffer));
	
    // closing the connected socket
    close(client_fd);
    return 0;
}

