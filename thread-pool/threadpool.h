#ifndef THREADPOOL_H
#define THREADPOOL_H

#include <pthread.h>
#include <stdlib.h>

// 任务结构体
typedef struct task {
    void (*function)(void *arg);  // 任务函数
    void *arg;                    // 函数参数
    struct task *next;
} task_t;

// 线程池结构体
typedef struct {
    task_t *head;                 // 任务队列头
    task_t *tail;                 // 任务队列尾
    pthread_mutex_t lock;         // 队列锁
    pthread_cond_t cond;          // 任务就绪条件变量
    pthread_t *threads;           // 工作线程数组
    int thread_count;             // 线程数量
    int shutdown;                 // 关闭标志
} threadpool_t;

// 创建线程池
threadpool_t* threadpool_create(int thread_count);

// 提交任务
int threadpool_add_task(threadpool_t *pool, void (*function)(void *), void *arg);

// 销毁线程池（等待所有任务完成）
void threadpool_destroy(threadpool_t *pool);

#endif // THREADPOOL_H