// 18.4 흐름 상태와 입력 유효성 검증 - answer.cpp
// 스트림 상태 플래그(good/eof/fail/bad)와 cctype 문자 분류 함수를 이용한
// 입력 유효성 검증 방법을 정리한 예제입니다.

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
    cout << "fail()=" << stream.fail() << endl;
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
        if (!std::isdigit(e))
        {
            ok_flag = false;
            break;
        }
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
            // 버퍼에 남은 잘못된 입력을 다음 개행까지 모두 버린다
            cin.ignore(1024, '\n');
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
