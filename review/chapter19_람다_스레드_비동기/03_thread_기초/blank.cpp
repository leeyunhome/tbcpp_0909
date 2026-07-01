// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 19.3 std::thread와 멀티쓰레딩 기초 - 빈칸채우기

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
            /* [빈칸 1] 힌트: lock() 했으면 반드시 짝을 맞춰 잠금을 해제해야 한다 */
            /* 여기 */;
        }
    };

    // std::thread 생성 : 함수(또는 람다)와 그 함수에 전달할 인자를 넘기면 즉시 실행을 시작한다
    /* [빈칸 2] 힌트: work_func를 실행하며 "Jackjack"을 인자로 넘기는 std::thread t1 생성 */
    /* 여기 */
    std::thread t2 = std::thread(work_func, "Dash");

    // join() : 해당 스레드가 끝날 때까지 현재 스레드(main)를 대기시킨다
    /* [빈칸 3] 힌트: t1이 끝날 때까지 기다리는 멤버 함수 호출 */
    /* 여기 */;
    t2.join();

    return 0;
}
