#ifndef SYS_TIMER_H
#define SYS_TIMER_H


#include "typedef.h"
#include "generic/list.h"


struct static_sys_timer {
    void (*func)(void *priv);
    void *priv;
    u32 msec;
    u32 jiffies;
};

struct sys_usec_timer {
    void (*func)(void *priv);
    void *priv;
    const char *owner;
    struct sys_cpu_timer *timer;
};


#define SYS_HI_TIMER_ADD(_func, _priv, _msec) \
	static struct static_sys_timer hi_timer sec(.hi_timer) = { \
		.func = _func, \
		.priv = _priv, \
		.msec = _msec, \
	}

extern struct static_sys_timer static_hi_timer_begin[];
extern struct static_sys_timer static_hi_timer_end[];

#define list_for_each_static_hi_timer(p) \
	for (p=static_hi_timer_begin; p<static_hi_timer_end; p++)



struct sys_cpu_timer {
    u8 busy;
    void *priv;
    void (*set)(u32 usec);
    void (*unset)();
};

#define DEFINE_SYS_CPU_TIMER(t) \
    struct sys_cpu_timer t sec(.sys_cpu_timer);

#define REGISTER_SYS_CPU_TIMER(t) \
    struct sys_cpu_timer t sec(.sys_cpu_timer)


extern struct sys_cpu_timer sys_cpu_timer_begin[];
extern struct sys_cpu_timer sys_cpu_timer_end[];

#define list_for_each_cpu_usec_timer(p) \
    for (p = sys_cpu_timer_begin; p < sys_cpu_timer_end; p++)


/*
 * System Timer
 */

//*------------------------------------------------------------------------------------------*/
/**@brief sys_timer scheduled scan to add interface
   @param
			priv: private parameter
			func: scheduled scan callback function
			msec: timing time, unit: milliseconds
   @return the id number assigned by the timer
   @note 1. The system will enter low power consumption and the beat will not be lost.
   			2. sys_timer is provided by the systimer thread as a time base and belongs to the synchronization interface.
			In other words, in which thread is the sys_timer added, the timing time base has arrived?
			The systimer thread will send an event to notify the corresponding add thread to respond (the callback function is executed)
			3. Use in pairs with sys_timer_del
*/
/*----------------------------------------------------------------------------*/
u16 sys_timer_add(void *priv, void (*func)(void *priv), u32 msec);
//*------------------------------------------------------------------------------------------*/
/**@brief sys_timer scheduled scan and delete interface
   @param
			id:id number assigned by sys_timer_add
   @return
   @note 1. Use in pairs with sys_timer_add
*/
/*----------------------------------------------------------------------------*/
void sys_timer_del(u16);
//*------------------------------------------------------------------------------------------*/
/**@brief sys_timer timeout increase interface
   @param
			priv: private parameter
			func: scheduled scan callback function
			msec: timing time, unit: milliseconds
   @return the id number assigned by the timer
   @note 1. The system will enter low power consumption and the beat will not be lost.
   			2. sys_timerout is provided by the systimer thread as a time base and is a synchronization interface.
			In other words, in which thread add sys_timerout, the timing time base has arrived
			The systimer thread will send an event to notify the corresponding add thread to respond (the callback function is executed)
			3. The timeout callback will only be executed once
			4. Use in pairs with sys_timerout_del
*/
/*----------------------------------------------------------------------------*/
u16 sys_timeout_add(void *priv, void (*func)(void *priv), u32 msec);
//*------------------------------------------------------------------------------------------*/
/**@brief sys_timer timeout deletion interface
   @param
			id:id number assigned by sys_timerout_add
   @return
   @note 1. Use in pairs with sys_timerout_add
*/
/*----------------------------------------------------------------------------*/
void sys_timeout_del(u16);
//*------------------------------------------------------------------------------------------*/
/**@brief sys_timer timer reset
   @param
			id: ID number assigned by sys_timer
   @return
   @note 1. Re-time after reset
*/
/*----------------------------------------------------------------------------*/
void sys_timer_re_run(u16 id);
//*------------------------------------------------------------------------------------------*/
/**@brief sys_timer timer settings private parameters
   @param
			id: ID number assigned by sys_timer
			priv: private parameter
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
void sys_timer_set_user_data(u16 id, void *priv);

//*------------------------------------------------------------------------------------------*/
/**@brief sys_timer timer gets private parameters
   @param
			id: ID number assigned by sys_timer
   @return Returns the private parameters when adding
   @note Note: If the private parameters are reset through sys_timer_set_user_data, the set private parameters will be returned.
*/
/*----------------------------------------------------------------------------*/
void *sys_timer_get_user_data(u16 id);

// void sys_timer_schedule();
/*-----------------------------------------------------------*/

/*
 * System Usec Timer
 */
int sys_timer_modify(u16 id, u32 msec);

int sys_usec_timer_add(void *priv, void (*func)(void *priv), u32 usec);

