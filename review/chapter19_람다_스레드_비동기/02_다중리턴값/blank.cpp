// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 19.2 C++17 함수에서 여러 개의 리턴값 반환하기 - 빈칸채우기

#include <iostream>
#include <tuple>

using namespace std;

auto my_func()
{
    /* [빈칸 1] 힌트: 정수 123, 456, 789, 10 네 개를 담은 tuple을 반환 */
    return /* 여기 */;
}

int main()
{
    // 구조적 바인딩 : tuple의 각 원소를 개별 변수 a, b, c, d로 한 번에 풀어서 받는다
    /* [빈칸 2] 힌트: my_func()의 반환값을 a, b, c, d 네 변수로 구조적 바인딩 */
    /* 여기 */ = my_func();

    cout << a << " " << b << " " << c << " " << d << endl;

    // 참고: 구조적 바인딩을 쓰지 않으면 std::get<N>으로 하나씩 꺼내야 한다
    auto result = my_func();
    /* [빈칸 3] 힌트: std::get을 이용해 result의 0번째 원소를 꺼내기 */
    cout << /* 여기 */ << " " << get<1>(result) << " " << get<2>(result) << endl;

    return 0;
}
