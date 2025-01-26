/* Golf
 *
 * Kuvaus:
 *   Ohjelma lukee golf-tuloksia syötetiedostosta, jonka rivit
 * ovat muotoa:
 * paikkakunta;kerhon_nimi;pelaajan_nimi;tulos.
 * Ohjelma tarkistaa, että tiedoston kultakin riviltä löytyy edellä
 * mainitut neljä datakenttää.
 *   Tiedostosta löytyvät tiedot kerätään sopivaan tietorakenteeseen, joka
 * koostuu STL:n säiliöistä ja tietueista. Tämän jälkeen käyttäjä voi
 * tehdä hakuja tietorakenteeseen käyttämällä komentoja places, clubs,
 * rounds, played ja compare. Komennoilla on eri määrä parametreja,
 * ja ohjelma tarkistaa, että käyttäjä antoi oikean määrän parametreja
 * ja että parametrit (paikkakunta, kerho, pelaaja)
 * löytyvät tietorakenteesta.
 *   Ohjelman toiminnan voi lopettaa komennolla quit.
 *
 * Ohjelman kirjoittaja
 * Nimi: Niklas Sahakangas
 * Opiskelijanumero: 152132729
 * Käyttäjätunnus: sknisa
 * E-Mail: niklas.sahakangas@tuni.fi
 *
 * Huomioita ohjelmasta ja sen toteutuksesta:
 *
 * */


#include <iostream>
#include <algorithm>
#include <fstream>
#include <vector>
#include <set>
#include <map>
#include <string>
#include <sstream>

using namespace std;

struct Round
{
    string name;
    int score;
};



// Alustetaan tietorakenne, johon tallennetaan tietyllä hakuavaimella hyötydataa.
//Käytetään pelaaja-kierros datan tallentamiseen struct rakennetta.
//           Kaupunki    Kerho       Pelaajan tiedot
using DATA = map<string, map<string, vector< Round>>>;




// Funktio, joka jakaa merkkijonon osiin erotinmerkin perusteella
vector<string> split(const string& line, char delimiter) {
    vector<string> strings; // Tähän tallennetaan osat
    string token;
    istringstream tokenstream(line);

    // Käydään merkkijono läpi ja jaetaan se osiin
    while (getline(tokenstream, token, delimiter)) {
        strings.push_back(token);
    }

    return strings;
}





// Luodaan funktio, joka lukee tiedoston datan ja tallentaa sen valittuun tietorakenteeseen.
// Param: file_name (tiedoston nimi, jota halutaan lukea), DATA (Tietorakenne, johon tiedot tallennetaan)
// Return: DATA (Täydennetty tietorakenne tiedoston tiedoilla)
bool reading_file(string file_name, DATA& DATA ){

    ifstream fileread(file_name);
    string line;


    //Ehto, joka tarkastaa voidaanko tiedosto avata.
    if (not fileread){
        cout << "Error: The specified file cannot be opened!"<< endl;
        return EXIT_FAILURE;
    }

    while(getline(fileread,line)){

        // Ehto, joka tarkastaa onko tarkasteltu rivi tyhjä.
        if (line.empty()){
            cout << "Error: A line has an empty value!" << endl;
            return EXIT_FAILURE;
        }

        vector<string> splitted_line = split(line, ';');

        // Tarkastetaan onko kaikki tarvittavat tiedot.
        if (splitted_line.size() != 4){
           cout << "Error: The specified file has an erroneous line!";
           return EXIT_FAILURE;
        }

        string town = splitted_line[0];
        string club = splitted_line[1];
        string player = splitted_line[2];
        int score = stoi(splitted_line[3]);

        // Lisätään saadut tiedot DATA tietorakenteeseen.
        DATA[town][club].push_back({player, score});
    }

    return EXIT_SUCCESS;
}



void places(const DATA& data){
    // TODO

void clubs(const DATA& data, string city){
    // TODO
}

void rounds(const DATA& data){
    // TODO
    }

void played(const DATA& data){
    // TODO
}

void compare(const DATA& data){
    // TODO
}
int main()
{

    string file_name;
    cout << "Input file: ";
    cin >> file_name;

    DATA data;
    reading_file(file_name, data);

    string input;
    cout << "> ";
    getline(cin,input);


    vector<string>splitted_input = split(input, ' ');


    while (splitted_input[0] != "quit"){

        if (splitted_input[0] == "places"){
            places(data)
        }
        if (splitted_input[0] == "clubs"){
            clubs(data, splitted_input[1])
        }
        if (splitted_input[0] == "rounds"){
            rounds(data, splitted_input[2])
        }
        if (splitted_input[0] == "played"){
            played(data, )
        }
        if (splitted_input[0] == "compare"){

        }else{
            cout << "Error: unknown command: " << input;
        }
    }


    return 0;
}
}
