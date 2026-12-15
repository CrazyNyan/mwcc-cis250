#include <arpa/inet.h>  // htons
#include <stdio.h>      // printf, perror
#include <stdlib.h>     // exit
#include <string.h>     // strlen
#include <sys/socket.h> // socket
#include <unistd.h>     // close


#define IP_ADDRESS "127.0.0.1"
#define PORT 9000

int main(){
  bool keep_prompting = true;
  char user_input[1024] = {0};

  // Create the socket
  int socket_identifier = 0;
  socket_identifier = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_identifier < 0){
    perror("Socket creation failed!");
    exit(1);
  }

  // Connect to the server
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(PORT);

  if (inet_pton(AF_INET, IP_ADDRESS, &server_address.sin_addr) <= 0){
    perror("Invalid address!");
    exit(1);
  }

  // Connect to the server
  if (connect(socket_identifier, (struct sockaddr *)&server_address, sizeof(server_address)) < 0){
    perror("Connection failure!");
    exit(1);
  }

  // Get the user input and send it to the server
  while (keep_prompting){
    char input_buffer[1024] = {0};
    char server_buffer[1024] = {0};
    // Prompt the user
    printf("Type a message to the server.\nType 'exit' to exit\n");
    
    // Record the input as a single string
    int total = 0;
    while(true){
      int bytes_read = scanf("%s", &user_input);
      if (bytes_read < 0){
        perror("Reading the standard in failed!");
        exit(1);
      } else if (bytes_read > 0){
        printf("Read: %s\n", user_input);
        printf("In: %d\n", bytes_read);
        for (int i = 0; i < bytes_read - 1; i++){
          input_buffer[total + i] = user_input[i];
        }
        total += bytes_read;
      } else {
        break;
      }
    }
    input_buffer[total] = '\0';

    printf("%s\n", input_buffer);
    if (strcmp(input_buffer, "exit") == 0){
      keep_prompting = false;
    } else {
      // Send the input to the server
      const char *message = input_buffer;
      send(socket_identifier, message, strlen(message), 0);

      // Receive the response from the server
      recv(socket_identifier, server_buffer, sizeof(server_buffer), 0);
      printf("Received: %s\n", server_buffer);
    }
  }

  // Close the socket
  close(socket_identifier);

  return 0;
}
