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

    while(samat != string::npos){
        size_t samat = syote1.find(syote2, samat + 1);
    }


    if (samat == 0){
        cout << "Not found" << endl;
    } else {
        cout << "Found at " << samat << endl;
    }




    return 0;
}
