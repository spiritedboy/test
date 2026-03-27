#include <event2/event.h>
#include <event2/buffer.h>
#include <event2/listener.h>
#include <event2/bufferevent.h> // ← 新头文件！
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <iostream>

using namespace std;

void read_cb(struct bufferevent *bev, void *ctx)
{
    struct evbuffer *input = bufferevent_get_input(bev);
    struct evbuffer *output = bufferevent_get_output(bev);

    evbuffer_add_buffer(output, input);
}

void event_cb(struct bufferevent *bev, short events, void *ctx)
{
    if (events & BEV_EVENT_ERROR)
    {
        std::cerr << "Error on connection" << std::endl;
    }

    if(events & (BEV_EVENT_ERROR|BEV_EVENT_EOF))
    {
        std::cout << "Client disconnected." << std::endl;

        bufferevent_free(bev);
    }
}

void accept_cb(struct evconnlistener *listener, evutil_socket_t fd, struct sockaddr *addr, int socklen, void *arg)
{
    struct event_base *ctx = (struct event_base *)arg;
    bufferevent *bev = bufferevent_socket_new(ctx, fd, LEV_OPT_CLOSE_ON_FREE);
    if (!bev)
    {
        close(fd);
        return;
    }

    bufferevent_setcb(bev, read_cb, NULL, event_cb, NULL);
    bufferevent_enable(bev, EV_READ);

    std::cout << "✅ New client connected." << std::endl;
}

int main()
{
    struct event_base *base = event_base_new();

    if (!base)
    {
        cerr << "create base failed!" << endl;
        return -1;
    }

    struct sockaddr_in sin;
    memset(&sin, 0, sizeof(sin));

    sin.sin_family = AF_INET;
    sin.sin_port = htons(9090);
    sin.sin_addr.s_addr = htonl(INADDR_ANY);

    evconnlistener *listener = evconnlistener_new_bind(base, accept_cb, base,
                                                       LEV_OPT_REUSEABLE | LEV_OPT_CLOSE_ON_FREE, -1, (struct sockaddr *)&sin, sizeof(sin));

    std::cout << "Listening on 127.0.0.1:9090 ... Press Ctrl+C to exit." << std::endl;
    event_base_dispatch(base);

    std::cout << "out!!" << std::endl;
    evconnlistener_free(listener);
    event_base_free(base);
}