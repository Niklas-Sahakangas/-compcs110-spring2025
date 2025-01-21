#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>
#include <sstream>

using namespace std;

void read_file(string file_name, vector<string>& tiedoston_tiedot){

    ifstream tiedosto_olio(file_name);

    if (not tiedosto_olio){
        cout << "Error! The file " << file_name << " cannot be opened." << endl;
    }
    string rivi;
    while (getline(tiedosto_olio, rivi)){
        tiedoston_tiedot.push_back(rivi);
    }

    tiedosto_olio.close();

}

void find_index_and_word(const vector<string>& tiedoston_tiedot) {
    map<string, vector<int>> sana_ja_rivit; // Map joka tallentaa sanan ja rivien listan

    for (size_t i = 0; i < tiedoston_tiedot.size(); ++i) {
        stringstream ss(tiedoston_tiedot[i]);
        string sana;
        while (ss >> sana) { // Jakaa sanat välilyöntien perusteella
            sana_ja_rivit[sana].push_back(i); // Lisää rivinumero sanan alle
        }
    }

    //  tulostetaan kaikki sanat
    for (const auto& pari : sana_ja_rivit) {
        cout << pari.first << " " << pari.second.size() << ": ";
        for (int rivi : pari.second) {
            cout << rivi + 1<< ", ";
        }
        cout << endl;
    }

}

int main()
{
    string file_name;
    cout << "Input file: ";
    cin >> file_name;

    vector<string>tiedoston_tiedot;

    read_file(file_name,tiedoston_tiedot);

    find_index_and_word(tiedoston_tiedot);

    return 0;
}
