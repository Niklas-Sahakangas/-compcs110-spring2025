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




// Funktio, joka jakaa merkkijonon osiin erotinmerkin perusteella.
// Jos syöte sisältää esimerkiksi nimen arvoilla etunimi-sukunimi, kirjoitetaan tiedot
// lainausmerkkeihin ja tallennetaan yhdeksi vektorin alkioksi.
// param: line(syöte), delimiter(erotinmerkki)
vector<string> split(const string& line, char delimiter) {
    vector<string> strings;
    istringstream tokenstream(line);
    string token;
    bool inQuotes = false;
    string word;

    for (char ch : line) {
        if (ch == '"') {
            inQuotes = !inQuotes; // Vaihdetaan lainausmerkkien tilaa
        } else if (ch == delimiter and not inQuotes) {
            // Jos erotinmerkki ja ei olla lainausmerkkien sisällä, lisätään osa
            strings.push_back(word);
            word.clear();
        } else {
            word += ch; // Lisätään merkki nykyiseen osaan
        }
    }

    // Lisätään viimeinen osa
    if (!word.empty()) {
        strings.push_back(word);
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
        return false;
    }

    while(getline(fileread,line)){

        vector<string> splitted_line = split(line, ';');

        // Ehto, joka tarkastaa onko tarkasteltu rivi tyhjä.
        if (splitted_line.empty()){
            cout << "Error: A line has an empty value!" << endl;
            return false;
        }


        // Tarkastetaan onko kaikki tarvittavat tiedot.
        else if (splitted_line.size() != 4){
           cout << "Error: The specified file has an erroneous line!";
           return false;
        }

        string town = splitted_line[0];
        string club = splitted_line[1];
        string player = splitted_line[2];
        int score = stoi(splitted_line[3]);

        // Lisätään saadut tiedot DATA tietorakenteeseen.
        DATA[town][club].push_back({player, score});
    }


    return true;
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
        return;
    }

    for(const auto& club_entry: clubs_in_city->second){
        string club = club_entry.first;
        cout << "--" << club << endl;
    }
}



// Funktio etsii DATA tietorakenteesta tiettyä kenttää vastaavien pelaajien tiedot
// ja tulostaa ne. Mikäli etsitty kenttä löytyy lisätään tarkastus muuttujaan arvo.
// param: DATA(tietorakenne), club_name (etsitty kenttä)
// return: tuloste pelaaja : tulos
void rounds(const DATA& data, string club_name){
    int inspect = 0;
    vector < pair<string, int >> results; // Tähän tallennetaan etsityt pelaajan tiedot


    for (const auto& city_entry : data) {
        for (const auto& club_entry : city_entry.second) {
            if (club_entry.first == club_name){
                inspect += 1;
            for (const auto& player_entry : club_entry.second) {
                results.push_back({player_entry.name,player_entry.score});
                }
            }
        }
    }
    if (inspect == 0){
        cout << "Error: The given club not found!"<< endl;
    }

    // Järjestetään suuruusjärjestykseen
    sort(results.begin(), results.end(), [](auto& a, auto& b) {return a.second < b.second;});

    for (const auto& reverse_player_entry: results){
        if (reverse_player_entry.second > 0){
            cout << reverse_player_entry.first << " : +" << reverse_player_entry.second << endl;
        }
        else{
            cout << reverse_player_entry.first << " : " << reverse_player_entry.second << endl;
        }
    }
}



// Funktio, jossa käydään läpi jokaisen kaupungin ja kerhon ja etsii
// onko tietty pelaaja pelannut kyseisellä kentällä.
// Param: DATA (tietorakenne), player (etsitty pelaaja)
// return: vector player_scores (pelaajan tulokset vektorimuodossa)
vector < int > player_scores_in_vector(DATA data, string player){
    vector < int > player_scores;

    for(const auto& city_entry: data){
        for(const auto& club_entry : city_entry.second){
            for(const auto &player_entry : club_entry.second){
                if(player_entry.name == player){
                    player_scores.push_back(player_entry.score); // Lisätään kierroksen tulos.
                }
            }
        }
    }
    return player_scores;
}




// Funktio, joka laskee tietyn pelaajan golf-tasoituksen pelattujen
// kierrosten perusteella.
// param: vector player_scores (vektori tuloksista)
// return: HCP (laskettu tasoitus)
double calculateHCP(vector<int> player_scores){
    sort(player_scores.begin(), player_scores.end());
    int num_scores = min(5, static_cast<int>(player_scores.size()));
    vector<int> best_five(player_scores.begin(), player_scores.begin() + num_scores);

    double sum = 0.0;
    for (int number : best_five) {
        sum += number;
    }
    double HCP = sum / num_scores;
    return HCP;


}




