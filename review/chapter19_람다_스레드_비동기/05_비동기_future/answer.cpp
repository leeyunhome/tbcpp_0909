// 19.5 작업 기반 비동기 프로그래밍 - 정답 코드
// 원본: Chapter19/19.5 작업 기반 비동기 프로그래밍/19.5 작업 기반 비동기 프로그래밍.cpp
//
// 원본 코드는 아래 방식들을 하나씩 주석으로 켜고 끄며 비교해본 흔적이 있었습니다.
//   (1) std::thread + 참조 캡처로 결과값을 받아오는 방식 (join 필요)
//   (2) std::async + std::future::get()으로 결과를 받는 작업 기반 병렬화 방식
//   (3) std::promise/std::future로 스레드 간 값을 전달하는 방식
//   (4) std::async를 반환값 없이 여러 번 호출해서 fire-and-forget처럼 사용하는 방식
// 이 정답 코드는 (1)~(3)을 모두 정리해서 순서대로 보여주고,
// 마지막으로 async 두 개를 동시에 실행하는 예제(4)까지 포함합니다.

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
        t.join();
        cout << result << endl;
    }

    // (2) task-based parallelism : std::async는 작업을 비동기로 실행하고 std::future를 돌려준다.
    {
        std::future<int> fut = std::async([]() -> int {return 1 + 2; });
        cout << fut.get() << endl; // get()은 결과가 준비될 때까지 기다렸다가 값을 반환
    }

    // (3) future and promise : promise에 값을 set하면, 대응하는 future에서 get()으로 받을 수 있다.
    {
        std::promise<int> prom;
        auto fut = prom.get_future();

        auto t = std::thread([](std::promise<int>&& prom)
        {
            prom.set_value(1 + 2);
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
