// 18.2 ostream으로 출력하기 - blank.cpp
// 이 파일을 채운 뒤 answer.cpp와 비교해보세요

#include <iostream>
#include <iomanip>

using namespace std;

int main()
{
    // 1) 기본 출력
    cout << -12345 << endl;

    // 2) fill()과 setw(): 채움 문자와 출력 폭 지정
    cout.fill('*');
    cout << std::setw(10) << -12345 << endl;

    // 3) 정렬 방식: left / right / internal
    //    internal은 부호(-)는 맨 왼쪽, 숫자는 오른쪽에 붙이고 사이를 채움 문자로 채운다
    cout << std::setw(10) << std::left << -12345 << endl;
    cout << std::setw(10) << std::right << -12345 << endl;
    /* [빈칸 1] 힌트: 부호는 왼쪽, 숫자는 오른쪽, 사이는 채움 문자로 채우는 정렬 조작자 */
    cout << -12345 << endl;

    // 4) setf()/unsetf()로 서식 플래그 설정: 양수에 + 표시
    /* [빈칸 2] 힌트: 양수 앞에 + 기호를 표시하는 플래그를 setf()로 설정 (std::ios::???) */

    // 5) 진법 변경: setf(hex, basefield) 또는 std::hex 조작자
    cout.setf(std::ios::hex, std::ios::basefield);
    cout.setf(std::ios::uppercase);
    cout << std::hex << std::uppercase;
    cout << 108 << endl;
    cout << 109 << endl;

    // 6) 다시 10진수로 복귀
    cout << std::dec;
    cout << 110 << endl;

    // 7) boolalpha: bool 값을 true/false 문자열로 출력
    /* [빈칸 3] 힌트: bool 값을 숫자(1/0) 대신 true/false 문자열로 출력하게 하는 조작자 */
    cout << true << " " << false << endl;

    // 8) 부동소수점 표기: defaultfloat / fixed / scientific
    cout << std::defaultfloat;
    cout << std::fixed;
    cout << std::scientific << std::uppercase;

    // 9) showpoint + setprecision: 유효자리수 지정
    cout << std::showpoint;
    /* [빈칸 4] 힌트: 출력 유효자리수를 3으로 지정하는 조작자, 이어서 123.456 출력 */
    cout << std::setprecision(4) << 123.456 << endl;
    cout << std::setprecision(5) << 123.456 << endl;
    cout << std::setprecision(6) << 123.456 << endl;
    cout << std::setprecision(7) << 123.456 << endl;

    // 10) unsetf()로 플래그 해제
    cout.unsetf(std::ios::showpos);
    cout << 109 << endl;

    return 0;
}
