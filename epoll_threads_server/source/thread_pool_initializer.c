#include<epoll_threads_server.h>
pool_t * thread_pool_initializer(int tmax,int tmin,int qmax){
	
	pool_t* pt=NULL;
	if((pt=(pool_t*)malloc(sizeof(pool_t)))==NULL){
		perror("malloc pool_t* pt fail");
		return NULL;
		}
	pt->thread_max=tmax;
	pt->thread_min=tmin;
	pt->thread_alive=0;
	pt->thread_busy=0;
	pt->thread_shutdown=1;
	pt->thread_exitcode=0;
	if((pt->bs_list=(task_t*)malloc(sizeof(task_t)*qmax))==NULL){
		perror("bs_list create fail");
		return NULL;
		}
	
	pt->front=0;
	pt->rear=0;
	pt->cur=0;
	pt->max=qmax;
	if(pthread_mutex_init(&pt->lock,NULL)!=0||pthread_cond_init(&pt->NOT_FULL,NULL)!=0||pthread_cond_init(&pt->NOT_EMPTY,NULL)!=0){
		
		perror("pthread mutex related fail");
		return NULL;
		
		}
	
	if((pt->ctids=(pthread_t*)malloc(sizeof(pthread_t)*tmax))==NULL){
		
		perror("ctids init fail");
		return NULL;
		}
	bzero(pt->ctids,sizeof(pthread_t)*tmax);
	//create consumer
	int err;
	int flag;
	for(flag=0;flag<tmin;flag++){
		if((err=pthread_create(&pt->ctids[flag],NULL,consumer_bs,(void*)pt))>0){
			
			printf("pool_init,consumer create fail  err:%s",strerror(err));
			return NULL;
		
		}
		++(pt->thread_alive);
	}
		if((err=pthread_create(&pt->mid,NULL,manager_bs,(void*)pt))>0){
			
			printf("pool_init,manager create fail  err:%s",strerror(err));
			return NULL;
		}
	printf("server start ,step,pool_threads_initializer successfully , pt addr = %p\n",pt);
	return pt;
}
