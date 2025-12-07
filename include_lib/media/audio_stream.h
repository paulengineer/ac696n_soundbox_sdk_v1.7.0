#ifndef AUDIO_STREAM_H
#define AUDIO_STREAM_H

#include "generic/includes.h"
#include "media/audio_base.h"


// Data flow ioctrl command
#define AUDIO_STREAM_IOCTRL_CMD_CHECK_ACTIVE		(1) // Check if the data stream is active


struct audio_stream_entry;
struct audio_frame_copy;


/*
 *Transmission content in the data stream
 */
struct audio_data_frame {
    u8 channel;				// Number of channels
    u16 stop : 1;			// Data flow stop flag
    u16 data_sync : 1;		// Data stream synchronization flag
    u16 no_subsequent : 1;	// 1 No further execution of subsequent data flow; 0 Normal execution
    u32 sample_rate;		// Sampling rate
    u16 offset;             // data offset
    u16 data_len;			// Data length
    s16 *data;				// Data address
};


/*
 *Data flow
 *Multiple data flow nodes form a data flow
 */
struct audio_stream {
    struct audio_stream_entry *entry;	// data flow node
    void *priv;							// Resume private parameters
    void (*resume)(void *priv);			// Activate callback interface
};


/*
 *Data flow group
 *Used to concatenate multiple data streams, and process each data stream in sequence when calling resume/clear and other operations.
 *For example, the last node of data stream stream0 is entry0_n, and the last node of data stream 1 is entry1_n.
 *Add these two data streams to the group test_group
 *audio_stream_group_add_entry(&test_group, &entry0_n);
 *audio_stream_group_add_entry(&test_group, &entry1_n);
 *The first node of another data stream streamX is entryX_0, associate the group to the streamX data stream
 *entryX_0.group = &test_group;
 *Then calling the resume in streamX will call the resume of stream0 and stream1 in sequence.
 */
struct audio_stream_group {
    struct audio_stream_entry *entry;	// data flow node
};

/*
 *Data flow node
 *The data flow nodes are connected in series, and the data is passed backwards in sequence.
 */
struct audio_stream_entry {
    u8  pass_by;    // 1-Synchronization processing (that is, the buf passed later is the buf passed in from the upper layer);
    // 0-Asynchronous processing (data is stored in other buf and then transmitted later)
    u8  remain;		// 1 The last data output was not completed. 0 The last data output is completed
    u16 offset;		// Data offset during synchronization
    struct audio_stream *stream;		// data flow to which it belongs
    struct audio_stream_entry *input;	// Previous node
    struct audio_stream_entry *output;	// next node
    struct audio_stream_entry *sibling;	// Data flow node linked list in data flow group
    struct audio_stream_group *group;	// data flow group node
    struct audio_frame_copy *frame_copy;	// data branch node
    int (*prob_handler)(struct audio_stream_entry *,  struct audio_data_frame *in);	// preprocessing
    int (*data_handler)(struct audio_stream_entry *,  struct audio_data_frame *in,
                        struct audio_data_frame *out);					// Data processing
    void (*data_process_len)(struct audio_stream_entry *,  int len);	// The subsequent stage returns the data length used
    void (*data_clear)(struct audio_stream_entry *);					// Clear node data
    int (*ioctrl)(struct audio_stream_entry *, int cmd, int *param);	// nodeioctrl
};

/*
 *Data flow branch
 *Supports one pass to multiple (branch) function, and automatically generates struct audio_frame_copy internally to handle multiple branches
 *How many spaces will be applied for as many branches as there are, and the data will be copied to the corresponding branch spaces and then transferred later.
 */
struct audio_frame_copy {
    struct list_head head;				// linked list. Used to connect various branches
    struct audio_data_frame frame;		// Save the transmission content of the upper layer
    struct audio_stream_entry entry;	// Connect to upper-layer nodes
};



/*
*********************************************************************
*Audio Stream Open
*Description: Create a data stream
*Arguments: *private parameters of resume callback
*The callback function when the resume module wakes up the data stream
*Return: data stream handle
*Note(s): None.
*********************************************************************
*/
struct audio_stream *audio_stream_open(void *priv, void (*resume)(void *priv));

/*
*********************************************************************
*Audio Stream Add First
*Description: Add the first data flow node
*Arguments: *stream data stream handle
**entry data flow node handle
*Return: None.
*Note(s): The first node is generally the decoding output
*********************************************************************
*/
void audio_stream_add_first(struct audio_stream *stream,
                            struct audio_stream_entry *entry);

