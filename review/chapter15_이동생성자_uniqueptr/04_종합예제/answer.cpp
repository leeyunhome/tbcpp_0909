// Chapter15 종합예제 - 정답 코드
// 원본: Chapter15/Chapter15/Chapter15.cpp

#include <iostream>
#include "Resource.h"
#include "AutoPtr.h"

using namespace std;

// RAII : Resource Acquisition Is Initialization
// 자원을 얻는 것과 객체의 생성을 함께 묶어서, 예외가 발생해도
// 스마트 포인터(AutoPtr)의 소멸자가 반드시 호출되어 자원이 해제되게 한다.
void doSomething()
{
    try
    {
        AutoPtr<Resource> res(new Resource); // 스마트 포인터: 예외/조기 return이 있어도 안전하게 해제됨

        if (true)
        {
            throw -1; // 예외가 발생해도 res는 스택에서 풀리면서 소멸자가 호출되어 메모리가 누수되지 않는다
        }
    }
    catch (...)
    {
        // 예외를 잡아서 처리 (여기서는 별도 처리 없음)
    }
}

int main()
{
    doSomething();

    {
        AutoPtr<Resource> res1(new Resource);
        AutoPtr<Resource> res2;

        cout << std::boolalpha;

        cout << res1.m_ptr << endl;
        cout << res2.m_ptr << endl;

        // 이 AutoPtr는 C++11 이동 생성자/이동 대입이 아니라,
        // "비const 참조를 받는 복사 생성자/대입 연산자"로 소유권을 훔쳐오는
        // C++11 이전 스타일의 "가짜 이동(poor man's move)" 구현이다.
        // res1 -> res2 로 대입하면 res1의 포인터가 res2로 옮겨지고 res1은 nullptr이 된다.
        res2 = res1; // move semantics (실제로는 대입 연산자 오버로딩으로 구현한 이동 흉내)

        cout << res1.m_ptr << endl; // res1은 이제 nullptr
        cout << res2.m_ptr << endl; // res2가 원래 res1이 가진 포인터를 가짐
    }

    // 참고: syntax vs. semantics (프로그램의 문법과 의미는 다를 수 있다)
    // 예) string str1("Hello"), str2("World"); str1 + str2; // 문자열 append (수학적 덧셈이 아님)
    //
    // value semantics (copy semantics) : 값을 복사해서 전달
    // reference semantics (pointer)    : 같은 대상을 참조/공유
    // move semantics (move)           : 소유권을 옮기고 원본은 비워둠

    return 0;
}
