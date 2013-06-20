/*
 * File: ipc.h
 * Author: Julien Freche <julien.freche@lse.epita.fr>
 *
 * Description:
 *
 */

#ifndef IPC_H_
# define IPC_H_

# define CHANNEL_ONE 0x0
# define CHANNEL_SERVER 0x1

# define CHANNEL_INVALID -1
# define CHANNEL_FROM_ALL -2

struct mhandle
{
  int n;
  size_t dprivate;
};

typedef size_t timeout_t;

/* --------------------- Common --------------------- */
/**
 * \fn channel_create
 * \brief Create a channel to exchange between processes
 *
 * \param name Name of the process
 * \param flags Options associated with the channel
 *
 * \return < 0 on error, chandle otherwise
 *
 */
int channel_create(const char* name, u32 flags);
/**
 * \fn channel_close
 * \brief Close a channel
 *
 * \param int chandle
 *
 * \return < 0 on error, 0 on success
 *
 */
int channel_close(int h);

/* --------------------- Client --------------------- */
/**
 * \fn channel_open
 * \brief Open a channel as a client
 *
 * \param name Name of the process
 * \param flags Options associated with the channel
 *
 * \return < 0 on error, chandle otherwise
 *
 */
chandle channel_open(const char* name, u32 flags);
/**
 * \fn channel_send
 * \brief Send a message to a process
 *
 * \param h chandle
 * \param mess buffer message, cannot be NULL
 * \param size message size
 * \param t timeout
 *
 * \return < 0 on error, chandle otherwise
 *
 */
int channel_send(int h, const void* mess, size_t size, timeout_t t);
/**
 * \fn channel_recv
 * \brief Receive a message from a process
 *
 * \param h chandle (can be CHANNEL_FROM_ALL)
 * \param mess buffer message, cannot be NULL
 * \param size buffer size, message size on success
 * \param t timeout
 *
 * \return < 0 on error, chandle otherwise
 *
 */
int channel_recv(int h, void* mess, size_t* size, timeout_t t);
/**
 * \fn channel_srecv
 * \brief Send a message to a process and receive
 *
 * This is equivalent to channel_send and then channel_recv but
 * optimized for better performance.
 *
 * \param h chandle (can be CHANNEL_FROM_ALL)
 * \param mess buffer message, cannot be NULL
 * \param size buffer size, message size on success
 * \param t timeout
 *
 * \return < 0 on error, chandle otherwise
 *
 */
int channel_srecv(int h, void* mess, size_t* size, timeout_t t);

/* --------------------- Server --------------------- */
/**
 * \fn channel_listen
 * \brief Listen to a message from clients
 *
 * \param h chandle (can be CHANNEL_FROM_ALL)
 * \param mess buffer message, cannot be NULL
 * \param size buffer size, message size on success
 * \param mh mhandle, cannot be NULL
 *
 * \return < 0 on error, chandle on success
 *
 */
int channel_listen(int h, void* mess, size_t* size, mhandle* mh);
/**
 * \fn channel_reply_close
 * \brief Reply to a client and close the mhandle
 *
 * \param mh mhandle, cannot be NULL
 * \param mess buffer message, can be NULL if the server doesn't want to reply
 * \param size buffer size, can be zero if the server doesn't want to reply
 *
 * \return < 0 on error, 0 on success
 *
 */
int channel_reply_close(mhandle* mh, const void* mess, size_t size);
/**
 * \fn channel_send_event
 * \brief Send an event to a client
 *
 * \param h chandle
 * \param pid process id
 * \param mess buffer message, cannot be NULL
 * \param size buffer size
 *
 * \return < 0 on error, 0 on success
 *
 */
int channel_send_event(int h, pid_t pid, const void* mess, size_t size);
/**
 * \fn channel_change_private
 * \brief Change private data associated with a client
 *
 * \param mh mhandle
 * \param dprivate new private data
 *
 * \return < 0 on error, 0 on success
 *
 */
int channel_change_private(mhandle* mh, size_t dprivate);

#endif /* !IPC_H_ */
