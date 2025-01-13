#include <iostream>
#include<string>
#include <cctype>
#include <algorithm>


using namespace std;

int main()
{

    string syote1 = "";
    cout << "Enter the encryption key: ";
    cin >> syote1;

    string oikea = "abcdefghijklmnopqrstuvwxyz";

    // Tarkastetaan, että syöte on vähintään 26 merkkiä pitkä

    if (syote1.length() < 26){
        cout << "Error! The encryption key must contain 26 characters." << endl;
        return EXIT_FAILURE;

    }


    // Tarkastetaan onko merkkijonossa vääriä merkkejä tai onko siinä isoja kirjaimia.


    for (char c : syote1){
        size_t tarkastettu = oikea.find(c);
        size_t tarkastettu1 = count(syote1.begin(), syote1.end(), c);
        if (tarkastettu == string::npos or tarkastettu1 > 1){
            cout << "Error! The encryption key must contain all alphabets a-z." << endl;
            return EXIT_FAILURE;
        }
        if (!islower(c)){
            cout << "Error! The encryption key must contain only lower case characters." << endl;
            return EXIT_FAILURE;
        }
    }

    // Kysytään teksti joka kryptataan.

    string syote2 = "";
    cout << "Enter the text to be encrypted: ";
    cin >> syote2;

    string salattu = ""; //Muuttuja johon tallennetaan salattu teksti.

    // suoritetaan salaus for lauseella, jossa tarkastellaan toista syötettä
    for (char r : syote2){
       size_t indeksi = oikea.find(r);
        if (indeksi != string::npos){
            salattu += syote1[indeksi];
        } else{
            salattu += r;
        }
        }

    cout << "Encrypted text: " << salattu << endl;

    return 0;
}
