#ifndef __iMan__H
#define __iMan__H
void stripHTMLTags(char *str);
//int iMan(int len, char **argv);
//int get_webpage(const char *command_name);
void iMan(int len, char **argv);
void read_socket(int sockfd) ;
void write_socket(int sockfd, const char* message);
void connect_socket(struct sockaddr_in* addr, int sockfd);
void init_socket_address(struct sockaddr_in* addr, const char* hostname, uint16_t port);
void close_socket(int sockfd);
int make_tcp_socket();
#endif