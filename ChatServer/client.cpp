#include <unistd.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <thread>
#include <string>
#include <iostream>
#include <cstring>

using namespace std;

const int BUFFER_SIZE = 1024;

void receive_messages(int sock)
{
    char buffer[BUFFER_SIZE];

    while (true)
    {
        memset(buffer, 0, BUFFER_SIZE);

        int n = recv(sock, buffer, BUFFER_SIZE, 0);

        if (n <= 0)
        {
            perror("recv failed.");
            close(sock);
            return;
        }
        else
        {
            cout << buffer << endl;
        }
    }
}

int main()
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("create socket failed!");
        return -1;
    }

    // ===== 2. 设置服务器地址 =====
    std::string server_ip = "127.0.0.1"; // 你可以改成目标服务器IP
    int port = 9999;                     // 你可以改成目标端口

    struct sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);

    // 把字符串IP转换为网络字节序的二进制IP
    if (inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr) <= 0)
    {
        perror("Invalid address / Address not supported");
        close(sockfd);
        return -1;
    }

    // ===== 3. 连接到服务端 =====
    std::cout << "Connecting to chat server " << server_ip << ":" << port << "..." << std::endl;
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Connection failed");
        close(sockfd);
        return -1;
    }
    std::cout << "Connected to the chat server. please input your name:" << std::endl;
    string strname;
    getline(cin, strname);
    if (send(sockfd, strname.c_str(), strname.length(), 0) < 0)
    {
        perror("send failed!");
        close(sockfd);
        return -1;
    }
    std::cout << "set name success, now you name is " << strname << std::endl;

    thread t1(receive_messages, sockfd);

    string input;
    while (true)
    {
        //std::cout << strname << ": ";
        std::getline(std::cin, input);

        if (input == "quit" || input == "exit")
        {
            std::cout << "Leaving chat..." << std::endl;
            break;
        }

        int bytes_sent = send(sockfd, input.c_str(), input.size(), 0);
        if (bytes_sent < 0)
        {
            perror("send failed");
            break;
        }
    }
    
    close(sockfd);
    t1.join();
}