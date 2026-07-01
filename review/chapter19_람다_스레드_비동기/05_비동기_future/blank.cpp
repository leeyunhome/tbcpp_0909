// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 19.5 작업 기반 비동기 프로그래밍 - 빈칸채우기

#include <iostream>
#include <future>
#include <thread>

using namespace std;

int main()
{
    // (1) multi-threading : std::thread + 참조 캡처로 결과를 받는다. join()으로 완료를 기다려야 한다.
    {
        int result;
        std::thread t([&] {result = 1 + 2; });
        /* [빈칸 1] 힌트: t 스레드가 끝날 때까지 대기 */
        /* 여기 */;
        cout << result << endl;
    }

    // (2) task-based parallelism : std::async는 작업을 비동기로 실행하고 std::future를 돌려준다.
    {
        /* [빈칸 2] 힌트: int를 반환하는 std::future 타입으로 fut을 선언하고 std::async 결과로 초기화 */
        /* 여기 */ fut = std::async([]() -> int {return 1 + 2; });
        /* [빈칸 3] 힌트: 결과가 준비될 때까지 기다렸다가 값을 꺼내는 future의 멤버 함수 */
        cout << fut./* 여기 */() << endl;
    }

    // (3) future and promise : promise에 값을 set하면, 대응하는 future에서 get()으로 받을 수 있다.
    {
        std::promise<int> prom;
        auto fut = prom.get_future();

        auto t = std::thread([](std::promise<int>&& prom)
        {
            /* [빈칸 4] 힌트: promise에 1 + 2 결과값을 설정 */
            prom./* 여기 */(1 + 2);
        }, std::move(prom));

        cout << fut.get() << endl;
        t.join();
    }

    // (4) async를 여러 번 호출하면 각 작업이 (구현에 따라) 동시에 실행될 수 있다.
    {
        std::async([] {
            cout << "async1 start" << endl;
            this_thread::sleep_for(chrono::seconds(2));
            cout << "async1 end" << endl;
            });

        std::async([] {
            cout << "async2 start" << endl;
            this_thread::sleep_for(chrono::seconds(1));
            cout << "async2 end" << endl;
            });

        std::cout << "Main function" << endl;
    }

    return 0;
}
