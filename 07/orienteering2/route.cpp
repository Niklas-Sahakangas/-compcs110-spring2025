/* route.cpp
 *
 * Kuvaus:
 *      Luokka route tallentaa syötetiedoston reittitietoja map tietorakenteeseen ja
 *  palauttaa tietoja kuten tietyn reitin nimen tai pisteet. Luokka myös laskee reitin
 *  pisteiden välisiä pituuksia ja palauttaa tiedon niistä.
 *
 *      Luokassa käytetään muistinhallintaan shared_ptr osoittimia map tietorakenteen
 *  hyötykuormana.
 *
 *  Ohjelman kirjoittaja:
 *  Nimi: Niklas Sahakangas
 *  Opiskelijanumero: 152132729
 *  Käyttäjätunnus: sknisa
 *  E-Mail: niklas.sahakangas@tuni.fi
 */
#include "route.hh"
#include "cmath"

Route::Route(const string name) : name_(name)
{

}


Route::~Route()
{

}


// Funktio palauttaa reitin nimen
string Route::get_name() const
{
    return name_;
}


// Funktio lisää points_ tietorakenteeseen uuden pisteen
// param: shared_ptr<Point> point
void Route::add_points(shared_ptr<Point> point)
{
    points_.push_back(point);
}


// Funktio palauttaa reitin pisteet vektorina.
// return: vector<shared_ptr<Point>> points:
vector<shared_ptr<Point> > Route::get_points()
{
    return points_;
}


// Funktio laskee ja palauttaa reitin pituuden tiedot.
// return: double length
double Route::calculate_length() const
{
    double length = 0.0;

    for(size_t i =1; i<points_.size(); ++i){
        double dx = points_.at(i)->x-points_.at(i-1)->x;
        double dy = points_.at(i)->y-points_.at(i-1)->y;

        length += sqrt(pow(dx,2)+pow(dy,2));
    }

    return length;
}

