// 18.5 정규 표현식 소개 - answer.cpp
// std::regex, regex_match, sregex_iterator를 이용한 패턴 매칭 예제입니다.

#include <iostream>
#include <regex>

using namespace std;

int main()
{
    // 숫자 1자리 + '@' + 숫자 1~4자리  형태의 패턴
    // (다른 시도했던 패턴들: "\\d+", "[ab]", "[[:digit:]]{3}", "[A-Z]+", "[A-Z]{1,5}")
    regex re("([0-9]{1})([@])([0-9]{1,4})");

    string str;

    while (true)
    {
        cout << "검사할 문자열을 입력하세요 (예: 3@1234): ";
        if (!getline(cin, str))
            break;

        // regex_match: 문자열 전체가 패턴과 정확히 일치하는지 검사
        if (std::regex_match(str, re))
            cout << "Match" << endl;
        else
            cout << "No match" << endl;

        // sregex_iterator로 문자열 내부에서 패턴에 일치하는 모든 부분(substring)을 찾아 출력
        {
            auto begin = std::sregex_iterator(str.begin(), str.end(), re);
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
