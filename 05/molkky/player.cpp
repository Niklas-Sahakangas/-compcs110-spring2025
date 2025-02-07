#include "player.hh"
#include "iostream"

Player::Player(const string& competitior):
    competitior__(competitior)
{

}

Player::~Player()
{

}

string Player::get_name()
{
    return competitior__;
}

int Player::get_points()
{

    return points__;
}

void Player::add_points(const int &points)
{
    points__ += points;
    if (points__ > 50){
        cout << competitior__ <<" gets penalty points!" << endl;
        points__ = 25;
        return;
    }
    else{
        return;
    }
}

bool Player::has_won()
{
    if (points__ == 50){
        return true;
    } else{
        return false;
    }
}
