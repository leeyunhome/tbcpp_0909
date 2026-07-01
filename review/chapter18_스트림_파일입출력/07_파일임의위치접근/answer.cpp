// 18.7 파일의 임의 위치 접근하기 - answer.cpp
// seekg/seekp/tellg를 이용해 파일의 특정 위치를 읽고 쓰는 예제입니다.
// 실행하면 현재 폴더에 my_file.txt 파일이 생성됩니다.

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib> // exit()
#include <sstream>

using namespace std;

int main()
{
    const string filename = "my_file.txt";

    // make a file: a부터 z까지 채운 뒤 개행
    {
        ofstream ofs(filename);

        for (char i = 'a'; i <= 'z'; ++i)
            ofs << i;
        ofs << endl;
    }

    // read the file: seekg로 임의 위치로 이동해서 읽기
    {
        ifstream ifs(filename);

        // ios::beg 기준 5번째 위치(0-based)로 이동 -> 'f'
        ifs.seekg(5, ios::beg);
        cout << (char)ifs.get() << endl;

        // 현재 위치(ios::cur)에서 5칸 더 이동 -> 'l'
        ifs.seekg(5, ios::cur);
        cout << (char)ifs.get() << endl;

        // 파일 끝(ios::end) 기준으로 이동해 전체 길이 확인
        ifs.seekg(0, ios::end);
        cout << "file length = " << ifs.tellg() << endl;

        // 다시 처음으로 이동해서 한 줄 전체 읽기
        ifs.seekg(0, ios::beg);
        string str;
        getline(ifs, str);
        cout << str << endl;
    }

    // read + write: fstream 하나로 읽고 쓰기 모두 수행
    {
        fstream iofs(filename, ios::in | ios::out);

        iofs.seekg(5);
        cout << (char)iofs.get() << endl; // read: 'f'

        // get() 이후 파일 포인터가 이동했으므로, 쓰기 전에 다시 위치를 지정해야 한다
        iofs.seekp(5);
        iofs.put('A'); // write: 'f' -> 'A'
    }

    return 0;
}
