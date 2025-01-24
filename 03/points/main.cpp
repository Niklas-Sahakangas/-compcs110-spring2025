#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>

using namespace std;

void read_file(string filename, map <string, int>& scores){

    ifstream tiedosto_olio(filename);

    if (not tiedosto_olio){
        cout << "Error! The file " << filename << " cannot be opened." << endl;
        return;
    }
    string rivi;
    while (getline(tiedosto_olio, rivi)){
        size_t erotin = rivi.find(":");
        string eka = rivi.substr(0, erotin);
        int pistemaara = stoi(rivi.substr(erotin + 1));
        scores[eka] += pistemaara;

    }

    tiedosto_olio.close();

}


int main()
{
    string file_name;
    cout << "Input file: ";
    cin >> file_name;

    map<string, int> scores;

    read_file(file_name, scores);

    if (scores.empty()){
        return EXIT_FAILURE;
    }
    cout << "Final scores:" << endl;
    for (const auto& pari : scores){
        cout << pari.first << ": " << pari.second <<endl;
    }
    return 0;
}
