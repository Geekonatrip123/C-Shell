#include "headers.h"

#define BUFSIZE 4096

// Function to create a socket of type SOCK_STREAM, used for TCP communication.
int make_tcp_socket() {
    int sockfd = socket(PF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket.");
        exit(EXIT_FAILURE); // Non-zero exit code
    }
    return sockfd;
}

// Function to close the socket once we're done.
void close_socket(int sockfd) {
    close(sockfd);
}

// Fill a sockaddr_in structure, which represents the network address of the server.
void init_socket_address(struct sockaddr_in* addr, const char* hostname, uint16_t port) {
    addr->sin_family = AF_INET;
    addr->sin_port = htons(port);
    struct hostent* host = gethostbyname(hostname);
    if (!host) {
        perror("Unknown host.");
        exit(EXIT_FAILURE);
    }
    addr->sin_addr = *(struct in_addr *) host->h_addr;
}

// Connect a socket to a server using the sockaddr_in struct.
void connect_socket(struct sockaddr_in* addr, int sockfd) {
    if (connect(sockfd, (struct sockaddr *) addr, sizeof(struct sockaddr)) < 0) {
        perror("Unable to connect.");
        exit(EXIT_FAILURE);
    }
}

// Write a message (HTTP GET request) to the socket.
void write_socket(int sockfd, const char* message) {
    if (write(sockfd, message, strlen(message)) < 0) {
        perror("ERROR writing to socket.");
    }
}

// Read from the socket and write to standard output until the read returns zero bytes.
void read_socket(int sockfd) {
    char buffer[BUFSIZE] = {0};
    int n = 0;

    for (;;) {
        explicit_bzero(buffer, BUFSIZE);

        if ((n = read(sockfd, buffer, BUFSIZE - 1)) < 0) {
            perror("ERROR reading from socket");
            break;
        }

        if (!n) break;
        stripHTMLTags(buffer);
        printf("%s", buffer); // Print the response (man page in HTML format)
    }
}
void stripHTMLTags(char *str) {
    int insideTag = 0;
    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] == '<') {
            insideTag = 1;
            continue;
        }
        if (insideTag) {
            if (str[i] == '>') {
                insideTag = 0;
            }
            continue;
        }
        str[j++] = str[i];
    }
    str[j] = '\0';
}

// The custom iMan function that you mentioned, which will take the arguments from argv.
void iMan(int len, char **argv) {
   

    char *hostname = "man.he.net";
    int port = 80;
    struct sockaddr_in addr = {0};
    init_socket_address(&addr, hostname, port);

    int sockfd = make_tcp_socket();
    connect_socket(&addr, sockfd);

    // Construct the HTTP GET request based on the command provided in argv.
    char request[2048];
    snprintf(request, sizeof(request),
             "GET /man1/%s HTTP/1.0\r\n"
             "Host: man.he.net\r\n"
             "Connection: close\r\n\r\n", argv[1]);

    // Send the request to the server.
    write_socket(sockfd, request);

    // Read and print the server's response.
    read_socket(sockfd);

    // Close the socket.
    close_socket(sockfd);
}
