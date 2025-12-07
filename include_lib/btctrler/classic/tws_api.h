#ifndef TWS_API_H
#define TWS_API_H

#include "typedef.h"

#include "classic/tws_event.h"
#include "classic/tws_local_media_sync.h"
#include "classic/tws_data_trans.h"

#define TWS_ROLE_MASTER   			0
#define TWS_ROLE_SLAVE    			1

/*
 *tws status
 */
#define TWS_STA_SIBLING_DISCONNECTED        0x00000001      //Tws not connected
#define TWS_STA_SIBLING_CONNECTED           0x00000002      //Tws is connected
#define TWS_STA_PHONE_DISCONNECTED          0x00000004      //Phone not connected
#define TWS_STA_PHONE_CONNECTED             0x00000008      //Phone is connected
#define TWS_STA_ESCO_OPEN                   0x00000010      //on the phone
#define TWS_STA_SBC_OPEN                    0x00000020      //Playing song
#define TWS_STA_MONITOR_START               0x00000040      //Tws slave starts monitoring mobile phone link
#define TWS_STA_LOCAL_TWS_OPEN              0x00000080      //Turn on local tws
#define TWS_STA_ESCO_OPEN_LINK              0x00000100      //On the phone, create link

#define TWS_SYNC_CALL_TX                1
#define TWS_SYNC_CALL_RX                2

struct tws_sync_call {
    int uuid;
    void (*func)(int priv, int err);
    const char *task_name;
};

extern const struct tws_sync_call  tws_sync_call_begin[];
extern const struct tws_sync_call  tws_sync_call_end[];

#define list_for_each_tws_sync_call(p) \
    for (p = tws_sync_call_begin; p < tws_sync_call_end; p++)


#define TWS_SYNC_CALL_REGISTER(sync_call) \
    static const struct tws_sync_call __tws_##sync_call sec(.tws_sync_call)


#define TWS_FUNC_ID(a, b, c, d)     (((a) << 24) | ((b) << 16) | ((c) << 8) | (d))

typedef void (*tws_func_t)(void *data, u16 len, bool rx);

struct tws_func_stub {
    u32 func_id;
    tws_func_t func;        //call from irq
};

#define REGISTER_TWS_FUNC_STUB(stub) \
    static const struct tws_func_stub stub sec(.tws_func_stub)

extern const struct tws_func_stub tws_func_stub_begin[];
extern const struct tws_func_stub tws_func_stub_end[];

static inline tws_func_t tws_function_get_by_id(u32 id)
{
    const struct tws_func_stub *p;

    for (p = tws_func_stub_begin; p < tws_func_stub_end; p++) {
        if (p->func_id == id) {
            return p->func;
        }
    }
    return NULL;
}

static inline void tws_function_call_by_id(u32 id, void *data, u16 len, bool rx)
{
    const struct tws_func_stub *p;

    for (p = tws_func_stub_begin; p < tws_func_stub_end; p++) {
        if (p->func_id == id) {
            p->func(data, len, rx);
            break;
        }
    }
}


/*
 *Search tws devices by search code
 */
int tws_api_search_sibling_by_code(u16 code, int timeout_ms);

/*
 *Open to be discoverable, connectable, and searchable by mobile phones and tws
 */
int tws_api_wait_pair_by_code(u16 code, const char *name, int timeout_ms);
int tws_api_wait_pair_by_ble(u16 code, const char *name, int timeout_ms);

int tws_api_wait_tws_pair(int code, const char *name);

int tws_api_wait_phone_pair(int code, const char *name);


int tws_wait_tws_pair(u16 code, const char *name);

int tws_wait_phone_pair(u16 code, const char *name);


/*
 *Canceled to be discoverable, connectable, and searchable by tws
 */
int tws_api_cancle_wait_pair();



/*
 *Search and connect to paired tws
 *timeout: unit ms, 0 means no timeout
 *Return value: 0: function call successful
 */
int tws_api_create_connection(int timeout);


/*
 *Cancel the search for paired tws
 */
int tws_api_cancle_create_connection();


/*
 *It can be discovered and connected when opened, and can be connected by mobile phones and paired tws
 */
int tws_api_wait_connection();


/*
 *Disconnect tws direct connection
 *reason: reason for disconnection
 */
int tws_api_detach(enum tws_detach_reason reason);

/*
 *Get master-slave, the result is unreliable when playing songs or making phone calls, please do not call it
 */
int tws_api_get_role();

/*
 *Get the status of tws connection
 *Return value: See top TWS_STA_**for details
 */
int tws_api_get_tws_state();

/*
 *Set tws counterparty address
 */
int tws_api_set_sibling_addr(u8 *addr);

/*
 *Get the tws counterparty address
 */
int tws_api_get_sibling_addr(u8 *addr);


/*
 *Get tws local address
 */
int tws_api_get_local_addr(u8 *addr);

/*
 *Send the unpairing command to the other party. After success, the TWS_EVENT_REMOVE_PAIRS event will be received.
 */
int tws_api_remove_pairs();


/*
 *Set local audio channel
 *'L': left channel
 *'R': right channel
 *'U': binaural merge
 */
void tws_api_set_local_channel(char channel);

/*
 *Get local audio channel
 */
char tws_api_get_local_channel();

/*
 *Through uuid, master and slave call the same function synchronously
 */
int tws_api_sync_call_by_uuid(int uuid, int priv, int delay_ms);

/*
 *tws data sending function, requires len <= 512
 */
int tws_api_send_data_to_sibling(void *data, u16 len, u32 func_id);

int tws_api_send_data_to_slave(void *data, int len, u32 func_id);

int tws_profile_init();
int tws_profile_exit();



int tws_api_connect_in_esco();
int tws_api_cancle_connect_in_esco();

/*
 *Enable automatic master-slave switching between ears
 */
void tws_api_auto_role_switch_enable();

/*
 *Turn off automatic master-slave switching between ears
 */
void tws_api_auto_role_switch_disable();

int tws_api_get_low_latency_state();

int tws_api_low_latency_enable(bool enable);


void tws_api_set_quick_connect_addr(u8 *addr);

u8 *tws_api_get_quick_connect_addr();

void tws_api_common_addr_en(u8 en);

void tws_api_pair_all_way(u8 en);

int tws_api_power_saving_mode_enable();

int tws_api_power_saving_mode_disable();

int tws_api_enter_pure_monitor_mode();

void tws_try_connect_disable(void);

extern void tws_conn_switch_role();
#endif
