#include <iostream>

using namespace std;

int main()
{


    // Ensimmäinen kysytty merkkijono
    string syote1 = "";
    cout << "Enter a (longer) string: ";
    getline(cin,syote1);


    // Toinen kysytty merkkijono
    string syote2 = "";
    cout << "Enter a (shorter) string to be found: ";
    getline(cin,syote2);

    size_t samat = syote1.find(syote2);


    // Tarkastetaan löytyykö merkkijonosta syote1 ollenkaan etsittyä syote2 merkkijonoa.
    if (samat == string::npos){
        cout << "Not found" << endl;
        return 0;
    } else {

    cout << "Found at " << samat;
    samat = syote1.find(syote2, samat + 1);

    while (samat != string::npos){
        cout << ", " << samat;
        samat = syote1.find(syote2, samat + 1);
        }

    }


    return 0;
}
