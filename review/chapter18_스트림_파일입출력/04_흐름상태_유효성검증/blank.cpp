// 18.4 흐름 상태와 입력 유효성 검증 - blank.cpp
// 이 파일을 채운 뒤 answer.cpp와 비교해보세요

#include <iostream>
#include <cctype>
#include <string>
#include <bitset>
using namespace std;

void printCharacterClassification(const int& i)
{
    cout << boolalpha;
    cout << "isalnum " << bool(std::isalnum(i)) << endl;
    cout << "isblank " << bool(std::isblank(i)) << endl;
    cout << "isdigit " << bool(std::isdigit(i)) << endl;
    cout << "islower " << bool(std::islower(i)) << endl;
    cout << "isupper " << bool(std::isupper(i)) << endl;
}

void printStates(const std::ios& stream)
{
    cout << boolalpha;
    cout << "good()=" << stream.good() << endl;
    cout << "eof()=" << stream.eof() << endl;
    /* [빈칸 1] 힌트: 스트림이 실패 상태(logic error 등)인지 확인하는 멤버 함수 호출 결과 출력 */
    cout << "bad()=" << stream.bad() << endl;
}

// 문자열 안의 각 문자를 분류해서 출력
void classifyCharacters(const string& str)
{
    for (auto e : str)
    {
        cout << e << endl;
        std::cout << "isdigit " << std::isdigit(e) << endl;
        std::cout << "isblank " << std::isblank(e) << endl;
        std::cout << "isalpha " << std::isalpha(e) << endl;
    }
}

// 문자열이 전부 숫자로만 이루어졌는지 검사
bool isAllDigits(const string& str)
{
    bool ok_flag = true;

    for (auto e : str)
    {
        /* [빈칸 2] 힌트: e가 숫자가 아니면(isdigit이 거짓이면) ok_flag를 false로 만들고 반복 종료(break) */
    }

    return ok_flag;
}

int main()
{
    cout << boolalpha;
    classifyCharacters("1234");
    classifyCharacters("a 1234");

    cout << "1234 is all digits: " << isAllDigits("1234") << endl;
    cout << "a 1234 is all digits: " << isAllDigits("a 1234") << endl;

    // 실제 입력을 받아 상태 플래그와 유효성 검증을 함께 확인
    while (true)
    {
        cout << "문자 하나를 입력하세요 (q 입력시 종료): ";

        char c;
        cin >> c;

        printStates(cin);

        if (cin.fail())
        {
            // 스트림이 실패 상태이면 계속 사용할 수 있도록 상태를 복구해야 한다
            cin.clear();
            /* [빈칸 3] 힌트: 입력 버퍼에 남은 잘못된 문자를 다음 개행까지 무시(ignore) */
            cout << "잘못된 입력입니다. 다시 시도하세요." << endl;
            continue;
        }

        if (c == 'q')
            break;

        printCharacterClassification(c);

        cin.ignore(1024, '\n');
        cout << endl;
    }

    return 0;
}
