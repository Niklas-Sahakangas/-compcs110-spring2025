#include <iostream>


int main()
{
    int number = 0;
    std::cout << "How many numbers would you like to have? ";
    std::cin >> number;

    // Käydään while-silmukalla läpi käyttäjän syötteen mukainen määrä pelikierrosta.

    int vuoro = 1;

    while (vuoro <= number) {
        if (vuoro % 3 == 0){
            std::cout<<"zip" << std::endl;
        }
        else{std::cout << vuoro << std::endl;
        }
        vuoro += 1;
         }





    return 0;
}
