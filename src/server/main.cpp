#include "chatserver.hpp"
#include "chatservice.hpp"
#include<signal.h>
#include <iostream>
using namespace std;

//处理服务器结束，重置user的状态信息
void resetHandler(int)
{
    ChatService::instance()->reset();
    exit(0);
}


int main(int argc, char** argv)
{
    signal(SIGINT, resetHandler);
    if (argc != 3)
    {
        cerr << "Usage: " << argv[0] << " ip port " << endl;
        exit(1);
    }

    std::string ip = argv[1];
    uint16_t port = atoi(argv[2]);

    EventLoop loop;
    InetAddress addr(ip, port);
    ChatServer server(&loop, addr, "ChatServer");

    server.start();
    loop.loop();

    return 0;
}