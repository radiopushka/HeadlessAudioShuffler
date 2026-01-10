#include <netinet/in.h>
#include <sys/socket.h>
#include <stdio.h>
#include <unistd.h>
#define PORT 8469

int server_fd, new_socket;
struct sockaddr_in address;
int opt = 1;
socklen_t addrlen = sizeof(address);

int establish_connection() {
   // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        return -1;
    }

    if (setsockopt(server_fd, SOL_SOCKET,SO_REUSEADDR | SO_REUSEPORT, &opt,sizeof(opt))) {
        return -1;
    }
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address,sizeof(address))< 0) {
        return -1;
    }
    if (listen(server_fd, 3) < 0) {
        return -1;
    }
    if ((new_socket = accept(server_fd, (struct sockaddr*)&address,&addrlen))< 0) {
        return -1;
    }
    return 1;
}
//fixed at 48000 samples
void push_data(int32_t* data){
    int size;
    int info = read(new_socket, &size, sizeof(size));
    if(info ==  -1){
        printf("error\n");
    }
    info = write(new_socket,data,size*sizeof(int32_t));
    if(info ==  -1){
        printf("error\n");
    }

}

void close_connection(){
    close(new_socket);
    close(server_fd);
}
