#include<epoll_threads_server.h>
int epoll_listen(int sockfd,pool_t* pt){
	
	task_t tmp;
	int readynum;
	struct epoll_event ready_array[_EPOLL_SIZE_];
	int eflag;
	while(pt->thread_shutdown){
		
		if((readynum=epoll_wait(epfd,ready_array,_EPOLL_SIZE_,-1))==-1){
			
			perror("epoll_wait fail");
			return -1;
			
			}
		eflag=0;
		while(readynum){
			
			if(ready_array[eflag].data.fd==sockfd){
				
				tmp.business=accept_business;
				tmp.arg=(void*)&sockfd;
				producer_add_task(pt,tmp);
				}
			else{
				tmp.business=response_business;
				tmp.arg=(void*)&ready_array[eflag].data.fd;
				producer_add_task(pt,tmp);
				}
			--readynum;
			++eflag;
			
			}
		
		
		}
	
	printf("shundown close\n");
	return 0;
	}
