#ifndef _UART_DEV_H_
#define _UART_DEV_H_

#include "typedef.h"
#include "os/os_api.h"
#include "jiffies.h"
#include "irq.h"
/* #include "jtime.h" */

#define	CONFIG_ENABLE_UART_SEM	1
#define     SET_INTERRUPT   ___interrupt
#define irq_disable(x)  bit_clr_ie(x)
#define irq_enable(x)  bit_set_ie(x)

#ifndef time_after
#define time_after(a,b)  (((long)(b) - (long)(a)) < 0)
#endif

#ifndef time_before
#define time_before(a,b) time_after(b,a)
#endif

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

static inline u32 ut_get_jiffies(void)
{
#if 1
    return jiffies;
#endif
#if 0
    return Jtime_updata_jiffies();
#endif
}

static inline u32 ut_msecs_to_jiffies(u32 msecs)
{
    if (msecs >= 10) {
        msecs /= 10;
    } else if (msecs) {
        msecs = 1;
    }
    return msecs;
}

#if CONFIG_ENABLE_UART_SEM
typedef OS_SEM UT_Semaphore ;
static inline void UT_OSSemCreate(UT_Semaphore *sem, u32 count)
{
    os_sem_create(sem, count);
}
static inline void UT_OSSemPost(UT_Semaphore *sem)
{
    os_sem_post(sem);
}
static inline u32 UT_OSSemPend(UT_Semaphore *sem, u32 timeout)
{
    return os_sem_pend(sem, timeout);
}
static inline void UT_OSSemSet(UT_Semaphore *sem, u32 count)
{
    os_sem_set(sem, count);
}
static inline void UT_OSSemClose(UT_Semaphore *sem)
{

}
static inline void ut_sleep()
{
    os_time_dly(1);
}

#else
typedef volatile u32 UT_Semaphore;
static inline void UT_OSSemCreate(UT_Semaphore *sem, u32 count)
{
    *sem = count;
}
static inline void UT_OSSemPost(UT_Semaphore *sem)
{
    (*sem)++;
}
static inline u32 UT_OSSemPend(UT_Semaphore *sem, u32 timeout)
{
    u32 _timeout = timeout + ut_get_jiffies();
    extern void clr_wdt();
    while (1) {
        if (*sem) {
            (*sem) --;
            break;
        }
        if ((timeout != 0) && time_before(_timeout, ut_get_jiffies())) {
            return -1;
        }
        clr_wdt();
    }
    return 0;
}
static inline void UT_OSSemSet(UT_Semaphore *sem, u32 count)
{
    *sem = count;
}
static inline void UT_OSSemClose(UT_Semaphore *sem)
{

}
static inline void ut_sleep()
{
    extern void clr_wdt();
    clr_wdt();
}
#endif


typedef void (*ut_isr_cbfun)(void *ut_bus, u32 status);
struct uart_platform_data_t {
    u8 tx_pin;                                          ///< As the pin number of the sending pin, it can be selected from the reference gpio.h enumeration. When the pin is empty, fill in -1
    u8 rx_pin;                                          ///< As the pin number of the receiving pin, it can be selected from the reference gpio.h enumeration. When the pin is empty, fill in -1
    void *rx_cbuf;                                      ///< If interrupt DMA reception is used, write the first address of the loop buf, ut interrupt is enabled; if not used, write NULL, no interrupt
    u32 rx_cbuf_size;                                   ///< The size of the loop buf must be several powers of 2. If the loop buf is not used, the value is invalid and can be written as NULL.
    u32 frame_length;                                   ///<The number of bytes that generate RT interrupt. If there is no interrupt, this value is invalid.
    u32 rx_timeout;                                     ///< Time value when OT interrupt is generated, unit ms. If there is no interrupt, this value is invalid.
    ut_isr_cbfun isr_cbfun; 			                ///< The callback function handle of ut interruption. If no callback function is used, NULL is written. If there is no interruption, the handle is invalid.
    void *argv;                                         ///< An extended formal parameter of the callback function of ut interrupt, which can be set by the user. If there is no callback function, this parameter is invalid.
    u32 is_9bit: 1;                                     ///< ut nine-bit mode enable bit, 0: off; 1: enabled
    u32 baud: 24;                                       ///< baud rate of ut
};

/**
 * @brief loop buf structure type definition
 */
typedef struct {
    u8 *buffer;                                         ///<The first address of loop buf
    u32 buf_size;                                       ///<size of loop buf
    u32 buf_in;                                         ///<write offset of loop buf
    u32 buf_out;                                        ///<Read offset of loop buf
} KFIFO;

enum {
    UT_TX = 1,
    UT_RX,
    UT_RX_OT
};

/**
 * @brief The return structure of the ut initialization function, including each function pointer, is for external use
 */
typedef struct {
    ut_isr_cbfun isr_cbfun;                             ///< The callback function handle of ut interruption. If no callback function is used, NULL is written. If there is no interruption, the handle is invalid.
    void *argv;                                         ///< An extended formal parameter of the callback function of ut interrupt, returned here
    void (*putbyte)(char a);                            ///< ut sends a byte
    u8(*getbyte)(u8 *buf, u32 timeout);                 ///< ut receives a byte, buf: byte storage address; timeout: timeout time, unit ms; return 0: failure; return 1: success
    u32(*read)(u8 *inbuf, u32 len, u32 timeout);        ///< ut receives a string, inbuf: the first address where the string is stored; len: pre-reception length; timeout: timeout, unit ms; returns the actual received length
    void (*write)(const u8 *outbuf, u32 len);           ///< ut sends a string, outbuf: the first address of the string; len: the length of the string sent;
    void (*set_baud)(u32 baud);                         ///< ut sets the baud rate, baud: baud rate value
    u32 frame_length;
    u32 rx_timeout;
    KFIFO kfifo;                                        ///< Pointer to the loop buf structure used by ut
    UT_Semaphore  sem_rx;
    UT_Semaphore  sem_tx;
} uart_bus_t;


const uart_bus_t *uart_dev_open(const struct uart_platform_data_t *arg);
u32 uart_dev_close(uart_bus_t *ut);

////////////////////////////////////////////////////////////////////////////////
#endif


