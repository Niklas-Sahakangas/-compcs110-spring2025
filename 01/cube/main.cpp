#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    int syote = 0;
    cout << "Enter a number: ";
    cin >> syote;

    // Lasketaan käyttäjän syötteen kuutio

    int kuutio = pow(syote,3);

    if (kuutio < 0){
        cout << "Error! The cube of " << syote << " is not " << kuutio << "." << endl;
    } else {
        cout << "The cube of " << syote << " is " << kuutio << "." << endl;
    }
    return 0;
}