/*
*********************************************************************
*Audio Stream Add Head
*Description: Insert the node after the first node of the data stream
*Arguments: *stream data stream handle
**entry data flow node handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_stream_add_head(struct audio_stream *stream,
                           struct audio_stream_entry *entry);

/*
*********************************************************************
*Audio Stream Add Tail
*Description: Place the node at the end of the data stream
*Arguments: *stream data stream handle
**entry data flow node handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_stream_add_tail(struct audio_stream *stream,
                           struct audio_stream_entry *entry);

/*
*********************************************************************
*Audio Stream Add Entry
*Description: Add the output node after the input node
*Arguments: *input data flow node handle
**output The handle of the data flow node that needs to be added
*Return: None.
*Note(s): If there is a node connected behind the input node, a data flow branch processing will be created.
*********************************************************************
*/
void audio_stream_add_entry(struct audio_stream_entry *input,
                            struct audio_stream_entry *output);

/*
*********************************************************************
*Audio Stream Add List
*Description: Add the nodes in the entry array to the data stream in order
*Arguments: *stream data stream handle
**entry[] data flow node array
*num total number of nodes
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_stream_add_list(struct audio_stream *stream,
                           struct audio_stream_entry *entry[], int num);

/*
*********************************************************************
*Audio Stream Delete Entry
*Description: Remove the node from the data flow
*Arguments: *entry data flow node handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_stream_del_entry(struct audio_stream_entry *entry);


/*
*********************************************************************
*Audio Stream Delete List Entry
*Description: Delete the nodes in the array one by one
*Arguments: *entry[] array of data flow nodes
*num total number of nodes
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_stream_del_list(struct audio_stream_entry *entry[], int num);


/*
*********************************************************************
*Audio Stream Group Add Entry
*Description: Add the node to the group
*Arguments: *group data flow group handle
**entry data flow node handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_stream_group_add_entry(struct audio_stream_group *group,
                                  struct audio_stream_entry *entry);

/*
*********************************************************************
*Audio Stream Group Delete Entry
*Description: Delete the node from the group
*Arguments: *group data flow group handle
**entry data flow node handle
*Return: None.
*Note(s): None.
*********************************************************************
*/
void audio_stream_group_del_entry(struct audio_stream_group *group,
                                  struct audio_stream_entry *entry);

/*
*********************************************************************
*Audio Stream Group Get Entry Number
*Description: Get the number of nodes in the group
*Arguments: *group data flow group handle
*Return: number of nodes
*Note(s): None.
*********************************************************************
*/
int audio_stream_group_entry_num(struct audio_stream_group *group);

/*
*********************************************************************
*Audio Stream Run
*Description: Data processing interface
*Arguments: *entry data flow node handle
**input input data
*Return: Negative number -error
*Note(s): The data flow is transmitted recursively and backward. Until the last node, or no_subsequent==1,
*Or prob_handler/data_handler handles errors and returns a negative number
*********************************************************************
*/
int audio_stream_run(struct audio_stream_entry *from, struct audio_data_frame *input);


/*
*********************************************************************
*Audio Stream Resume
*Description: Wake up data stream
*Arguments: *entry data flow node handle
*Return: 0-success
*Note(s): The .resume callback interface in the struct audio_stream structure will eventually be called recursively.
*********************************************************************
*/
int audio_stream_resume(struct audio_stream_entry *entry);


/*
*********************************************************************
*Audio Stream Clear From Entry
*Description: Clear the data of the specified node and all subsequent nodes
*Arguments: *entry data flow node handle
*Return: None.
*Note(s): Offset/pass_by and other records will be cleared, and the data_clear callback interface will be called to clear user data.
*********************************************************************
*/
void audio_stream_clear_from(struct audio_stream_entry *entry);

/*
*********************************************************************
*Audio Stream Clear
*Description: Clear all node data in the data stream
*Arguments: *stream data stream handle
*Return: None.
*Note(s): Offset/pass_by and other records will be cleared, and the data_clear callback interface will be called to clear user data.
*********************************************************************
*/
void audio_stream_clear(struct audio_stream *stream);

/*
*********************************************************************
*Audio Stream Clear By Entry
*Description: Clear all node data of the data flow through a certain node of the data flow.
*Arguments: *entry data flow node handle
*Return: None.
*Note(s): First find the starting position of the data stream, then call audio_stream_clear() to clear all nodes
*********************************************************************
*/
void audio_stream_clear_by_entry(struct audio_stream_entry *entry);


/*
*********************************************************************
*Audio Stream Check Active From Entry
*Description: Detect whether there is activity on the specified node and subsequent nodes
*Arguments: *entry data flow node handle
*Return : true activity
*Note(s): Data flow activity will be returned as long as there is some node activity in the middle.
*********************************************************************
*/
int audio_stream_check_active_from(struct audio_stream_entry *entry);


/*
*********************************************************************
*Audio Stream Close
*Description: Close the data stream
*Arguments: *stream data stream handle
*Return: None.
*Note(s): This function can only be called after all data flow nodes are closed.
*********************************************************************
*/
void audio_stream_close(struct audio_stream *stream);

#endif





