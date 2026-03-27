#include <event2/event.h>
#include <iostream>
#include <signal.h>

using namespace std;

void sig_cb(evutil_socket_t sig, short event, void *arg)
{
    cout<<"catch sig:"<<sig<<endl;

    struct event_base *tmp=(struct event_base *)arg;
    event_base_loopexit(tmp,NULL);
}

int main()
{
    struct event_base *base=event_base_new();

    if(!base)
    {
        perror("create event base error!");
        return -1;
    }

    struct event *sig=evsignal_new(base,SIGINT,sig_cb,base);

    event_add(sig,NULL);

    struct event *sig2=evsignal_new(base,SIGTERM,sig_cb,base);

    event_add(sig2,NULL);

    cout<<"wait for singal!"<<endl;
    event_base_dispatch(base);

    cout<<"good bye!"<<endl;

    event_free(sig);
    event_free(sig2);
    event_base_free(base);
}