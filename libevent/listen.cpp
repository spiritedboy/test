#include <event2/event.h>
#include <event2/listener.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <iostream>

using namespace std;
void listen_cb(struct evconnlistener *listener, evutil_socket_t fd, struct sockaddr *addr, int socklen, void *arg)
{
    static int num = 1;
    cout << num++ << "  new connection" << endl;

    close(fd);
}

int main()
{
    struct event_base *base = event_base_new();

    if (!base)
    {
        perror("create event base error!");
        return -1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9090);
    addr.sin_addr.s_addr = htons(INADDR_ANY);

    struct evconnlistener *listener = evconnlistener_new_bind(base, listen_cb,NULL,
        LEV_OPT_REUSEABLE | LEV_OPT_CLOSE_ON_FREE,-1,(struct sockaddr*)&addr,sizeof(addr));
    
    std::cout << "Listening on 127.0.0.1:9090 ... Press Ctrl+C to exit." << std::endl;
    event_base_dispatch(base);

    std::cout << "out!!" << std::endl;
    evconnlistener_free(listener);
    event_base_free(base);
}