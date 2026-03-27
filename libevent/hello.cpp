#include <event2/event.h>
#include <iostream>

// 回调函数：超时触发时被调用
void timer_cb(evutil_socket_t fd, short events, void *arg) {
    std::cout << "Hello, libevent!" << std::endl;
    
    // 获取 event_base 并退出循环
    struct event_base *base = (struct event_base *)arg;
    event_base_loopbreak(base); // 退出事件循环
}

int main() {
    // 1. 创建事件中心（相当于 epoll 实例）
    struct event_base *base = event_base_new();
    if (!base) {
        std::cerr << "Could not initialize libevent!" << std::endl;
        return 1;
    }

    
    // 2. 创建一个“超时事件”：2秒后触发
    struct event *timer = evtimer_new(base, timer_cb, base);
    // 参数说明：
    // - base: 事件归属哪个 event_base
    // - timer_cb: 超时后调用的函数
    // - base: 传给回调的参数（ctx）

    // 3. 设置超时时间为 2 秒
    struct timeval tv = {2, 0}; // {秒, 微秒}
    event_add(timer, &tv);

    // 4. 启动事件循环（程序会在这里等待）
    std::cout << "Waiting for 2 seconds..." << std::endl;
    event_base_dispatch(base);

    // 5. 清理资源
    event_free(timer);
    event_base_free(base);
    return 0;
}