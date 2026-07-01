// 19.3 std::thread와 멀티쓰레딩 기초 - 정답 코드
// 원본: Chapter19/19.3 std thread와 멀티쓰레딩 기초/19.3 std thread와 멀티쓰레딩 기초.cpp
// std::thread로 스레드를 생성하고 join()으로 종료를 기다리는 기본 흐름,
// 그리고 여러 스레드가 동시에 cout에 접근할 때 mutex로 출력을 보호하는 방법을 정리한 예제입니다.

#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <vector>
#include <mutex>

using namespace std;

mutex mtx; // mutual exclusion : 하나의 스레드만 접근하도록 보호

int main()
{
    auto work_func = [](const string& name) -> void
    {
        for (int idx = 0; idx < 5; ++idx)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            cout << 1 + 2 << endl;

            mtx.lock();
            cout << name << " " << std::this_thread::get_id() << " is working " << idx << endl;
            mtx.unlock();
        }
    };

    // std::thread 생성 : 함수(또는 람다)와 그 함수에 전달할 인자를 넘기면 즉시 실행을 시작한다
    std::thread t1 = std::thread(work_func, "Jackjack");
    std::thread t2 = std::thread(work_func, "Dash");

    // join() : 해당 스레드가 끝날 때까지 현재 스레드(main)를 대기시킨다
    t1.join();
    t2.join();

    return 0;
}
