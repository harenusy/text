#include<epoll_threads_server.h>

int net_initializer(const char* ip,int port){
	
	int server_sock;
	struct sockaddr_in server_addr;
	bzero(&server_addr,sizeof(server_addr));
	server_addr.sin_family=AF_INET;
	server_addr.sin_port=htons(port);
	server_sock=socket(AF_INET,SOCK_STREAM,0);
	if(!ip){
		server_addr.sin_addr.s_addr=htonl(INADDR_ANY);
		}
	else{
		server_addr.sin_addr.s_addr=inet_addr(ip);
		}
	if((bind(server_sock,(struct sockaddr*)&server_addr,sizeof(server_addr)))==-1){
		perror("net initializer fail");
		}
	listen(server_sock,_BACKLOG_);
	printf("TCP server socket init success\n");
	return server_sock;

	}
