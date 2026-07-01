// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 19.8 자료형 추론 auto와 decltype - 빈칸채우기
// Reference : http://thbecker.net/articles/auto_and_decltype/section_01.html

#include <iostream>
#include <vector>
#include <algorithm> // std::min

using namespace std;

class Examples
{
public:
    void ex1()
    {
        std::vector<int> vect;
        // 기존 방식 : 반복자의 정확한 타입을 직접 명시
        for (std::vector<int>::iterator itr = vect.begin(); itr != vect.end(); ++itr)
            cout << *itr;

        // auto : vect.begin()의 반환 타입을 그대로 추론 (std::vector<int>::iterator)
        /* [빈칸 1] 힌트: 반복자의 정확한 타입을 직접 쓰지 않고 자동으로 추론하는 키워드 */
        for (/* 여기 */ itr = vect.begin(); itr != vect.end(); itr++)
            cout << *itr;

        // 범위 기반 for문에서도 auto를 사용할 수 있다 (원소를 복사해서 받음)
        for (auto itr : vect) // for (const auto & itr : vect)
            cout << itr;
    }

    void ex2()
    {
        int x = int();

        // auto_x의 타입은 int (x를 그대로 복사)
        auto auto_x = x;

        const int& crx = x;

        // auto는 기본적으로 참조와 top-level const를 제거하고 추론한다.
        // 따라서 auto_crx1의 타입은 "const int&"가 아니라 int이다.
        auto auto_crx1 = crx;

        // auto& 로 명시하면 참조가 유지되고, const auto&로 쓰면 const int&가 된다.
        /* [빈칸 2] 힌트: crx를 그대로 참조하며 const까지 유지하는 선언 (auto_crx2의 타입은 const int&) */
        /* 여기 */ auto_crx2 = crx;

        volatile int vx = 1024;

        // auto도 auto_x와 마찬가지로 volatile 한정자를 제거하고 추론한다 (avx의 타입은 int)
        auto avx = vx;

        // volatile을 유지하려면 명시적으로 volatile auto로 선언해야 한다
        volatile auto vavx = vx;
    }

    // 매개변수를 값으로 받으면(T arg) 불필요한 복사가 발생할 수 있어
    // const T&로 받아 복사를 피하는 것이 일반적인 관용구다.
    template<class T>
    void func_ex3(const T& arg)
    {}

    void ex3()
    {
        const int& crx = 123;

        func_ex3(crx);
    }

    void ex4()
    {
        const int c = 0;
        // auto&로 c를 참조하면 const가 유지되어 rc의 타입은 const int&가 된다.
        /* [빈칸 3] 힌트: c를 그대로 참조하는 선언 (& 필요) */
        /* 여기 */ rc = c;
        //rc = 123; // error : rc는 const int&이므로 값을 변경할 수 없다
    }
};

int main()
{
    Examples examples;

    examples.ex1();
    examples.ex2();
    examples.ex3();
    examples.ex4();
}
