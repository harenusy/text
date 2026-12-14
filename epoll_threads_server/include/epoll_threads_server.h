#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<sys/epoll.h>
#include<pthread.h>
#include<string.h>
#include<signal.h>
#include<errno.h>

#define _BUFFER_ 1500
#define _BACKLOG_ 128
#define _EPOLL_SIZE_ 10000
int epfd;

typedef struct{
	
	void* (*business) (void*);
	void* arg;
	
	}task_t;

typedef struct{
	
	task_t* bs_list;

	int thread_max;
	int thread_min;
	int thread_alive;
	int thread_busy;
	int thread_shutdown;
	int thread_exitcode;
	
	int front;
	int rear;
	int cur;
	int max;

	pthread_mutex_t lock;
	pthread_cond_t NOT_FULL;
	pthread_cond_t NOT_EMPTY;

	pthread_t *ctids;
	pthread_t mid;

	}pool_t;


int net_initializer(const char*,int);
int epoll_initializer(int);
int epoll_listen(int,pool_t*);
pool_t* thread_pool_initializer(int,int,int);
int producer_add_task(pool_t*,task_t);
void* consumer_bs(void*);
void* manager_bs(void*);
int if_thread_alive(pthread_t);
void* accept_business(void*);
void* response_business(void*);
