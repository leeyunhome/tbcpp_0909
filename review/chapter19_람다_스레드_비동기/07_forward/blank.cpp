// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 19.7 완벽한 전달과 std::forward - 빈칸채우기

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
/* [빈칸 1] 힌트: 만능 참조로 인자를 받는 함수 선언, 매개변수 이름은 t */
void func_wrapper(/* 여기 */)
{
    // std::forward<T> : t가 원래 L-value였는지 R-value였는지 그대로 유지해서 func에 전달한다.
    // 그냥 t를 넘기면 항상 L-value로 취급되어 func(MyStruct&)만 호출된다.
    /* [빈칸 2] 힌트: t의 원래 value 종류(L-value/R-value)를 유지해서 func에 전달 */
    func(/* 여기 */);
}

int main()
{
    MyStruct s;

    func_wrapper(s);            // s는 L-value -> "Pass by L-ref"
    func_wrapper(MyStruct());   // 임시 객체는 R-value -> "Pass by R-ref"
}