// Funktiossa tarkastellaan pelattujen kierrosten avulla voidaanko tietylle
// pelaajalle laskea tasoitus ja mikä tasoitus on, sekä palautetaan käyttäjälle
// tiedot.
// param: DATA (tietorakenne), player(etsitty pelaaja)
// return: HCP (jos se voidaan laskea), pelatut kierrokset
void played(const DATA& data, string player){

    vector < tuple<string,string, int >> results; // Tähän tallennetaan etsityt pelaajan tiedot


    for (const auto& city_entry : data) {
        for (const auto& club_entry : city_entry.second) {
            for (const auto& player_entry : club_entry.second) {
                if(player_entry.name == player)
                results.push_back({city_entry.first, club_entry.first, player_entry.score});
                }
            }
        }

    if (results.size() == 0){
        cout << "Error: The player hasn't played any rounds!" << endl;
        return;
    }

    sort(results.begin(), results.end(), [](auto& a, auto& b) {return get<2>(a) < get<2>(b);});

    if(results.size() < 3){
        cout << player << " has too few rounds for a handicap:" << endl;
        for (const auto& [city, club, score] : results){
            cout <<  city << " : " << club << " : ";
            if (score > 0){
                cout << "+"<< score << endl;
            } else{
                cout << score << endl;
            }
        }
        return;
    }

    vector<int> player_scores;
    for (const auto& [city, club, score] : results) {
        player_scores.push_back(score);
    }
    double HCP = calculateHCP(player_scores);

    cout << player <<" has a HCP of " << HCP << " with following results:"<< endl;
    for (const auto& [city, club, score] : results){
        cout <<  city << " : " << club << " : ";
        if (score > 0){
            cout << "+"<< score << endl;
        } else{
            cout << score << endl;
        }
    }

}



// Funktiossa tarkastellaan kahden pelaajan pelaamia golf kierroksia ja tulostetaan käyttäjälle
// tieto, miten pelaajat ovat pelanneet verrattuna toisiinsa.
// param: DATA(tietorakenne), player1(tarkasteltava pelaaja1), player2(tarkasteltava pelaaja(2))
// return: tulostaa vertailutiedot
void compare(const DATA& data, string player1, string player2){

    vector <int> first_data = player_scores_in_vector(data, player1);
    double HCP = calculateHCP(first_data);

    if(first_data.size() == 0){
        cout << player1 << " has played no rounds of golf"<< endl;
        HCP = 55;
    } else if(first_data.size() > 0){
        cout << player1 << " has played "<< first_data.size() << " rounds of golf, with HCP of " <<HCP << endl;
    }


    vector <int> second_data = player_scores_in_vector(data, player2);
    double HCP2 = calculateHCP(second_data);

    if(second_data.size() == 0){
        cout << player2 << " has played no rounds of golf"<< endl;
        HCP2 = 55;
    } else if(second_data.size() > 0){
        cout << player2 << " has played "<< second_data.size() << " rounds of golf, ";
            if (second_data.size() < 3){
               cout << "but hasn't played enough for a handicap" << endl;
            }
            else {cout << "with HCP of " << HCP2 << endl;}
    }

    // Tulostetaan kommentit pelatuista/pelaamattomista kierroksista.
    if (first_data.size()<3 and second_data.size()<3){
        cout << "Either hasn't played enough golf" << endl;
    }
    else if (HCP == HCP2){
        cout << "Both have played as good golf" << endl;
    } else if (HCP < HCP2){
        cout << player1 << " has played better golf" << endl;
    } else if (HCP > HCP2){
        cout << player2 << " has played better golf" << endl;
    }


}





int main()
{

    string file_name;
    cout << "Input file: ";
    cin >> file_name;
    cin.ignore();

    DATA data;
    Round Round;
    if (not reading_file(file_name, data)){ //Tallennetaan tiedoston tiedot ohjelman tietorakenteeseen.
        return EXIT_FAILURE;
    }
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
            if (splitted_input.size() > 1){
                cout << "Error: In command: " << splitted_input[0]<< endl;
            }
            else{
                places(data);
           }
        }

        else if (splitted_input[0] == "clubs"){
            if (splitted_input.size() > 2){
                cout << "Error: In command: " << splitted_input[0]<< endl;
            }
            else{
                clubs(data,splitted_input[1]);
           }
        }

        else if (splitted_input[0] == "rounds"){
            if (splitted_input.size() < 2){
                cout << "Error: In command: " << splitted_input[0]<< endl;
            }
            else if (splitted_input.size() == 2){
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
            if (splitted_input.size() < 2){
                cout << "Error: In command: " << splitted_input[0]<< endl;
            }
            if (splitted_input.size() == 2){
                played(data, splitted_input[1]);
            }
            else if(splitted_input.size() > 2){
                string name;
                for (size_t i=1; i < splitted_input.size(); ++i){
                    if (i > 1) {
                        name += " "; // Lisää välilyönti, jos ei ole ensimmäinen sana
                    }
                    name += splitted_input[i];
                }
                rounds(data, name);
                }

        }
        else if (splitted_input[0] == "compare"){
            if (splitted_input.size() > 3 or splitted_input.size() < 3){
                cout << "Error: In command: " << splitted_input[0]<< endl;
            }
            else{
                compare(data, splitted_input[1], splitted_input[2]);
            }
        }
        else{
            cout << "Error: Unknown command: " << input << endl;
        }
    }


    return 0;
}

