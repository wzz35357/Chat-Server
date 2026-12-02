#include"chatserver.hpp"
#include"chatservice.hpp"
#include<functional>
#include"json.hpp"
#include<string>
#include<iostream>
using namespace std;
using namespace muduo;
using namespace placeholders;

//类型定义
using json = nlohmann::json;


ChatServer::ChatServer(EventLoop* loop,
	const InetAddress& listenAddr,
	const string& nameArg)
	:_server(loop, listenAddr, nameArg), _loop(loop) 
{
	_server.setConnectionCallback(bind(&ChatServer::onConnection, this, _1));
	_server.setMessageCallback(bind(&ChatServer::onMessage, this, _1,_2,_3));
	_server.setThreadNum(4);
}


ChatServer::~ChatServer()
{
}


void ChatServer::start()
{
	this->_server.start();
}


void ChatServer::onConnection(const TcpConnectionPtr& conn)
{
	//用户断开链接
	if (!conn->connected())
	{
		ChatService::instance()->clientCloseException(conn);
		conn->shutdown();
	}
}
void ChatServer::onMessage(const TcpConnectionPtr& conn, Buffer* buffer, Timestamp time)
{
	string buf = buffer->retrieveAllAsString();


	//数据的反序列化
	json js = json::parse(buf);


	//达到的目的：完全解耦网络模块和业务模块
	//通过js["msgid"]获取-》业务hanlder=》 conn  js  time
	auto msgHandler=ChatService::instance()->getHandler(js["msgid"].get<int>());
	//回调绑定好的事件处理器
	msgHandler(conn, js, time);
}