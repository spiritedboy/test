#include <unistd.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <string>
#include <map>
#include <iostream>

using namespace std;

struct Client
{
    int socketfd;
    string strName;
};

int main()
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("create socket failed!");
        return -1;
    }

    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in Tmpsockaddr;
    Tmpsockaddr.sin_family = AF_INET;
    Tmpsockaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    Tmpsockaddr.sin_port = htons(9999);

    int ret = bind(sockfd, (sockaddr *)&Tmpsockaddr, sizeof(Tmpsockaddr));
    if (ret < 0)
    {
        perror("bind failed!");
        return -1;
    }

    ret = listen(sockfd, 1024);
    if (ret < 0)
    {
        perror("listen failed!");
        return -1;
    }

    int epollfd = epoll_create1(0);

    struct epoll_event ev;
    ev.data.fd = sockfd;
    ev.events = EPOLLIN;

    ret = epoll_ctl(epollfd, EPOLL_CTL_ADD, sockfd, &ev);
    if (ret < 0)
    {
        perror("epollfd epoll_ctl failed!");
        return -1;
    }

    map<int, Client> mapClient;
    while (1)
    {
        struct epoll_event evs[1024];
        int n = epoll_wait(epollfd, evs, 1024, -1);

        for (int i = 0; i < n; i++)
        {
            int fd = evs[i].data.fd;
            if (fd == sockfd)
            {
                struct sockaddr_in tmpaddr;
                socklen_t len = sizeof(tmpaddr);
                int clientfd = accept(sockfd, (sockaddr *)&tmpaddr, &len);

                cout << tmpaddr.sin_addr.s_addr << " join, fd:" << clientfd << endl;

                struct epoll_event ev;
                ev.data.fd = clientfd;
                ev.events = EPOLLIN;

                ret = epoll_ctl(epollfd, EPOLL_CTL_ADD, clientfd, &ev);
                if (ret < 0)
                {
                    perror("clientfd epoll_ctl failed!");
                    return -1;
                }

                Client ci;
                ci.socketfd = clientfd;
                ci.strName = "";
                mapClient[clientfd] = ci;
            }
            else
            {
                char buffer[1024];
                int n = recv(fd, buffer, sizeof(buffer), 0);

                if (n < 0)
                {
                    perror("recv failed!");
                    close(fd);
                    mapClient.erase(fd);
                    continue;
                }
                else if (n == 0)
                {
                    cout << fd << " leave!" << endl;
                    close(fd);
                    mapClient.erase(fd);
                }
                else
                {
                    buffer[n] = '\0';
                    if (mapClient[fd].strName == "")
                    {
                        mapClient[fd].strName = string(buffer);
                    }
                    else
                    {
                        string strmsg = "[" + mapClient[fd].strName + "]: " + string(buffer);

                        for (auto &item : mapClient)
                        {
                            if (item.first != fd)
                            {
                                send(item.first, strmsg.c_str(), strmsg.length(), 0);
                            }
                        }
                    }
                }
            }
        }
    }
}