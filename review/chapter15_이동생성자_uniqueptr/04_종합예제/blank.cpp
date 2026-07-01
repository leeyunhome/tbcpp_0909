// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// Chapter15 종합예제 - 빈칸채우기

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
        /* [빈칸 1] 힌트: Resource*를 그냥 new로 받지 말고, AutoPtr<Resource> res(new Resource); 처럼 스마트 포인터로 감싸서 예외가 나도 자원이 새지 않게 한다 */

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
        /* [빈칸 2] 힌트: res1의 소유권을 res2로 옮긴다 (대입 연산자 호출 한 줄. AutoPtr::operator= 내부에서 delete m_ptr; m_ptr = a.m_ptr; a.m_ptr = nullptr; 이 일어난다) */

        cout << res1.m_ptr << endl; // res1은 이제 nullptr이어야 한다 (소유권을 넘겼으므로)
        cout << res2.m_ptr << endl; // res2가 원래 res1이 가진 포인터를 가져야 한다
    }

    // 참고: syntax vs. semantics (프로그램의 문법과 의미는 다를 수 있다)
    // 예) string str1("Hello"), str2("World"); str1 + str2; // 문자열 append (수학적 덧셈이 아님)
    //
    // value semantics (copy semantics) : 값을 복사해서 전달
    // reference semantics (pointer)    : 같은 대상을 참조/공유
    // move semantics (move)           : 소유권을 옮기고 원본은 비워둠

    return 0;
}
