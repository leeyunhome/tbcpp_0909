// 18.3 문자열 스트림 - blank.cpp
// 이 파일을 채운 뒤 answer.cpp와 비교해보세요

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
    /* [빈칸 1] 힌트: stringstream의 내부 버퍼를 빈 문자열로 교체하는 함수 호출 */
    os.clear();

    os << "Hello";
    cout << os.str() << endl; // "Hello"

    // 3) 다시 초기화 후, >> 로 문자열 스트림에서 값을 읽어오기 (문자열 -> 숫자)
    os.str(string());
    /* [빈칸 2] 힌트: eof 등 이전 상태 플래그를 초기화하는 함수 호출 (버퍼 교체만으로는 부족) */

    os << "12345 67.89";

    int i2;
    double d2;

    /* [빈칸 3] 힌트: stringstream에서 int, double 순서로 값을 추출(>>)해서 i2, d2에 저장 */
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
