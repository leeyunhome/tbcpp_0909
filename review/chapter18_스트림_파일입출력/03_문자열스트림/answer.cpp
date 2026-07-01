// 18.3 문자열 스트림 - answer.cpp
// std::stringstream을 이용한 문자열 <-> 다른 자료형 변환을 정리한 예제입니다.

#include <iostream>
#include <sstream>
using namespace std;

int main()
{
    stringstream os;

    // 1) << 로 다양한 타입을 문자열 스트림에 쓰기 (숫자 -> 문자열)
    int i = 12345;
    double d = 67.89;

    os << i << " " << d;
    cout << os.str() << endl; // "12345 67.89"

    // 2) str()과 clear()로 스트림 내용/상태 초기화
    //    str(string())으로 버퍼를 비우고, clear()로 eof 등 상태 플래그를 초기화해야
    //    스트림을 다시 정상적으로 사용할 수 있다
    os.str(string());
    os.clear();

    os << "Hello";
    cout << os.str() << endl; // "Hello"

    // 3) 다시 초기화 후, >> 로 문자열 스트림에서 값을 읽어오기 (문자열 -> 숫자)
    os.str(string());
    os.clear();

    os << "12345 67.89";

    int i2;
    double d2;

    os >> i2 >> d2;
    cout << i2 << "|" << d2 << endl; // "12345|67.89"

    // 4) 공백으로 구분된 단어 여러 개를 문자열로 추출
    os.str(string());
    os.clear();

    os << "12345 67.89";

    string str1;
    string str2;

    os >> str1 >> str2;
    cout << str1 << "|" << str2 << endl; // "12345|67.89"

    return 0;
}
