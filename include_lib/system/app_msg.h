#ifndef SYS_APP_MSG_H
#define SYS_APP_MSG_H




//App custom message sending interface
int app_task_put_usr_msg(int msg, int arg_num, ...);

//App message acquisition interface (the block parameter is 0 indicating internal pend, and 1 is returned directly)
void app_task_get_msg(int *msg, int msg_size, int block);

//App button message sending interface
int app_task_put_key_msg(int msg, int value);

//App cleans key message interface
void app_task_clear_key_msg();

#endif

