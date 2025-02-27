/* route.hh
 *
 * Kuvaus:
 *      Luokka route tallentaa syötetiedoston reittitietoja map tietorakenteeseen
 *      Tiedostosta löytyvät tiedot tallennetaan map rakenteeseen, jossa hyötykuormana
 *  käytetään shared_ptr operaattoria. Tämän jälkeen käyttäjä voi syötteen mukaan tehdä
 *  routes, route, points, lenght ja rise operaatioita.
 *
 *  Ohjelman kirjoittaja:
 *  Nimi: Niklas Sahakangas
 *  Opiskelijanumero:
 *  Käyttäjätunnus: sknisa
 *  E-Mail: niklas.sahakangas@tuni.fi
 *
 *  Huomioita:
 *  Syöte pitää olla täsmälleen oikein
 */
#ifndef ROUTE_HH
#define ROUTE_HH


#include <vector>
#include <string>
#include <memory>

using namespace std;

struct Point {
    int x, y;
    int height;
    char marker;
    Point(int x, int y, int height, char marker): x(x), y(y), height(height), marker(marker) {}
};

class Route {
public:
    Route(const string name);
    ~Route();

    // Palauttaa reitin nimen
    string get_name() const;

    // Lisää pisteet tietorakenteeseen
    void add_points(shared_ptr<Point> point);

    // Palauttaa pisteet vektorina
    vector<shared_ptr<Point>>get_points();

    // Laskee reitin pituuden
    double calculate_length() const;

private:
    string name_; // Reitin nimi
    vector<shared_ptr<Point>> points_; //Pisteet
};
#endif // ROUTE_HH
