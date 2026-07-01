// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 15_3 이동 생성자와 이동 대입 - 빈칸채우기

#include "Timer.h"
#include "AutoPtr.h"
#include "Resource.h"

// 함수 안에서 만든 지역 객체를 값으로 반환한다.
// res는 함수가 끝나면서 소멸될 지역 변수이므로,
// 반환할 때 굳이 깊은 복사를 할 필요가 없다 -> 이동이 일어나야 이득이다.
AutoPtr<Resource> generateResource()
{
    /* [빈칸 1] 힌트: AutoPtr<Resource> res(...); - Resource를 new로 만들어 넘겨주는 지역 변수 res를 선언한다 (길이 1000'0000) */

    return res;
}

int main()
{
    using namespace std;

    Timer timer;

    {
        AutoPtr<Resource> main_res;
        /* [빈칸 2] 힌트: generateResource()가 반환하는 임시(rvalue) 객체를 main_res에 대입한다 - 이때 AutoPtr의 이동 대입 연산자가 호출되어야 한다 */
    }

    timer.elapsed();

    return 0;
}

// AutoPtr.h 의 이동 생성자/이동 대입 연산자도 함께 살펴보세요 (헤더는 원본 그대로입니다):
//   AutoPtr(AutoPtr&& a) : m_ptr(a.m_ptr) { a.m_ptr = nullptr; ... }
//   -> 왜 a.m_ptr을 nullptr로 만들어야 할까요? (힌트: a가 소멸될 때 delete가 두 번 호출되는 것을 막기 위함, 즉 이중 해제(double free) 방지)
