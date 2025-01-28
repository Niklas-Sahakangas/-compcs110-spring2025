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



// Funktiossa tulostetaan käyttäjän syötteen mukaan kaikki halutut kaupungit,
// sekä kaupunkien kaikki golfkerhot käyttäen hyväksi tallennettua tietorakennetta.
// param: DATA (tietorakenne)
void places(const DATA& data){
    for(const auto& city_entry: data){
        string city = city_entry.first;
        cout << city <<endl;
        for(const auto& club_entry : city_entry.second){
            string club = club_entry.first;
            cout << "--" << club << endl;
        }
    }
}



// Funktiossa etsitään tietorakenteesta tietyllä avaimella (kaupungin nimi)
// haluttu hyötytieto(kaupungin kerhot).
// param: DATA (tietorakenne), string city(hakuavain)
// return: tuloste halutusta hyötytiedosta
void clubs(const DATA& data, string city){

    auto clubs_in_city = data.find(city);
    if (clubs_in_city == data.end()){
        cout << "Error: The given location not found!" << endl;
    }

    for(const auto& club_entry: clubs_in_city->second){
        string club = club_entry.first;
        cout << "--" << club << endl;
    }
}


// Funktio etsii DATA tietorakenteesta tiettyä kenttää vastaavien pelaajien tiedot
// ja tulostaa ne.
// param: DATA(tietorakenne), club_name (etsitty kenttä)
// return: tuloste pelaaja : tulos
void rounds(const DATA& data, string club_name){
    int inspect = 0;
    for (const auto& city_entry : data) {
        for (const auto& club_entry : city_entry.second) {
            if (club_entry.first == club_name){
                inspect += 1;
            for (const auto& player_entry : club_entry.second) {
                cout << player_entry.name << " : " << player_entry.score << endl;
                }
            }
        }
    }
    if (inspect == 0){
        cout << "Error: The given club not found!"<< endl;
    }
}



void played(const DATA& data, string player){

    int played_rounds = 0;
    vector < int > player_scores;


    // Silmukka käy läpi jokaisen kaupungin ja kerhon ja etsii
    // onko tietty pelaaja pelannut kyseisellä kentällä.
    for(const auto& city_entry: data){
        for(const auto& club_entry : city_entry.second){
            for(const auto &player_entry : club_entry.second){
                if(player_entry.name == player){
                    played_rounds += 1; // Lisätään pelattu kierros
                    player_scores.push_back(player_entry.score); // Lisätään kierroksen tulos.
                }
            }
        }
    }
    if (played_rounds == 0){
        cout << "Error: The player hasn't played any rounds!";
        return;
    }


    sort(player_scores.begin(), player_scores.end());

    if(played_rounds < 3){
        cout << player << " has too few rounds for a handicap:";
        return;
    }

    int num_scores = min(5, static_cast<int>(player_scores.size()));
    vector<int> best_five(player_scores.begin(), player_scores.begin() + num_scores);

    int sum = 0;
    for (int number : best_five) {
        sum += number;
    }
    int HCP = sum / num_scores;

        cout << player <<" has a HCP of " << HCP << " with following results"<< endl;
        for(const auto& city_entry: data){
            for(const auto& club_entry : city_entry.second){
                for(const auto &player_entry : club_entry.second){
                    if(player_entry.name == player){
                    cout << city_entry.first << " : " << club_entry.first << " : " << player_entry.score << endl;
                    }
                }
            }
        }
    }


//void compare(const DATA& data){
    // TODO
//}





int main()
{

    string file_name;
    cout << "Input file: ";
    cin >> file_name;
    cin.ignore();

    DATA data;
    Round Round;
    reading_file(file_name, data); //Tallennetaan tiedoston tiedot ohjelman tietorakenteeseen.


    while (true){

        string input;
        cout << "> ";
        getline(cin,input);


        vector<string>splitted_input = split(input, ' ');
        if (splitted_input.empty()) {
            continue;
        }
        else if (splitted_input[0] == "quit"){
            break;
        }

        else if (splitted_input[0] == "places"){
            places(data);
        }

        else if (splitted_input[0] == "clubs"){
           clubs(data, splitted_input[1]);
        }

        else if (splitted_input[0] == "rounds"){
            if (splitted_input.size() == 2){
                rounds(data, splitted_input[1]);
            }
            else if(splitted_input.size() > 2){
                string club;
                for (size_t i=1; i < splitted_input.size(); ++i){
                    if (i > 1) {
                        club += " "; // Lisää välilyönti, jos ei ole ensimmäinen sana
                    }
                    club += splitted_input[i];
                }
                cout << club << endl;
                rounds(data, club);
                }
        }

        else if (splitted_input[0] == "played"){
            played(data, splitted_input[1]);
        }
        //else if (splitted_input[0] == "compare"){
        //    compare(data,)
        //}
        else{
            cout << "Error: unknown command: " << input << endl;
        }
    }


    return 0;
}

