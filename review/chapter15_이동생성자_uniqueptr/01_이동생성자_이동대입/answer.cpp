// 15_3 이동 생성자와 이동 대입 - 정답 코드
// 원본: Chapter15/15_3 이동 생성자와 이동 대입/15_3 이동 생성자와 이동 대입.cpp

#include "Timer.h"
#include "AutoPtr.h"
#include "Resource.h"

// 함수 안에서 만든 지역 객체를 값으로 반환한다.
// res는 함수가 끝나면서 소멸될 지역 변수이므로,
// 반환할 때 굳이 깊은 복사를 할 필요가 없다 -> 이동이 일어나야 이득이다.
AutoPtr<Resource> generateResource()
{
    AutoPtr<Resource> res(new Resource(1000'0000));

    return res;
}

int main()
{
    using namespace std;

    Timer timer;

    {
        AutoPtr<Resource> main_res;
        main_res = generateResource(); // generateResource()의 반환값(임시 객체) -> 이동 대입 호출
    }

    timer.elapsed();

    return 0;
}
