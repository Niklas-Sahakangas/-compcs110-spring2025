#include <iostream>
#include <fstream>
#include <map>

using namespace std;

void read_file(string filename, map < string, int>scores);

    ifstream tiedosto_olio(filename);

    if (not file)

int main()
{
    string file_name;
    cout << "Input file: ";
    cin >> file_name;

    map< string, int> scores;

    read_file(file_name, scores);


    return 0;
}
