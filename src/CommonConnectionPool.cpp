#include "CommonConnectionPool.h"
#include "Public.h"

// 线程安全的懒汉单例函数接口
ConnectionPool &ConnectionPool::getConnectionPool()
{
	static ConnectionPool pool; // lock和unlock
	return pool;
}

// 从配置文件中加载配置项
bool ConnectionPool::loadConfigFile()
{
	FILE *pf = fopen("../mysql.cnf", "r");
	if (pf == nullptr)
	{
		LOG("mysql.ini file is not exist!");
		return false;
	}

	while (!feof(pf))
	{
		char line[1024] = {0};
		fgets(line, 1024, pf);
		string str = line;
		int idx = str.find('=', 0);
		if (idx == -1) // 无效的配置项
		{
			continue;
		}

		// password=123456\n
		int endidx = str.find('\n', idx);
		string key = str.substr(0, idx);
		string value = str.substr(idx + 1, endidx - idx - 1);
		if (key == "ip")
		{
			_ip = value;
		}
		else if (key == "port")
		{
			_port = atoi(value.c_str());
		}
		else if (key == "username")
		{
			_username = value;
		}
		else if (key == "password")
		{
			_password = value;
		}
		else if (key == "dbname")
		{
			_dbname = value;
		}
		else if (key == "initSize")
		{
			_initSize = stoi(value);
		}
		else if (key == "maxSize")
		{
			_maxSize = stoi(value);
		}
		else if (key == "maxIdleTime")
		{
			_maxIdleTime = stoi(value);
		}
		else if (key == "connectionTimeOut")
		{
			_connectionTimeout = stoi(value);
		}
	}
	return true;
}

ConnectionPool::ConnectionPool()
{
	if (!loadConfigFile())
	{
		return;
	}

	for(int i = 0; i < _initSize; i++){
		Connection * p = new Connection();
		p->connect(_ip, _port, _username, _password, _dbname);
		p->refreshAliveTime();
		_connectionQue.push(p);
		_connectionCnt++;
	}
	thread produce(std::bind(&ConnectionPool::produceConnectionTask, this));
	produce.detach();
	thread scanner(std::bind(&ConnectionPool::scannerConnectionTask, this));
	scanner.detach();
}

ConnectionPool::~ConnectionPool(){
	close();
}

void ConnectionPool::close() {
    _isClose = true;
    cv.notify_all();  // 唤醒所有等待的线程
    
    // 等待一段时间让线程退出
    this_thread::sleep_for(chrono::milliseconds(100));
}

void ConnectionPool::produceConnectionTask(){
	while(!_isClose){
		unique_lock<mutex> lock(_queueMutex);
		while(!_connectionQue.empty() && !_isClose){
			cv.wait(lock);
		}
		if(_connectionCnt < _maxSize && !_isClose){
			Connection * p = new Connection();
			p->connect(_ip, _port, _username, _password, _dbname);
			p->refreshAliveTime();
			_connectionQue.push(p);
			_connectionCnt++;
		}
		cv.notify_all();
	}
}



shared_ptr<Connection> ConnectionPool::getConnection(){
	unique_lock<mutex> lock(_queueMutex);
	while(_connectionQue.empty()){
		if(cv_status::timeout == cv.wait_for(lock, chrono::milliseconds(_connectionTimeout))){
			if(_connectionQue.empty()){
				LOG("get connection timeout");
				return nullptr;
			}
		}
	}
	shared_ptr<Connection> sp(_connectionQue.front(), [&](Connection *pcon){
		lock_guard<mutex> lock(_queueMutex);
		pcon->refreshAliveTime();
		_connectionQue.push(pcon);
	});
	
    _connectionQue.pop();
	cv.notify_all();
	return sp;
}

void ConnectionPool::scannerConnectionTask(){
    while(!_isClose){
		this_thread::sleep_for(chrono::seconds(_maxIdleTime));
		if(_isClose) break;
		unique_lock<mutex> lock(_queueMutex);
		while(_connectionCnt > _initSize && !_isClose){
			Connection *pcon = _connectionQue.front();
			if(pcon->getAliveeTime() > _maxIdleTime * 1000){
				_connectionQue.pop();
				delete pcon;
				_connectionCnt--;
			} else {
				break;
			}
		}
	}
}