// 18.1 istream으로 입력받기 - blank.cpp
// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
//
// 주의: 아래 단계들은 하나의 cin 스트림을 순서대로 계속 이어서 사용합니다.
// 즉, 앞 단계에서 다 읽지 못하고 남긴 내용이 다음 단계의 입력이 됩니다.
// 아래처럼 한 줄씩 입력하면 각 단계의 의도를 확인하기 쉽습니다.
//   hello              (1: >> 로 한 토큰 읽기)
//   world              (2: putback('A') 이후 "A" + 다음 토큰 확인)
//   10 3.14            (3: int, float 함께 읽기)
//   get으로 읽을 문장   (4-1: get(): 개행을 버퍼에 남김)
//                      (4-2: getline(): 위에서 남은 개행을 즉시 소비)
//   string getline 문장 (5: 전역 getline(cin, string))
//   abcdefgh           (6: setw(5)로 4글자씩 끊어 읽기)
//
// 실행해보면 3단계에서 i=0, f=0, fail()=true 가 나오는데 이것은 버그가 아니라
// 의도된 결과입니다: 2단계에서 putback('A') 후 다음 토큰이 "A" 하나로 끝나버려서
// (뒤에 개행이 왔기 때문) "world"가 그대로 남고, 3단계 cin >> i 가 "world"를
// 정수로 해석하려다 실패(failbit)합니다. cin.clear()를 호출하지 않으면 그 뒤로도
// 스트림이 실패 상태로 남아 4~6단계도 정상 동작하지 않습니다. 04_흐름상태_유효성검증
// 예제에서 배우는 clear()+ignore() 조합이 왜 필요한지를 보여주는 좋은 예시입니다.

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

int main()
{
    // 1) 기본 >> 연산자로 공백(whitespace) 단위 토큰 읽기
    char buf[1024];

    cin >> buf;
    cout << buf << endl;

    // 2) putback(): 마지막으로 읽은 문자 자리에 원하는 문자를 되돌려 넣기
    //    (unget()은 방금 읽은 문자를 그대로 되돌리고, putback()은 원하는 문자로 대체해서 되돌린다)
    /* [빈칸 1] 힌트: 문자 'A'를 스트림에 되돌려 넣는 멤버 함수 호출 (cin.???('A');) */
    cin >> buf;
    cout << buf << endl;

    // 3) 여러 타입을 한 번에 입력받기
    int i;
    float f;

    cin >> i >> f;
    cout << i << " " << f << endl;

    // 4) get()/getline() 멤버 함수로 문자 배열에 읽기, gcount()로 읽은 개수 확인
    char buf2[100];

    /* [빈칸 2] 힌트: buf2에 최대 100자까지 읽어들이는 get() 멤버 함수 호출 */
    cout << cin.gcount() << " " << buf2 << endl;

    cin.getline(buf2, 100);
    cout << cin.gcount() << " " << buf2 << endl;

    // 5) std::string과 전역 getline() 함수
    string strBuf;

    /* [빈칸 3] 힌트: std::string에 한 줄을 읽어들이는 전역 getline() 함수 호출 (인자: cin, strBuf) */
    cout << cin.gcount() << " " << strBuf << endl;

    // 6) setw()로 >> 입력 시 최대 글자 수 제한 (버퍼 오버플로 방지)
    char buf3[5];

    /* [빈칸 4] 힌트: 다음 >> 입력의 최대 글자 수를 5로 제한하는 조작자를 cin에 적용 */
    cout << buf3 << endl;

    cin >> setw(5) >> buf3;
    cout << buf3 << endl;

    cin >> setw(5) >> buf3;
    cout << buf3 << endl;

    return 0;
}
