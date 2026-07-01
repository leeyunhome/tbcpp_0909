// 18.5 정규 표현식 소개 - blank.cpp
// 이 파일을 채운 뒤 answer.cpp와 비교해보세요

#include <iostream>
#include <regex>

using namespace std;

int main()
{
    // 숫자 1자리 + '@' + 숫자 1~4자리  형태의 패턴을 만들어보세요
    // (힌트: [0-9]{1} 같은 문자 집합/개수 표현을 조합)
    /* [빈칸 1] 힌트: 정규식 패턴 문자열 "([0-9]{1})([@])([0-9]{1,4})" 로 regex 객체 re 생성 */

    string str;

    while (true)
    {
        cout << "검사할 문자열을 입력하세요 (예: 3@1234): ";
        if (!getline(cin, str))
            break;

        // regex_match: 문자열 전체가 패턴과 정확히 일치하는지 검사
        /* [빈칸 2] 힌트: str 전체가 정규식 re와 정확히 일치하는지 검사하는 함수 (std::regex_match) */
            cout << "Match" << endl;
        else
            cout << "No match" << endl;

        // sregex_iterator로 문자열 내부에서 패턴에 일치하는 모든 부분(substring)을 찾아 출력
        {
            /* [빈칸 3] 힌트: str의 begin~end 범위에서 re와 일치하는 부분을 순회하는 반복자 생성 (std::sregex_iterator) */
            auto end = std::sregex_iterator();
            for (auto itr = begin; itr != end; ++itr)
            {
                std::smatch match = *itr;
                cout << match.str() << " ";
            }
            cout << endl;
        }

        cout << endl;
    }

    return 0;
}
