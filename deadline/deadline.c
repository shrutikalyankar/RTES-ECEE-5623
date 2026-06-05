// https://www.i-programmer.info/programming/cc/13002-applying-c-deadline-scheduling.html?start=1
//

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/syscall.h>
#include <sched.h>
#include <pthread.h>
#include <stdint.h>
#include <string.h>

#include <unistd.h>
#include <sys/syscall.h>

#define MY_CLOCK CLOCK_MONOTONIC_RAW

static struct timespec rtclk_start_time = {0, 0};

//struct sched_attr 
//{
//    uint32_t size;
//    uint32_t sched_policy;
//    uint64_t sched_flags;
//    int32_t sched_nice;
//    uint32_t sched_priority;
//    uint64_t sched_runtime;
//    uint64_t sched_deadline;
//    uint64_t sched_period;
//};

//int sched_setattr(pid_t pid, const struct sched_attr *attr, unsigned int flags) 
//{
//    return syscall(__NR_sched_setattr, pid, attr, flags);
//}

void * threadA(void *p) 
{
    int use_fifo = *(int *)p;
    if(use_fifo)
    {
        struct sched_param param;
        param.sched_priority = 99;
        sched_setscheduler(0, SCHED_FIFO, &param);        
    }

    else{
        struct sched_attr attr = 
        {
            .size = sizeof (attr),
            .sched_policy = SCHED_DEADLINE,
            .sched_runtime = 10 * 1000 * 1000,
            .sched_period = 2 * 1000 * 1000 * 1000,
            .sched_deadline = 11 * 1000 * 1000
        };

        sched_setattr(0, &attr, 0);
    }

    for (int i = 0;i<10;i++) 
    { 
        clock_gettime(MY_CLOCK, &rtclk_start_time);
        printf("Time is %ld sec and %ld nanosec\n", rtclk_start_time.tv_sec, rtclk_start_time.tv_nsec);
        fflush(0);
        sched_yield();
    };
}


int main(int argc, char** argv) 
{
    pthread_t pthreadA;
    int use_fifo = 0;

    if(argc > 1 && strcmp(argv[1], "fifo") == 0)
        use_fifo = 1;

    pthread_create(&pthreadA, NULL, threadA, (void *)&use_fifo);
    pthread_exit(0);
    return (EXIT_SUCCESS);
}
