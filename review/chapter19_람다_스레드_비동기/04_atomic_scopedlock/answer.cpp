// 19.4 레이스 컨디션, std::atomic, std::scoped_lock - 정답 코드
// 원본: Chapter19/19.4 레이스 컨디션, std atomic, std scoped_lock/19.4 레이스 컨디션, std atomic, std scoped_lock.cpp
//
// 원본 코드에는 아래와 같은 시행착오가 주석으로 남아 있었습니다.
//   - shared_memory를 int로 두고 그냥 ++ 연산만 하면 두 스레드가 동시에 값을 읽고 쓰면서
//     레이스 컨디션이 발생해 결과가 2000이 아닌 더 작은 값이 나온다.
//   - mtx.lock()/mtx.unlock()으로 직접 잠금을 해도 해결되지만, 예외가 발생하면 unlock()이
//     호출되지 않아 데드락 위험이 있다.
//   - std::lock_guard, std::scoped_lock은 RAII 방식으로 스코프를 벗어나면 자동으로 잠금이
//     해제되어 더 안전하다 (scoped_lock은 C++17, 여러 mutex를 한 번에 잠글 때 데드락도 방지).
//   - std::atomic<int>을 쓰면 mutex 없이도 원자적으로 증가시킬 수 있다.
//
// 이 정답 코드는 std::atomic<int>를 사용해 레이스 컨디션을 해결한 버전입니다.
// (mutex + scoped_lock으로 해결하는 방법은 06_벡터내적예제의 dotProductLock에서 다룹니다.)

#include <iostream>
#include <thread>
#include <atomic>
#include <mutex>
#include <chrono>

using namespace std;

int main()
{
    // std::atomic<int> : 여러 스레드가 동시에 증가시켜도 read-modify-write가
    // 하나의 원자적 연산으로 처리되어 값이 누락되지 않는다.
    atomic<int> shared_memory(0);

    auto count_func = [&]() {
        for (int i = 0; i < 1000; ++i)
        {
            this_thread::sleep_for(chrono::milliseconds(1));

            shared_memory++;
        }
    };

    thread t1 = thread(count_func);
    thread t2 = thread(count_func);
    t1.join();
    t2.join();

    cout << "After" << endl;
    cout << shared_memory << endl; // 항상 2000

    return 0;
}
