#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>


#include "POSIX_Timer.h"



/*

APICalls used in this code
* int clock_gettime(clockid_t clk_id, struct timespec *tp);
* int clock_nanosleep(clockid_t clock_id, int flags, const struct timespec *request, struct timespec *remain);
* int timer_create(clockid_t clockid, struct sigevent *sevp, timer_t *timerid); // ret 0 on succ, -1 and set errno on fail.
* int timer_settime(timer_t timerid, int flags, const struct itimerspec *restrict new_value, struct itimerspec *_Nullable restrict old_value);
* int timer_delete(timer_t timerid); 



*/

#define MS_PER_S (1000u)
#define NS_PER_S (1000000000u)

static const int          CLOCK_ID = CLOCK_MONOTONIC;



typedef struct thread_timer{
    struct sigevent    sev;
    struct itimerspec  itimerspec;
    timer_t            timer_id;
    timer_thread_func  thread_func;
} thread_timer_t;

static thread_timer_t thread_timer = { 0 };

typedef void (* sigval_notify_function)(void*);

static void sigev_notify_function1(void * param){
    thread_timer.thread_func(param);
}

bool thread_timer_init(unsigned int interval_ms, timer_thread_func timer_fcn, void *timer_fcn_arg){
    struct timespec start_time = { 0 };
    if ( interval_ms == 0 ){
        fprintf(stderr, "Unsupported timer period (must be non-zero)\n");
        return false;
    }
    
    if ( clock_gettime(CLOCK_ID, &start_time) != 0 ){
        fprintf(stderr, "Error %d (%s) getting CLOCK_MONOTONIC time\n", errno, strerror(errno));
        return false;
    }

    thread_timer.itimerspec.it_interval.tv_sec  = (interval_ms / MS_PER_S);
    thread_timer.itimerspec.it_interval.tv_nsec = (interval_ms % MS_PER_S) * 1000000u;
    timespec_add(&thread_timer.itimerspec.it_value, &start_time, &thread_timer.itimerspec.it_interval);


    thread_timer.sev.sigev_notify          = SIGEV_THREAD;
    thread_timer.sev.sigev_value.sival_ptr = timer_fcn_arg; //= &td; //TODO! {a void* to the struct passed as arg to sigev_notify_function}
    thread_timer.sev.sigev_notify_function = &sigev_notify_function1;  //= timer_thread {typeof(void (union sigval))  };


    if ( timer_create(CLOCK_ID, &thread_timer.sev, &thread_timer.timer_id) != 0){
        fprintf(stderr, "Error %d (%s) creating timer!\n", errno, strerror(errno));
        return false;
    }
    
    struct timespec sleep_time = { 0 };
    sleep_time.tv_sec          = 2;
    sleep_time.tv_nsec         = 1000000;
    
    //result = run_timer_test(clock_id, timer_id, TIMER_PERIOD_MS, &sleep_time, &td);
    if ( timer_delete(thread_timer.timer_id) != 0 ){
        fprintf(stderr, "Error %d (%s) deleting timer\n", errno, strerror(errno));
        return false;
    }
    
    return true;
}


bool timer_arm(){
    // timer_settime API call
    // int timer_settime(timer_t timerid,
    //                   int flags,
    //                   const struct itimerspec *restrict new_value,
    //                   struct itimerspec *_Nullable restrict old_value);
    if ( timer_settime(thread_timer.timer_id, TIMER_ABSTIME, &thread_timer.itimerspec, NULL) != 0 ){
        fprintf(stderr, "Error %d (%s) setting timer\n", errno, strerror(errno));
        return false;
    }
    return true;
}

bool timer_disarm(){
    
}



/*
bool run_timer_test( int clock_id, timer_t timer_id,
                     unsigned int timer_period_ms,
                     const struct timespec *sleep_time)
{
    bool success = false;

    
    if ( setup_timer(clock_id, timer_id, timer_period_ms, &start_time) ){
        struct timespec abs_time = { 0 };
        float sleep_seconds = timespec_to_seconds(sleep_time);
        printf("Sleeping for %f seconds while timer is running once every %u ms\n",
               sleep_seconds, timer_period_ms);
        timespec_add(&abs_time, &start_time, sleep_time);
        if ( clock_nanosleep(clock_id, TIMER_ABSTIME, &abs_time, NULL) != 0 ){
            fprintf(stderr, "clock_nanosleep interrupted with errno %d (%s)\n", errno, strerror(errno));
        }
    }
    
    return success;
    
}
*/


/*
API Struct:
       #include <signal.h>

       struct sigevent {
           int             sigev_notify;  // Notification type 
           int             sigev_signo;   // Signal number 
           union sigval    sigev_value;   // Data passed with notification 

           typeof(void (union sigval))  *sigev_notify_function;  // Notification function (SIGEV_THREAD) 
           pthread_attr_t *sigev_notify_attributes;              // Notification attributes 

           // Linux only:
           pid_t           sigev_notify_thread_id;               // ID of thread to signal (SIGEV_THREAD_ID) 
       };

       union sigval {                     // Data passed with notification 
           int             sival_int;     // Integer value 
           void           *sival_ptr;     // Pointer value 
       };
*/
