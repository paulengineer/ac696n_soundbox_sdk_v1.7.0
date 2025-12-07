#ifndef   OS_API_H
#define   OS_API_H


#ifdef __cplusplus
extern "C"
{
#endif




#include "generic/typedef.h"
//#include "generic/list.h"
#include "os/os_cpu.h"
#include "os/os_error.h"
#include "os/os_type.h"



#define Q_MSG           0x100000
#define Q_EVENT         0x200000
#define Q_CALLBACK      0x300000
#define Q_USER          0x400000

#define  OS_DEL_NO_PEND               0u
#define  OS_DEL_ALWAYS                1u

#define  OS_TASK_DEL_REQ           0x01u
#define  OS_TASK_DEL_RES           0x02u
#define  OS_TASK_DEL_OK            0x03u


#define  OS_TASK_SELF        (char *)0x1
#define  OS_TASK_FATHER      (char *)0x2


#define OS_MSG_KEY          1
#define OS_MSG_TOUCH        2
#define OS_MSG_EVENT        3
#define OS_MSG_CALLBACK     4
#define OS_MSG_DEL_REQ      5
#define OS_MSG_MSG          6


/*struct os_msg {
    int type;
    int msg;
    int err;
    u8 deleted;
    char ref;
    OS_SEM   sem;
    OS_MUTEX mutex;
    struct list_head entry;
    u32 data[0];
};*/

/*struct os_msg_callback {
    struct os_msg msg;
    u8 argc;
    u8 sync;
    u8 arg_exp;
    int argv[8];
    void *function;
};*/

#ifdef CONFIG_CPU_BR25
void *os_init();
#else
void os_init();
#endif
void os_start(void);
void os_init_tick(int);

/* --------------------------------------------------------------------------*/
/**
 * @brief:Create task
 *
 *@Param task: task callback function
 *@Param p_arg: Parameters passed to the task callback function
 *@Param prio: the priority of the task
 *@Param stksize: task stack size, unit (u32)
 *@Param qsize: Queue size of the task, unit (byte)
 *@Param name: task name
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_task_create(void (*task)(void *p_arg),
                   void *p_arg,
                   u8 prio,
                   u32 stksize,
                   int qsize,
                   const char *name);


/* --------------------------------------------------------------------------*/
/**
 * @brief: Get the current task name
 *
 *@Returns: current task name
 */
/* ----------------------------------------------------------------------------*/
const char *os_current_task();

/* --------------------------------------------------------------------------*/
/**
 * @brief: Delete tasks
 *
 *@Param name: task name
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_task_del_req(const char *name);

/* --------------------------------------------------------------------------*/
/**
 * @brief: In response to the task deletion request, the marked resource has been released and the current task can be deleted.
 *
 *@Param name: task name, the task itself can use OS_TASK_SELF
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_task_del_res(const char *name);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Delete tasks
 *
 *@Param name: task name
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_task_del(const char *name);


/* --------------------------------------------------------------------------*/
/**
 * @brief: Delay. This function cannot be called when interrupting the function or turning off the system's total interrupt.
 *
 *@Param time_tick: delay time
 */
/* ----------------------------------------------------------------------------*/
void os_time_dly(int time_tick);


/* --------------------------------------------------------------------------*/
/**
 * @brief:Send Q_USER type taskq
 *
 *@Param name: task name
 *@Param argc: The number of parameters passed in later. The maximum number of parameters sent is limited to 8 int types
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_taskq_post(const char *name, int argc, ...);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Query taskq in a non-blocking way
 *
 *@Param argc: Maximum obtainable queue length, unit (int)
 *@Param argv: The buf that stores the queue
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_taskq_accept(int argc, int *argv);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Obtain taskq in blocking way
 *
 *@Param fmt: reserved, pass NULL
 *@Param argv: The buf that stores the queue
 *@Param argc: Maximum obtainable queue length, unit (int)
 *@Param tick: blocking duration, 0 means blocking all the time
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_taskq_pend(const char *fmt, int *argv, int argc);
int os_task_pend(const char *fmt, int *argv, int argc);
int __os_taskq_pend(int *argv, int argc, int tick);



/* --------------------------------------------------------------------------*/
/**
 * @brief: Send taskq of specified type
 *
 *@Param name: task name
 *@Param type:queue type
 *@Param argc: The number of parameters passed in later
 *@Param argv
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_taskq_post_type(const char *name, int type, int argc, int *argv);


/* --------------------------------------------------------------------------*/
/**
 * @brief: Send taskq of Q_MSG type
 *
 *@Param name: task name
 *@Param argc: the number of following parameters
 *@Param...
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_taskq_post_msg(const char *name, int argc, ...);


/* --------------------------------------------------------------------------*/
/**
 * @brief: Send taskq of Q_EVENT type
 *
 *@Param name: task name
 *@Param argc: the number of following parameters
 *@Param...
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_taskq_post_event(const char *name, int argc, ...);


/* --------------------------------------------------------------------------*/
/**
 * @brief: Delete the specified type of taskq
 *
 *@Param name: task name
 *@Param type: type of taskq
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_taskq_del_type(const char *name, int type);
int os_taskq_del(const char *name, int type);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Clear all taskq
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_taskq_flush();

/* --------------------------------------------------------------------------*/
/**
 * @brief: Create a semaphore
 *
 *@Param sem: semaphore
 *@Param int: initial count value
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_sem_create(OS_SEM *, int);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Query the semaphore in a non-blocking way
 *
 *@Param sem: semaphore
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_sem_accept(OS_SEM *);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Obtain the semaphore in blocking way
 *
 *@Param sem: semaphore
 *@Param timeout: waiting time, 0 means waiting forever
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_sem_pend(OS_SEM *, int timeout);

/* --------------------------------------------------------------------------*/
/**
 * @brief: send semaphore
 *
 *@Param sem: semaphore
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_sem_post(OS_SEM *);

/* --------------------------------------------------------------------------*/
/**
 * @brief:Semaphore deletion
 *
 *@Param sem: semaphore
 *@Param block: reserved
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_sem_del(OS_SEM *, int block);

/* --------------------------------------------------------------------------*/
/**
 * @brief: semaphore settings
 *
 *@Param sem: semaphore
 *@Param cnt: count value
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_sem_set(OS_SEM *, u16 cnt);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Whether the semaphore type is queueQUEUE_TYPE_COUNTING_SEMAPHORE
 *
 *@Param: true: semaphore matches, fail: semaphore does not match
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_sem_valid(OS_SEM *);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Determine whether the semaphore is available
 *
 *@Param sem: semaphore
 *
 *@Returns: available quantity
 */
/* ----------------------------------------------------------------------------*/
int os_sem_query(OS_SEM *);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Create a mutex
 *
 *@Param mutex: mutex
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_mutex_create(OS_MUTEX *);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Query the mutex in a non-blocking way
 *
 *@Param mutex:mutex
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_mutex_accept(OS_MUTEX *);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Query mutex in blocking mode
 *
 *@Param mutex:mutex
 *@Param timeout: waiting time, 0 means waiting forever
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_mutex_pend(OS_MUTEX *, int timeout);

/* --------------------------------------------------------------------------*/
/**
 * @brief: send an exclusive
 *
 *@Param mutex:mutex
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_mutex_post(OS_MUTEX *);

/* --------------------------------------------------------------------------*/
/**
 * @brief: delete the exclusive
 *
 *@Param mutex:mutex
 *@Param block: reserved
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_mutex_del(OS_MUTEX *, int block);

/* --------------------------------------------------------------------------*/
/**
 * @brief: Whether the mutex type is queueQUEUE_TYPE_MUTEX
 *
 *@Param: true: mutex matches, fail: mutex does not match
 *
 *@Returns: error code
 */
/* ----------------------------------------------------------------------------*/
int os_mutex_valid(OS_MUTEX *);

/*struct os_msg *os_message_create(int size);

int os_message_receive(struct os_msg **msg, int block_time);

int os_message_send(const char *task_name, struct os_msg *msg, int msgflg);

int os_message_delete(struct os_msg *msg);*/



int os_q_create(OS_QUEUE *pevent, /*void **start, */QS size);

int os_q_del(OS_QUEUE *pevent, u8 opt);

int os_q_flush(OS_QUEUE *pevent);

int os_q_pend(OS_QUEUE *pevent, int timeout, void *msg);

int os_q_post(OS_QUEUE *pevent, void *msg);

int os_q_query(OS_QUEUE *pevent);

int os_q_valid(OS_QUEUE *pevent);

int task_queue_post_event(const char *name, void *data, int len);

#ifdef __cplusplus
}
#endif
#endif
