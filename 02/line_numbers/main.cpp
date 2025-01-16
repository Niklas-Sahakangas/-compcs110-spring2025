#include <iostream>
#include <fstream>

using namespace std;

int main()
{
    string input_file = "";
    cout << "Input file: ";
    getline(cin, input_file);

    string output_file ="";
    cout << "Output file: ";
    getline(cin, output_file);

    ifstream tiedosto_olio(input_file);

    if (not tiedosto_olio){
        cout << "Error! The file " << input_file << " cannot be opened." << endl;
        return EXIT_FAILURE;

    }

    ofstream tiedosto_olio1(output_file);



    return 0;
}
