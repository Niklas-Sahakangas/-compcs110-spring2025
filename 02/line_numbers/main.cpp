#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

string tiedoston_luku(string input_file){
    
    ifstream tiedosto_olio(input_file);
    string sisalto;

    if (not tiedosto_olio){
        cout << "Error! The file " << input_file << " cannot be opened." << endl;
        exit (EXIT_FAILURE);

    } else {
        string rivi; // Luetaan tiedoston rivit ja tallennetaan ne muuttujaan rivi
        while (getline(tiedosto_olio,rivi)){
            sisalto += rivi + "\n";
        }
    }

    tiedosto_olio.close();

    return sisalto;
}


void tiedoston_kirjoitus(string output_file, string sisalto){

    // Funktiossa avataan kirjoitettava tiedosto ja while loopin avulla kirjoitetaan riveittäin sisalto muuttujan tiedot
    // Jokaisen rivin alkuun lisätään myös rivin numero

    ofstream tiedosto_olio1(output_file);


    stringstream tiedoston_rivi(sisalto);
    string rivi;
    int rivinumero = 1;

    while(getline(tiedoston_rivi, rivi)){
    tiedosto_olio1 << rivinumero << " " << rivi <<endl;
    rivinumero += 1;
    }
    tiedosto_olio1.close();
}

int main()
{
    string input_file = "";
    cout << "Input file: ";
    getline(cin, input_file);

    string output_file ="";
    cout << "Output file: ";
    getline(cin, output_file);

    
    string sisalto = tiedoston_luku(input_file);

    tiedoston_kirjoitus(output_file, sisalto);

    return 0;
}
