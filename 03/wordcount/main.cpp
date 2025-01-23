#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <map>
#include <set>
#include <sstream>

using namespace std;

void read_file(string file_name, vector<string>& tiedoston_tiedot){

    ifstream tiedosto_olio(file_name);

    if (not tiedosto_olio){
        cout << "Error! The file " << file_name << " cannot be opened." << endl;
        return;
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
        string maara;
        while (ss >> maara) { // Jakaa sanat välilyöntien perusteella
            sana_ja_rivit[maara].push_back(i); // Lisää rivinumero sanan alle
        }
    }

    //  tulostetaan kaikki sanat
    for (const auto& sana : sana_ja_rivit) {
        set<int> unique_rivit(sana.second.begin(), sana.second.end());
        cout << sana.first << " " << unique_rivit.size() << ": ";
        for (size_t j = 0; j < unique_rivit.size(); ++j) {

            if (j > 0) {
                cout << ", ";
            }
            cout << sana.second[j] + 1;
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

    if (tiedoston_tiedot.empty()){
        return EXIT_FAILURE;
    }

    find_index_and_word(tiedoston_tiedot);

    return 0;
}
