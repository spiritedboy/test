#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include "threadpool.h"

// 示例任务：模拟工作
void task_function(void *arg) {
    int task_id = *(int*)arg;
    printf("Task %d started by thread %lu\n", task_id, pthread_self());
    
    // 模拟耗时操作
    usleep(100000); // 100ms
    
    printf("Task %d completed\n", task_id);
    free(arg); // 释放传入的参数内存
}

int main() {
    const int num_threads = 4;
    const int num_tasks = 10;

    threadpool_t *pool = threadpool_create(num_threads);
    if (!pool) {
        fprintf(stderr, "Failed to create thread pool\n");
        return 1;
    }

    printf("Submitting %d tasks...\n", num_tasks);

    // 提交任务
    for (int i = 0; i < num_tasks; i++) {
        int *task_id = (int*)malloc(sizeof(int));
        *task_id = i;
        
        if (threadpool_add_task(pool, task_function, task_id) != 0) {
            fprintf(stderr, "Failed to add task %d\n", i);
            free(task_id);
        }
    }

    printf("All tasks submitted. Waiting for completion...\n");

    // 等待一段时间让任务执行
    sleep(2);

    // 销毁线程池（会等待所有任务完成）
    threadpool_destroy(pool);

    printf("Thread pool destroyed. Done!\n");
    return 0;
}