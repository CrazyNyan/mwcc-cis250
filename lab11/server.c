#include <arpa/inet.h>  // sockaddr_in, INADDR_ANY, htons
#include <stdio.h>      // printf, perror
#include <stdlib.h>     // exit
#include <string.h>     // strlen
#include <sys/socket.h> // socket, setsockopt
#include <unistd.h>     // close

#define PORT 9000

int main(){
  // Create the socket
  int server_fd, new_socket;
  server_fd = socket(AF_INET, SOCK_STREAM, 0);

  // Enable address reuse
  int opt = 1;
  setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  // Bind the socket to the address and PORT
  // The type is IPv4, and its listen on all availble network interfaces
  struct sockaddr_in address;
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  // Bind the address to the file descriptor
  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0){
    perror("Bind failed");
    exit(1);
  }

  // Listen for connections, backlog of 3
  if (listen(server_fd, 3) < 0){
    perror("Listen failed!");
    exit(1);
  }

  // Enter the loop to keep the server on
  while (true){

    // Accept connections
    int address_length = sizeof(address);
    new_socket = accept(server_fd, (struct sockaddr *) &address, (socklen_t *)&address_length);
    if (new_socket < 0){
      perror("Accept failed!");
      exit(1);
    }

    printf("Client connected!\n");

    char buffer[1024] = {0};

    // Read data from the connection, and loop untill the connection is terminated
    while (recv(new_socket, buffer, sizeof(buffer), 0) > 0){
      printf("Received: %s\n", buffer);

      // Send response

      // This is an "echo" server, so whatever is received is sent back.
      send(new_socket, buffer, strlen(buffer), 0);
      
      // Clear the buffer
      memset(buffer, 0, sizeof(buffer));
    }
  }

  // Close the file descriptors
  close(new_socket);
  close(server_fd);

  return 0;
}

