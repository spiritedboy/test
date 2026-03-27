#include <event2/event.h>
#include <event2/buffer.h>
#include <event2/listener.h>
#include <event2/bufferevent.h>  // ← 新头文件！
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <iostream>

// 当客户端发来数据时调用
void read_cb(struct bufferevent *bev, void *ctx) {
    // 获取输入和输出缓冲区
    struct evbuffer *input = bufferevent_get_input(bev);
    struct evbuffer *output = bufferevent_get_output(bev);

    // 把收到的数据直接移到输出缓冲区（echo！）
    evbuffer_add_buffer(output, input);
}

// 当连接关闭或出错时调用
void event_cb(struct bufferevent *bev, short events, void *ctx) {
    if (events & BEV_EVENT_ERROR) {
        std::cerr << "Error on connection" << std::endl;
    }
    if (events & (BEV_EVENT_EOF | BEV_EVENT_ERROR)) {
        std::cout << "Client disconnected." << std::endl;
        bufferevent_free(bev); // 自动 close(fd)
    }
}

// 新连接到来
void accept_cb(struct evconnlistener *listener, 
               evutil_socket_t fd, 
               struct sockaddr *address, 
               int socklen, 
               void *ctx) {
    struct event_base *base = (struct event_base *)ctx;

    // 创建一个 bufferevent，接管这个 fd
    struct bufferevent *bev = bufferevent_socket_new(base, fd, BEV_OPT_CLOSE_ON_FREE);
    if (!bev) {
        close(fd);
        return;
    }

    // 设置回调
    bufferevent_setcb(bev, read_cb, NULL, event_cb, NULL);

    // 启用读事件（写事件默认启用）
    bufferevent_enable(bev, EV_READ);

    std::cout << "✅ New client connected." << std::endl;
}

int main() {
    struct event_base *base = event_base_new();
    if (!base) {
        std::cerr << "Could not initialize libevent!" << std::endl;
        return 1;
    }

    // 监听 8888 端口
    struct sockaddr_in sin;
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET;
    sin.sin_port = htons(8888);
    sin.sin_addr.s_addr = htonl(INADDR_ANY);

    struct evconnlistener *listener = evconnlistener_new_bind(
        base, accept_cb, base,  // ctx = base，传给 accept_cb
        LEV_OPT_REUSEABLE | LEV_OPT_CLOSE_ON_FREE,
        -1, (struct sockaddr*)&sin, sizeof(sin)
    );

    if (!listener) {
        std::cerr << "Could not create listener!" << std::endl;
        return 1;
    }

    std::cout << "Echo server running on port 8888. Press Ctrl+C to stop." << std::endl;
    event_base_dispatch(base);

    evconnlistener_free(listener);
    event_base_free(base);
    return 0;
}