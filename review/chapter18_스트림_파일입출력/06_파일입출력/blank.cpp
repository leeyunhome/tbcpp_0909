// 18.6 기본적인 파일 입출력 - blank.cpp
// 이 파일을 채운 뒤 answer.cpp와 비교해보세요
// 실행하면 현재 폴더에 my_first_file.dat 파일이 생성(누적)됩니다.

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib> // exit()
#include <sstream>

using namespace std;

int main()
{
    // writing
    {
        // ios::app: 파일 끝에 덧붙여 쓰기, ios::binary: 바이너리 모드로 열기
        /* [빈칸 1] 힌트: "my_first_file.dat" 파일을 append 모드(std::ios::app)로 여는 ofstream 객체 ofs 생성 */

        if (!ofs)
        {
            cerr << "Couldn't open file " << endl;
            exit(1);
        }

        // stringstream으로 먼저 내용을 조립한 뒤, 길이 + 내용을 바이너리로 기록
        stringstream ss;
        ss << "Line 3" << endl;
        ss << "Line 4" << endl;
        string str = ss.str();

        unsigned str_length = static_cast<unsigned>(str.size());
        ofs.write((char*)&str_length, sizeof(str_length));
        ofs.write(str.c_str(), str_length);
    }

    // reading
    {
        ifstream ifs("my_first_file.dat", ios::binary);

        if (!ifs)
        {
            cerr << "Cannot open file" << endl;
            exit(1);
        }

        // 기록할 때와 동일한 순서로 길이를 먼저 읽고, 그 길이만큼 내용을 읽는다
        unsigned str_len = 0;
        /* [빈칸 2] 힌트: str_len 변수에 sizeof(str_len) 바이트만큼 이진 데이터를 읽어들이는 함수 호출 (ifs.read) */

        string str;
        str.resize(str_len);
        /* [빈칸 3] 힌트: str_len 바이트만큼 str 내부 버퍼(&str[0])로 이진 데이터를 읽어들이는 함수 호출 */

        cout << str << endl;
    }

    return 0;
}
