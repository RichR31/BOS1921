//  CircularBuffer.h
//  Created by 罗亮富(Roen)zxllf23@163.com on 14-1-14.
//  Copyright (c) 2014年 All rights reserved.
#ifndef YYDJ_Roen_CircularBuffer_h
#define YYDJ_Roen_CircularBuffer_h

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/*
 A circular buffer(circular queue, cyclic buffer or ring buffer), is a data structure that uses a single, fixed-size
 buffer as if it were connected end-to-end. This structure lends itself easily to buffering data streams. visit
 https://en.wikipedia.org/wiki/Circular_buffer to see more information.
 */
typedef struct s_circularBuffer* CircularBuffer;
/**
 * Construct CircularBuffer with ‘size' in byte. You must call CircularBufferFree()
 * in balance for destruction.
 *
 * @param buf       Buffer used by the CircularBuffer
 * @param size      Size in bytes of buf.
 *
 * @return CircularBuffer instance or NULL if creation failed.
 */
CircularBuffer CircularBufferCreate(uint8_t* buf, size_t size);

/**
 * Reset the CircularBuffer
 *
 * @param cBuf      CircularBuffer instance
 */
void CircularBufferReset(CircularBuffer cBuf);

/**
 * Get the capacity in bytes.
 *
 * @param cBuf      CircularBuffer instance
 *
 * @return Number of bytes available when the circular buffer is empty.
 */
size_t CircularBufferGetCapacity(CircularBuffer cBuf);


/**
 * Get occupied data size in bytes.
 *
 * @param cBuf      CircularBuffer instance
 *
 * @return Number of bytes of data in the circular buffer.
 */
size_t CircularBufferGetDataSize(CircularBuffer cBuf);

/**
 * Get available space in bytes.
 *
 * @param cBuf      CircularBuffer instance
 *
 * @return Number of bytes available to store data in the CircularBuffer.
 */
size_t CircularBufferGetAvailableSpace(CircularBuffer cBuf);

/**
 * Push data to the tail of a circular buffer from 'src' with 'length' size in byte.
 *
 * @param cBuf      CircularBuffer instance
 * @param src       Buffer with the data to enqueue
 * @param length    Size of src in bytes
 *
 * @return Number of bytes enqueue in the CircularBuffer.
 */
size_t CircularBufferEnqueue(CircularBuffer cBuf, void* src, size_t length);

/**
 * Pop data from a circular buffer to 'dataOut'  with wished 'length' size in byte,return the actual
 * data size in byte popped out,which is less or equal to the input 'length parameter.
 *
 * @param cBuf      CircularBuffer instance
 * @param length    Size of dataOut in bytes
 * @param dataOut   Buffer in which the data will be dequeued
 *
 * @return Number of bytes dequeue from the CircularBuffer.
 */
size_t CircularBufferDequeue(CircularBuffer cBuf, size_t length, void* dataOut);

#endif
