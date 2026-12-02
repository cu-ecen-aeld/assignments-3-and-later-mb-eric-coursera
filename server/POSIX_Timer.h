#ifndef __POSIX_TIMER_H
#define __POSIX_TIMER_H


#define NS_IN_SEC (1000000000L)


typedef void* (* timer_thread_func)(void*);


struct timer_configuration{
    unsigned int      interval_ms;
    timer_thread_func timer_fcn;
};


bool thread_timer_init(unsigned int interval_ms, timer_thread_func timer_fcn, void *timer_fcn_arg);


static inline void timespec_diff_before_after(struct timespec *result,
                                              const struct timespec *ts_start,
                                              const struct timespec *ts_end)
{
    result->tv_sec = ts_end->tv_sec - ts_start->tv_sec;

    if (ts_end->tv_nsec < ts_start->tv_nsec){
        result->tv_nsec = NS_IN_SEC - ts_start->tv_nsec + ts_end->tv_nsec;
        result->tv_sec--;
    }
    else{
        result->tv_nsec = ts_end->tv_nsec - ts_start->tv_nsec;
    }
}

static inline void seconds_to_timespec(struct timespec *result, const float seconds)
{
    float nanoseconds;
    result->tv_sec = (time_t) seconds;
    nanoseconds = seconds - result->tv_sec;
    result->tv_nsec = (long) (nanoseconds * NS_IN_SEC);
}

static inline float timespec_to_seconds(const struct timespec *ts)
{
    return ts->tv_sec + (((float)ts->tv_nsec) / NS_IN_SEC);
}

static inline void timespec_diff(struct timespec *result,
                                 const struct timespec *time1,
                                 const struct timespec *time2)
{
    if ( timespec_to_seconds(time2) >= timespec_to_seconds(time1) ){
        timespec_diff_before_after(result, time1, time2);
    }
    else{
        timespec_diff_before_after(result, time2, time1);
    }
}

static inline void timespec_add(struct timespec *result,
                                const struct timespec *ts1,
                                const struct timespec *ts2){
    result->tv_sec  = ts1->tv_sec  + ts2->tv_sec;
    result->tv_nsec = ts1->tv_nsec + ts2->tv_nsec;
    if ( result->tv_nsec > NS_IN_SEC ){
        result->tv_nsec -= NS_IN_SEC;
        result->tv_sec++;
    }
}

#endif //__THREAD_TIMER_H
