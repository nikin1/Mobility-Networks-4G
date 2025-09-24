#include <zmq.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main() {
    void *context = zmq_ctx_new();

    
    void *publisher = zmq_socket(context, ZMQ_PUB);
    zmq_bind(publisher, "tcp://*:5556");

    void *subscriber = zmq_socket(context, ZMQ_SUB);
    zmq_bind(subscriber, "tcp://*:5557");
    zmq_setsockopt(subscriber, ZMQ_SUBSCRIBE, "", 0);

    zmq_pollitem_t items[] = {
        { subscriber, 0, ZMQ_POLLIN, 0 }
    };

    printf("Chat server started...\n");

    while (1) {
        zmq_poll(items, 1, -1);

        if (items[0].revents & ZMQ_POLLIN) {
            char buffer[256];
            int size = zmq_recv(subscriber, buffer, 255, 0);
            if (size > 0) {
                buffer[size] = '\0';
                printf("Received: %s\n", buffer);
                zmq_send(publisher, buffer, size, 0);
            }
        }
    }

    zmq_close(publisher);
    zmq_close(subscriber);
    zmq_ctx_destroy(context);
    return 0;
}
