// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 19.4 레이스 컨디션, std::atomic, std::scoped_lock - 빈칸채우기

#include <iostream>
#include <thread>
#include <atomic>
#include <mutex>
#include <chrono>

using namespace std;

int main()
{
    // shared_memory를 그냥 int로 두고 ++ 연산만 하면 두 스레드가 동시에 값을
    // 읽고 쓰면서 레이스 컨디션이 발생해 최종 결과가 2000보다 작게 나올 수 있다.
    /* [빈칸 1] 힌트: 값을 원자적으로 증가시킬 수 있는 int 래퍼 타입으로 shared_memory를 0으로 초기화 */
    /* 여기 */ shared_memory(0);

    /* [빈칸 2] 힌트: shared_memory를 캡처해서 증가시키는 람다이므로 바깥 변수를 참조로 캡처 */
    auto count_func = [ /* 여기 */ ]() {
        for (int i = 0; i < 1000; ++i)
        {
            this_thread::sleep_for(chrono::milliseconds(1));

            shared_memory++;
        }
    };

    thread t1 = thread(count_func);
    thread t2 = thread(count_func);
    /* [빈칸 3] 힌트: t1, t2 두 스레드가 모두 끝날 때까지 main 스레드를 대기시키는 두 줄 */
    /* 여기 */

    cout << "After" << endl;
    cout << shared_memory << endl; // 항상 2000이 나와야 한다

    return 0;
}
