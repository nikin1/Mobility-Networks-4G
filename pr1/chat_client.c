#include <zmq.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

void *receive_messages(void *arg) {
    void *sub_socket = arg;
    char buffer[256];
    while (1) {
        int size = zmq_recv(sub_socket, buffer, 255, 0);
        if (size > 0) {
            buffer[size] = '\0';
            printf("\rReceived: %s\nYou: ", buffer);
            fflush(stdout);
        }
    }
    return NULL;
}

int main() {
    void *context = zmq_ctx_new();


    void *subscriber = zmq_socket(context, ZMQ_SUB);
    zmq_connect(subscriber, "tcp://localhost:5556");
    zmq_setsockopt(subscriber, ZMQ_SUBSCRIBE, "", 0);

    void *publisher = zmq_socket(context, ZMQ_PUB);
    zmq_connect(publisher, "tcp://localhost:5557");

    pthread_t recv_thread;
    pthread_create(&recv_thread, NULL, receive_messages, subscriber);

    char input[256];
    printf("Enter messages ('exit' to quit):\n");

    while (1) {
        printf("You: ");
        fflush(stdout);
        if (fgets(input, 256, stdin) == NULL) break;

        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        zmq_send(publisher, input, strlen(input), 0);
    }

    zmq_close(publisher);
    zmq_close(subscriber);
    zmq_ctx_destroy(context);
    return 0;
}


