// 18.6 기본적인 파일 입출력 - answer.cpp
// ofstream/ifstream을 이용한 텍스트/바이너리 파일 입출력을 정리한 예제입니다.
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
        ofstream ofs("my_first_file.dat", ios::app);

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

        // ofs.close(); // ofstream 소멸자가 자동으로 닫아주므로 필수는 아님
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
        ifs.read((char*)&str_len, sizeof(str_len));

        string str;
        str.resize(str_len);
        ifs.read(&str[0], str_len);

        cout << str << endl;

        // ifs.close(); // ifstream 소멸자가 자동으로 닫아주므로 필수는 아님
    }

    return 0;
}
