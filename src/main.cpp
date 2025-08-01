#include "Connection.h"
#include "CommonConnectionPool.h"
using namespace std;

int main(){
    // Connection conn;
    // char sql[1024] = {0};
    // sprintf(sql, "insert users(name,age,sex) values('%s',%d,'%s')", "zhangsan",18,"male");
    // conn.connect("127.0.0.1", 3306, "root", "123456", "chat");
    // conn.update(sql);

    // ConnectionPool& pool = ConnectionPool::getConnectionPool();
#if 0
    // // 不使用连接池
    // clock_t start = clock();
    // for(int i = 0; i < 10000; i++){
    //     Connection conn;
    //     char sql[1024] = {0};
    //     sprintf(sql, "insert users(name,age,sex) values('%s',%d,'%s')", "zhangsan",18,"male");
    //     conn.connect("127.0.0.1", 3306, "root", "123456", "chat");
    //     conn.update(sql);
    // }
    // clock_t end = clock();
    // cout << "Time taken: " << double(end - start) / CLOCKS_PER_SEC << " seconds" << endl;
#endif

#if 1
    // // 使用连接池
    // clock_t start = clock();
    // ConnectionPool& pool = ConnectionPool::getConnectionPool();
    // for(int i = 0; i < 10000; i++){
    //     shared_ptr<Connection> pcon = pool.getConnection();
    //     char sql[1024] = {0};
    //     sprintf(sql, "insert users(name,age,sex) values('%s',%d,'%s')", "zhangsan",18,"male");
    //     pcon->update(sql);
    // }
    // clock_t end = clock();
    // cout << "Time taken: " << double(end - start) / CLOCKS_PER_SEC << " seconds" << endl;
#endif

    clock_t start = clock();
    thread t1([](){
        ConnectionPool& pool = ConnectionPool::getConnectionPool();
        for(int i = 0; i < 2500; i++){
            char sql[1024] = {0};
            sprintf(sql, "insert users(name,age,sex) values('%s',%d,'%s')", "zhangsan",18,"male");
            shared_ptr<Connection> pcon = pool.getConnection();

            pcon->update(sql);
        }
    });
    thread t4([](){
        ConnectionPool& pool = ConnectionPool::getConnectionPool();
        for(int i = 0; i < 2500; i++){
            char sql[1024] = {0};
            sprintf(sql, "insert users(name,age,sex) values('%s',%d,'%s')", "zhangsan",18,"male");
            shared_ptr<Connection> pcon = pool.getConnection();
            pcon->update(sql);
        }
    });
    thread t2([](){
        ConnectionPool& pool = ConnectionPool::getConnectionPool();
        for(int i = 0; i < 2500; i++){
            char sql[1024] = {0};
            sprintf(sql, "insert users(name,age,sex) values('%s',%d,'%s')", "zhangsan",18,"male");
            shared_ptr<Connection> pcon = pool.getConnection();
            pcon->update(sql);
        }
    });
    thread t3([](){
        ConnectionPool& pool = ConnectionPool::getConnectionPool();
        for(int i = 0; i < 2500; i++){
            char sql[1024] = {0};
            sprintf(sql, "insert users(name,age,sex) values('%s',%d,'%s')", "zhangsan",18,"male");
            shared_ptr<Connection> pcon = pool.getConnection();
            pcon->update(sql);
        }
    });

    t1.join();
    t2.join();
    t3.join();  
    t4.join();
    clock_t end = clock();
    cout << "Time taken: " << double(end - start) / CLOCKS_PER_SEC << " seconds" << endl;
    return 0;
}