#include <iostream>
#include <cmath>

using namespace std;

int main()
{

    int kokonaismaara = 0;
    cout << "Enter the total number of lottery balls: ";
    cin >> kokonaismaara;


    int numeroiden_maara = 0;
    cout << "Enter the number of drawn balls: ";
    cin >> numeroiden_maara;

    if (kokonaismaara < 0 or numeroiden_maara < 0){
        cout << "The number of balls must be a positive number." << endl;
        return EXIT_FAILURE;
    }

    if (kokonaismaara < numeroiden_maara){
        cout << "The maximum number of drawn balls is the total amount of balls." << endl;
        return EXIT_FAILURE;
    }

    string::size_type kokonaismaaran_tekijat = 1;
    string::size_type numeroiden_tekijat = 1;
    int erotus = kokonaismaara-numeroiden_maara;
    string::size_type erotuksen_tekijat = 1;

    for (int i=1; i <= kokonaismaara; ++i){
        kokonaismaaran_tekijat *= i;
    }

    for (int i=1; i <= numeroiden_maara; ++i){
        numeroiden_tekijat *= i;
    }
    for (int i=1; i <= erotus; ++i){
        erotuksen_tekijat *= i;
    }



    unsigned long int laskettu_todennakoisyys = kokonaismaaran_tekijat/((erotuksen_tekijat)*numeroiden_tekijat);

    cout << "The probability of guessing all " << numeroiden_maara << " balls correctly is 1/" << laskettu_todennakoisyys << endl;

    return EXIT_SUCCESS;
}
