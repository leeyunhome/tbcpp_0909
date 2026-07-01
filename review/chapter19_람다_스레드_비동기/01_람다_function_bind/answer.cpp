// 19.1 람다 함수와 std::function, std::bind, for_each - 정답 코드
// 원본: Chapter19/19.1 람다 함수와 stdfunction stdbind, for_each/19.1 람다 함수와 stdfunction stdbind, for_each.cpp
// 람다의 캡처 문법([], [=], [&]), std::function을 통한 함수 포인터/람다의 통일된 저장,
// std::bind와 std::placeholders를 이용한 인자 바인딩을 정리한 예제입니다.

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

void goodbye(const string& s)
{
    cout << "Goodbye " << s << endl;
}

class Object
{
public:
    void hello(const string& s)
    {
        cout << "Hello " << s << endl;
    }
};

int main()
{
    // lambda-introducer  [ ]
    // lambda-parameter-declaration ( )
    // lambda-return-type-clause -> type
    // compound-statement { }
    auto func = [](const int& i) -> void { cout << "Hello, World!" << " " << i << endl; };

    func(123);

    // 람다를 만든 즉시 바로 호출(즉시 실행 람다)
    [](const int& i) -> void { cout << "Hello, World!" << " " << i << endl; }(7);

    {
        string name = "JackJack";
        // [=] : 바깥 스코프의 변수를 값으로 복사해서 캡처
        [=]() {std::cout << name << endl; }();
    }

    vector<int> v;
    v.push_back(1);
    v.push_back(2);

    auto func2 = [](int val) -> void {cout << val << endl; };
    for_each(v.begin(), v.end(), [](int val) {cout << val << endl; });

    cout << []() -> int { return 1; }() << endl;

    // std::function : 일반 함수, 람다, 멤버 함수 포인터 등을 통일된 타입으로 저장
    std::function<void(int)> func3 = func2;
    func3(123);

    // std::bind : 함수(또는 함수 객체)의 인자를 미리 고정해서 새로운 호출 가능 객체를 만든다
    std::function<void(void)>func4 = std::bind(func3, 456);
    func4();

    // https://en.cppreference.com/w/cpp/utility/functional/placeholders
    {
        Object instance;
        // std::placeholders::_1 : 실제 호출 시점에 전달되는 첫 번째 인자가 들어갈 자리
        auto f = std::bind(&Object::hello, &instance, std::placeholders::_1);

        f(string("World"));

        auto f2 = std::bind(&goodbye, std::placeholders::_1);

        f2(string("World"));
    }

    return 0;
}
