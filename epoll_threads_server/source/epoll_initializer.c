#include<epoll_threads_server.h>
int epoll_initializer(int sockfd){
	
	if((epfd=epoll_create(_EPOLL_SIZE_))==-1){
		perror("epoll_create fail");
		return -1;
		}
	struct epoll_event node;
	node.data.fd=sockfd;
	node.events=EPOLLIN | EPOLLET;
	if((epoll_ctl(epfd,EPOLL_CTL_ADD,sockfd,&node))==-1){
		
		perror("epoll_ctl fail");
		return -1;
		}
	printf("epoll_initializer success\n");
	return 0;
	
	}
