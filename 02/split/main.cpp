#include <iostream>
#include <string>
#include <vector>


// TODO: Implement split function here
// Do not change main function

using namespace std;

vector<string> split(const string& input, const char& separator, bool ignore_empty = false){

    vector<string> result;
    string sentence = input;

    while (sentence.find(separator) != string::npos){
        if (ignore_empty == false){
        string word = sentence.substr(0, sentence.find(separator));
        sentence = sentence.substr(sentence.find(separator)+1, sentence.size());

        result.push_back(word);
        } else {
        string word = sentence.substr(0, sentence.find(separator));
        sentence = sentence.substr(sentence.find(separator)+1, sentence.size());
        if (word.length()!=0){
        result.push_back(word);
            } else{
            continue;
        }
        }

    }

    result.push_back(sentence);
    return result;
}


int main()
{
    std::string line = "";
    std::cout << "Enter a string: ";
    getline(std::cin, line);
    std::cout << "Enter the separator character: ";
    char separator = getchar();

    std::vector< std::string > parts  = split(line, separator);
    std::cout << "Splitted string including empty parts: " << std::endl;
    for( auto part : parts ) {
        std::cout << part << std::endl;
    }

    std::vector< std::string > parts_no_empty  = split(line, separator, true);
    std::cout << "Splitted string ignoring empty parts: " << std::endl;
    for( auto part : parts_no_empty ) {
        std::cout << part << std::endl;
    }
}
