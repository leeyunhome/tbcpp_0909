// 15_4 std move - 정답 코드
// 원본: Chapter15/15_4 std move/15_4 std move.cpp

#include <iostream>
#include <vector>
#include <string>
#include "AutoPtr.h"
#include "Resource.h"

using namespace std;

// std::swap과 같은 원리: 복사(T tmp = a; a = b; b = tmp;) 대신
// std::move를 사용해서 불필요한 깊은 복사 없이 세 객체의 내용을 맞바꾼다.
template<class T>
void MySwap(T& a, T& b)
{
    T tmp{ std::move(a) };
    a = std::move(b);
    b = std::move(tmp);
}

int main()
{
    {
        // res1이 가지고 있던 소유권을 res2로 "이동"시킨다.
        // std::move(res1)은 res1을 rvalue로 캐스팅해서 이동 생성자가 호출되게 만든다.
        AutoPtr<Resource> res1(new Resource(1000'0000));

        cout << res1.m_ptr << endl;

        AutoPtr<Resource> res2 = std::move(res1);

        cout << res1.m_ptr << endl; // 이동 후 res1.m_ptr은 nullptr
        cout << res2.m_ptr << endl; // res2.m_ptr이 원래 res1의 값을 가짐
    }

    {
        AutoPtr<Resource> res1(new Resource(3));
        res1->setAll(3);

        AutoPtr<Resource> res2(new Resource(5));
        res2->setAll(5);

        res1->print();
        res2->print();

        MySwap(res1, res2); // 복사 없이 스왑

        res1->print();
        res2->print();
    }

    {
        vector<string> v;
        string str = "Hello";

        v.push_back(str); // 복사: str은 그대로 살아있음

        cout << str << endl;
        cout << v[0] << endl;

        v.push_back(std::move(str)); // 이동: str의 내용이 v로 옮겨지고 str은 빈 문자열이 됨

        cout << str << endl;
        cout << v[0] << " " << v[1] << endl;
    }

    {
        std::string x{ "abc" };
        std::string y{ "de" };

        std::cout << "x: " << x << std::endl;
        std::cout << "y: " << y << std::endl;

        MySwap(x, y);

        std::cout << "x: " << x << std::endl;
        std::cout << "y: " << y << std::endl;
    }

    return 0;
}
