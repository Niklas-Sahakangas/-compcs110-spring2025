#ifndef PLAYER_HH
#define PLAYER_HH
#include <string>

using namespace std;

class Player
{
public:
    Player(const string& competitior);
    ~Player();

    string get_name();
    int get_points();
    void add_points(const int& points);
    bool has_won();

    
    
private:
    
    string competitior__;
    int points__;

};

#endif // PLAYER_HH
