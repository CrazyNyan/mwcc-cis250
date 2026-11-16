#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <mqueue.h>

#define ORDER_QUANTITY 60
#define QUEUE_NAME "/order_queue"

int main(void)
{
    // Allocate shared memory for inventory
    int *inventory = mmap(
        NULL,
        sizeof(int),
        PROT_READ | PROT_WRITE,
        MAP_SHARED | MAP_ANONYMOUS,
        -1,
        0
    );

    if (inventory == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    *inventory = 100;

    printf("Starting inventory: %d\n", *inventory);
    fflush(stdout);

    // Create and configure the message queue
    struct mq_attr attributs;

    attributs.mq_flags = 0;
    attributs.mq_maxmsg = 10;
    attributs.mq_msgsize = sizeof(int);
    attributs.mq_curmsgs = 0;
    mqd_t order_queue = mq_open(QUEUE_NAME , O_CREAT | O_RDWR, 0600, &attributs);

    // Create first order-processing process
    pid_t pid1 = fork();

    if (pid1 < 0) {
        perror("fork");
        munmap(inventory, sizeof(int));
        return 1;
    }

    if (pid1 == 0) {
      // Process customer order 1
      int available;

      // Print an error if the request fails
      if (mq_receive(order_queue, (char *)&available, sizeof(available), NULL) == -1){
        perror("mq_receive");
        _exit(1);
      }

      // Decrement the amount of stock from the inventory
      if (available >= ORDER_QUANTITY) {
        int order = ORDER_QUANTITY;
        if (mq_send(order_queue, (char*)&order, sizeof(order), 0) == -1){
          perror("mq_send");
          _exit(1);
        }
        printf("Order 1 fulfilled: %d units\n",ORDER_QUANTITY);
      }

      _exit(0);
    }

    // Create second order-processing process
    pid_t pid2 = fork();

    if (pid2 < 0) {
        perror("fork");
        waitpid(pid1, NULL, 0);
        munmap(inventory, sizeof(int));
        return 1;
    }

    if (pid2 == 0) {
      // Process Order 2
      int available;

      // Print an error if the request fails
      if (mq_receive(order_queue, (char *)&available, sizeof(available), NULL) == -1){
        perror("mq_receive");
        _exit(1);
      }

      // Decrement the amount of stock from the inventory
      if (available >= ORDER_QUANTITY) {
        int order = ORDER_QUANTITY;
        if (mq_send(order_queue, (char*)&order, sizeof(order), 0) == -1){
          perror("mq_send");
          _exit(1);
        }
        printf("Order 1 fulfilled: %d units\n",ORDER_QUANTITY);
      }

      _exit(0);
    }
  // Process the queue and keep track of orders
  for (int i = 0; i < 2; i++) {
    int stock = *inventory;
    // Send the current stock in the queue
    if (mq_send(order_queue, (char *)&stock, sizeof(stock), 0) == -1){
      perror("mq_send");
      kill(pid1, SIGTERM);
      kill(pid2, SIGTERM);
      munmap(inventory, sizeof(int));
      return(1);
    }

    // Receive the order
    if (mq_receive(order_queue, (char *)&stock, sizeof(stock), 0) == -1){
      perror("mq_receive");
      kill(pid1, SIGTERM);
      kill(pid2, SIGTERM);
      munmap(inventory, sizeof(int));
      return(1);
    }
    *inventory -= stock;
    printf("Updated inventory to :%d", *inventory);
  }

  // Wait for both order-processing processes

  waitpid(pid1, NULL, 0);
  waitpid(pid2, NULL, 0);

  printf("\nExpected inventory: 40\n");
  printf("Actual inventory:   %d\n", *inventory);

  // Release shared memory
  munmap(inventory, sizeof(int));
  mq_unlink(QUEUE_NAME);
  return 0;
}
