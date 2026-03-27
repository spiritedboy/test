#include "threadpool.h"
#include <stdio.h>
#include <unistd.h>

// 工作线程函数
static void* worker(void *arg) {
    threadpool_t *pool = (threadpool_t*)arg;

    while (1) {
        task_t *task;

        // 获取任务（加锁）
        pthread_mutex_lock(&pool->lock);

        // 如果队列为空且未关闭，等待
        while ((pool->head == NULL) && !pool->shutdown) {
            pthread_cond_wait(&pool->cond, &pool->lock);
        }

        // 如果已关闭且队列为空，退出
        if (pool->shutdown && pool->head == NULL) {
            pthread_mutex_unlock(&pool->lock);
            break;
        }

        // 取出队首任务
        task = pool->head;
        pool->head = task->next;
        if (pool->head == NULL) {
            pool->tail = NULL; // 队列变空
        }

        pthread_mutex_unlock(&pool->lock);

        // 执行任务
        task->function(task->arg);
        free(task);
    }

    return NULL;
}

// 创建线程池
threadpool_t* threadpool_create(int thread_count) {
    if (thread_count <= 0) thread_count = 1;

    threadpool_t *pool = (threadpool_t*)malloc(sizeof(threadpool_t));
    if (!pool) return NULL;

    pool->head = NULL;
    pool->tail = NULL;
    pool->thread_count = thread_count;
    pool->shutdown = 0;

    // 初始化锁和条件变量
    if (pthread_mutex_init(&pool->lock, NULL) != 0) {
        free(pool);
        return NULL;
    }
    if (pthread_cond_init(&pool->cond, NULL) != 0) {
        pthread_mutex_destroy(&pool->lock);
        free(pool);
        return NULL;
    }

    // 创建工作线程
    pool->threads = (pthread_t*)malloc(sizeof(pthread_t) * thread_count);
    if (!pool->threads) {
        pthread_mutex_destroy(&pool->lock);
        pthread_cond_destroy(&pool->cond);
        free(pool);
        return NULL;
    }

    for (int i = 0; i < thread_count; i++) {
        if (pthread_create(&pool->threads[i], NULL, worker, pool) != 0) {
            // 创建失败，清理已创建的线程
            pool->shutdown = 1;
            pthread_cond_broadcast(&pool->cond); // 唤醒所有线程
            for (int j = 0; j < i; j++) {
                pthread_join(pool->threads[j], NULL);
            }
            free(pool->threads);
            pthread_mutex_destroy(&pool->lock);
            pthread_cond_destroy(&pool->cond);
            free(pool);
            return NULL;
        }
    }

    return pool;
}

// 提交任务
int threadpool_add_task(threadpool_t *pool, void (*function)(void *), void *arg) {
    if (!pool || !function) return -1;

    task_t *task = (task_t*)malloc(sizeof(task_t));
    if (!task) return -1;

    task->function = function;
    task->arg = arg;
    task->next = NULL;

    pthread_mutex_lock(&pool->lock);

    if (pool->shutdown) {
        pthread_mutex_unlock(&pool->lock);
        free(task);
        return -1;
    }

    // 添加到队尾
    if (pool->tail) {
        pool->tail->next = task;
    } else {
        pool->head = task;
    }
    pool->tail = task;

    // 通知一个工作线程
    pthread_cond_signal(&pool->cond);
    pthread_mutex_unlock(&pool->lock);

    return 0;
}

// 销毁线程池
void threadpool_destroy(threadpool_t *pool) {
    if (!pool) return;

    pthread_mutex_lock(&pool->lock);
    pool->shutdown = 1;
    pthread_cond_broadcast(&pool->cond); // 唤醒所有线程
    pthread_mutex_unlock(&pool->lock);

    // 等待所有工作线程结束
    for (int i = 0; i < pool->thread_count; i++) {
        pthread_join(pool->threads[i], NULL);
    }

    // 清理剩余任务（可选）
    while (pool->head) {
        task_t *task = pool->head;
        pool->head = task->next;
        free(task);
    }

    // 释放资源
    free(pool->threads);
    pthread_mutex_destroy(&pool->lock);
    pthread_cond_destroy(&pool->cond);
    free(pool);
}