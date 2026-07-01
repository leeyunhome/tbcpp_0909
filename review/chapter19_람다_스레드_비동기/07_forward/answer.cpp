// 19.7 완벽한 전달과 std::forward - 정답 코드
// 원본: Chapter19/19.7 완벽한 전달과 std forward/19.7 완벽한 전달과 std forward.cpp
// 템플릿 함수가 인자를 왼값(L-value)/오른값(R-value) 성질을 그대로 유지한 채
// 다른 함수로 "완벽하게 전달(perfect forwarding)"하는 방법을 정리한 예제입니다.
// 만능 참조(universal reference, T&&)와 std::forward<T>를 함께 사용해야
// func_wrapper에 전달된 인자의 원래 값 종류(L-value/R-value)가 내부 func 호출까지 유지된다.

#include <iostream>
#include <vector>
#include <utility>

using namespace std;

struct MyStruct
{

};

void func(MyStruct& s)
{
    cout << "Pass by L-ref" << endl;
}

void func(MyStruct&& s)
{
    cout << "Pass by R-ref" << endl;
}

// T&& t : 만능 참조(universal reference). T가 추론되면서 L-value/R-value를 모두 받을 수 있다.
template<typename T>
void func_wrapper(T&& t)
{
    // std::forward<T> : t가 원래 L-value였는지 R-value였는지 그대로 유지해서 func에 전달한다.
    // 그냥 t를 넘기면 항상 L-value로 취급되어 func(MyStruct&)만 호출된다.
    func(std::forward<T>(t));
}

int main()
{
    MyStruct s;

    func_wrapper(s);            // s는 L-value -> "Pass by L-ref"
    func_wrapper(MyStruct());   // 임시 객체는 R-value -> "Pass by R-ref"
}
