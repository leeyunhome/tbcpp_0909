// 19.2 C++17 함수에서 여러 개의 리턴값 반환하기 - 정답 코드
// 원본: Chapter19/19.2 C++ 17 함수에서 여러 개의 리턴값 반환하기/19.2 C++ 17 함수에서 여러 개의 리턴값 반환하기.cpp
// std::tuple과 구조적 바인딩(structured binding, C++17)을 이용해
// 함수에서 여러 값을 한 번에 반환하고 받는 방법을 정리한 예제입니다.

#include <iostream>
#include <tuple>

using namespace std;

auto my_func()
{
    return tuple(123, 456, 789, 10);
}

int main()
{
    // 구조적 바인딩 : tuple의 각 원소를 개별 변수 a, b, c, d로 한 번에 풀어서 받는다
    auto [a, b, c, d] = my_func();

    cout << a << " " << b << " " << c << " " << d << endl;

    // 참고: 구조적 바인딩을 쓰지 않으면 std::get<N>으로 하나씩 꺼내야 한다
    auto result = my_func();
    cout << std::get<0>(result) << " " << get<1>(result) << " " << get<2>(result) << endl;

    return 0;
}
