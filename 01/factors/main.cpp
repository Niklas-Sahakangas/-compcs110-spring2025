#include <iostream>

using namespace std;

int main()
{
    int luku = 0;
    cout << "Enter a positive number: ";
    cin >> luku;

    if (luku < 1){
        cout << "Only positive numbers accepted" << endl;
    }

    int tekija1 = 1;
    int tekija2 = luku;

    // Etsitään kaksi tekijää, jotka tuottavat tulon

    for (int i = 1; i<=luku; ++i){
        if (luku % i == 0) {
            tekija1 = i;
            int tekija2 = (luku/i);
            break;
        }
    }

    if (tekija1 < tekija2 ){
        cout << luku << " = " << tekija1 << " * " << tekija2 << endl;
    } else {cout << luku << " = " << tekija2 << " * " << tekija1 << endl;
    }

    return 0;
}