void sys_usec_timer_schedule(struct sys_cpu_timer *);

void sys_usec_timer_set(int _t, u32 usec);

void sys_usec_timer_del(int);

void sys_timer_dump_time(void);

u32 sys_timer_get_ms(void);

/*-----------------------------------------------------------*/

/*
 * Usr Timer
 */

void usr_timer_schedule();

//*------------------------------------------------------------------------------------------*/
/**@brief usr_timer scheduled scan to add interface
   @param
			priv: private parameter
			func: scheduled scan callback function
			msec: timing time, unit: milliseconds
			priority: priority, range: 0/1
   @return the id number assigned by the timer
   @note 1. The parameter priority of usr_timer is 1. Using this type of timer, the system cannot enter low power consumption.
    		2. The parameter priority of usr_timer is 0. When using this type of timer, the system will ignore the beat due to low power consumption. The beat will not be lost, but the period will change.
			3. usr_timer is an asynchronous interface. The scan function registered during add will be called when the time base in the hardware timer expires.
			4. Corresponding release interface usr_timer_del
*/
/*----------------------------------------------------------------------------*/
u16 usr_timer_add(void *priv, void (*func)(void *priv), u32 msec, u8 priority);
//*------------------------------------------------------------------------------------------*/
/**@brief usr_timer timeout increase interface
   @param
			priv: private parameter
			func: timeout callback function
			msec: timing time, unit: milliseconds
			priority: priority, range: 0/1
   @return the id number assigned by the timer
   @note 1. The parameter priority of usr_timerout is 1. Using this type of timer, the system cannot enter low power consumption.
    		2. The parameter priority of usr_timerout is 0. When using this type of timer, the system will ignore the beat due to low power consumption. The beat will not be lost, but the period will change.
			3. usr_timerout is an asynchronous interface. The scan function registered during add will be called when the time base in the hardware timer expires.
			4. Corresponding release interface usr_timerout_del
			4. The timeout callback will only be executed once
*/
/*----------------------------------------------------------------------------*/
u16 usr_timeout_add(void *priv, void (*func)(void *priv), u32 msec, u8 priority);

//*------------------------------------------------------------------------------------------*/
/**@brief usr_timer modify the scheduled scan time interface
   @param
			id: ID number assigned when usr_timer_add
			msec: timing time, unit: milliseconds
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int usr_timer_modify(u16 id, u32 msec);
//*------------------------------------------------------------------------------------------*/
/**@brief usr_timerout modify the timeout interface
   @param
			id: ID number assigned when usr_timerout_add
			msec: timing time, unit: milliseconds
   @return
   @note
*/
/*----------------------------------------------------------------------------*/
int usr_timeout_modify(u16 id, u32 msec);
//*------------------------------------------------------------------------------------------*/
/**@brief usr_timer delete interface
   @param
			id: ID number assigned when usr_timer_add
   @return
   @note Note that it is used in pairs with usr_timer_add
*/
/*----------------------------------------------------------------------------*/
void usr_timer_del(u16 id);
//*------------------------------------------------------------------------------------------*/
/**@brief usr_timeout delete interface
   @param
			id: ID number assigned when usr_timerout_add
   @return
   @note Note that it is used in pairs with usr_timerout_add
*/
/*----------------------------------------------------------------------------*/
void usr_timeout_del(u16 id);

//*------------------------------------------------------------------------------------------*/
/**@brief usr_time output debugging information
   @param

   @return
   @note 1. Available during debugging
   			2. The IDs and times (msec) of all added timers will be output.
*/
/*----------------------------------------------------------------------------*/
void usr_timer_dump(void);
/*-----------------------------------------------------------*/

/*
 * For Compatible
 */
#define sys_hi_timer_schedule()\
    usr_timer_schedule()

#define sys_hi_timer_add(a, b, c)\
    usr_timer_add(a, b, c, 1)

#define sys_hi_timeout_add(a, b, c)\
    usr_timeout_add(a, b, c, 1)

#define sys_hi_timer_modify(a, b)\
    usr_timer_modify(a, b)

#define sys_hi_timeout_modify(a, b)\
    usr_timeout_modify(a, b)

#define sys_hi_timer_del(a)\
    usr_timer_del(a)

#define sys_hi_timeout_del(a)\
    usr_timeout_del(a)

#define sys_s_hi_timer_add(a, b, c)\
    usr_timer_add(a, b, c, 0)

#define sys_s_hi_timerout_add(a, b, c)\
    usr_timeout_add(a, b, c, 0)

#define sys_s_hi_timer_modify(a, b)\
    usr_timer_modify(a, b)

#define sys_s_hi_timeout_modify(a, b)\
    usr_timeout_modify(a, b)

#define sys_s_hi_timer_del(a)\
    usr_timer_del(a)

#define sys_s_hi_timeout_del(a)\
    usr_timeout_del(a)


#endif


