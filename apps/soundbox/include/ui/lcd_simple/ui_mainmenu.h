#ifndef __UI_MAINMENU_H__
#define __UI_MAINMENU_H__

#define AUTORUNTIMEMAX      10
#define TASKTOTLE           24		//total number of tasks
#define SCREENSHOWTASKSUM   5		//The task icon to be displayed on the screen
//#define SHOWTASKSUM 8 //Total number of task icons to be displayed

typedef struct {
    u8  taskname[16]; //Task name
    u16 bmpID;		  //The icon displayed on the main interface for this task
    u16 strID;		  //The string displayed on the main interface of this task
    u8  showflag;	  //Identifies whether the task explicitly displays the task icon
} TASKSTRUCT;

extern const TASKSTRUCT taskbuf[TASKTOTLE];
extern u8 taskshow[TASKTOTLE];

u8 UI_mainmenu(s8 apprun);
void findtaskexist(u8 tasksum);
#endif
