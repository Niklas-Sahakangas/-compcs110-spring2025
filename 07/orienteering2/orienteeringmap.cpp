/* orienteeringmap.cpp
 *
 * Kuvaus:
 *      Luokka orienteeringmap tarkastelee annetun syötetiedoston perusteella
 * suunnistuskartan hallintaan ja analysointiin. Luokan avulla voidaan tallettaa
 * kartalla olevia pisteitä ja reittejä ja suorittaa reittien pituuksien ja korkeuksien
 * laskentaa.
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
#include "orienteeringmap.hh"
#include <iostream>
#include <string>
#include <memory>
#include <iomanip>

using namespace std;

OrienteeringMap::OrienteeringMap()
{

}

OrienteeringMap::~OrienteeringMap()
{

}


/* Funktiossa asetetaan kartalle leveys ja korkeus.
 * param: int width ja int int height*/
void OrienteeringMap::set_map_size(int width, int height)
{
    width_=width;
    height_=height;
}


/* Funktiossa lisätään piste tietorakenteeseen points_, jos
 * se täyttää ehdot.
 * param: string name int x, int y, int height, char mark
 */
void OrienteeringMap::add_point(std::string name, int x, int y, int height, char marker)
{
    // Tarkastetaan onko piste varattu
    for (const auto &pair : points_) {
        const Point &same_point = *pair.second;
        if (same_point.x == x and same_point.y == y) {
            return;
        }
    }

    // Tarkastetaan onko piste pelialueella
    if (x < 0 or x>width_ or y<0 or y>height_){
        return;
    }
    else{
        points_[name] = make_shared<Point>(x, y, height, marker);
    }
}

/* Funktiossa yhdistetään pisteet reiteiksi annetun syötteen mukaisesti ja tarkastetaan
 * onko samoja reittejä, jolloin lisätään piste vain olemassa olevaan reittiin.
 * param: string from, string to, string route_name
 * return: true (jos voidaan yhdistää), false(jos yhdistäminen epäonnistuu)
 */
bool OrienteeringMap::connect_route(std::string from, std::string to, std::string route_name)
{
    if(points_.find(from)==points_.end() or points_.find(to)==points_.end()){
        return false;
    }
    if (routes_.find(route_name) == routes_.end()) {
            routes_[route_name] = make_shared<Route>(route_name); // Luo uuden reitin
        }

    auto points = routes_[route_name]->get_points();

    // Tarkastetaan duplikaatit
    if (!points.empty() and points.back()->x == points_[from]->x
            and points.back()->y == points_[from]->y) {
        routes_[route_name]->add_points(points_[to]);
        return true;
    }

    // Lisätään rastit reittiin
    routes_[route_name]->add_points(points_[from]); // Lisää lähtörastin
    routes_[route_name]->add_points(points_[to]);   // Lisää kohderastin

    return true;

}


/* Funktiossa tulostetaan kartta tallennetun tiedon width_ ja height_
 * mukaan.
 */
void OrienteeringMap::print_map() const
{
    // Tehdään for-silmukka, joka tulostaa kartan ylärivin
    for (int x = 0; x <= width_ ; ++x) {
        if (x==0){
            cout << "  ";
        }else if (x < 10){
           cout << "  "<< x ;
        }else{
            cout << " " << x;
        }

    }
    cout << endl;

    // Tulostaa tietyn rivin numeron
    for(int vertical = 1;vertical<=height_; ++vertical){
        if (vertical < 10) {
            cout << " " << vertical;
        } else {
            cout << vertical;
        }
        // Tulostaa tietyn rivin sisällön
        for (int horizontal = 1; horizontal <= width_; ++horizontal){
            bool found_same = false;
            for (const auto &examined_point:points_){
                if (examined_point.second->x== horizontal and
                    examined_point.second->y== vertical){
                    cout << "  " <<examined_point.second->marker;
                    found_same = true;
                }
            }
            if (!found_same){
                cout << "  .";
            }
        }
        cout << endl;
    }
}


/* Funktio tulostaa kaikki tietorakenteeseen tallennetut reitit
 * for-silmukalla.
 */
void OrienteeringMap::print_routes() const
{
    if(!routes_.empty()){
        cout << "Routes:" << endl;
        for(const auto &exact_route : routes_){
            cout << "- " <<exact_route.first << endl;
        }
    }
}


/*Funktio tulostaa kaikki tietorakenteeseen tallennetut pisteet
 * for-silmukalla muodossa nimi:tunnus.
 */
void OrienteeringMap::print_points() const
{
    if (points_.size() != 0){
        cout << "Points:" << endl;
        for (const auto &exact_point : points_){
            cout << " - " << exact_point.first << " : " << exact_point.second->marker << endl;
        }
    }
}


/* Funktiossa tulostetaan tietyn etsityn reitin pisteet nuolella
 * eroitettuna.
 * param: string name (etsityn reitin nimi)
*/
void OrienteeringMap::print_route(const std::string &name) const
{
    // Tarkastetetaan syötteen määrä
    if(name.empty()){
        cout <<  "Error: Wrong amount of parameters" << endl;
        return;
    }
    // Tarkistetaan, onko reitti olemassa
    if (routes_.find(name) == routes_.end()) {
        cout << "Error: Route named " << name << " can't be found" << endl;
        return;
    }

    const auto& points = routes_.at(name)->get_points();

    // Tulostetaan pisteet oikeassa järjestyksessä
    for (size_t i = 0; i < points.size(); ++i) {
        string point_name;
        for (const auto& pair : points_) {
            if (pair.second == points[i]) {
                point_name = pair.first;
            }
        }

        // Tulostetaan nuoli ensimmäisen jälkeen
        if (i > 0) {
            cout << " -> ";
        }

        cout << point_name << endl;
    }
}


/* Funktio laskee calculate_length metodin avulla reitin pituuden ja
 * tulostaa sen kahden desimaalin tarkkuudella.
 * param: string name
 */
void OrienteeringMap::route_length(const std::string &name) const
{
    // Tarkastetetaan syötteen määrä
    if(name.empty()){
        cout <<  "Error: Wrong amount of parameters" << endl;
        return;
    }
    if (routes_.find(name)!=routes_.end()){
        cout << setprecision(2)<< "Route " << name << " length was ";
        cout << routes_.at(name)->calculate_length() << endl;
    }else{
        cout << "Error: Route named "<< name <<" can't be found" << endl;
        return;
    }
}


/*Funktio etsii tiedon tietyn pisteen jälkeisestä suurimmasta noususta
 * ja laskee sen suuruuden ja tulostaa tiedon käyttäjälle. Funktio myös
 * tulostaa tiedon, jos nousua ei ole pisteen jälkeen.
 * param: string point_name
 */
void OrienteeringMap::greatest_rise(const std::string &point_name) const
{
    if (points_.find(point_name) == points_.end()) {
        cout << "Error: Point named " << point_name << " can't be found" << endl;
        return;
    }

    int max_rise = 0;
    vector<string> best_routes; // Tallennetaan reitit, joilla on suurin nousu

    const auto start = points_.at(point_name);

    // Käydään läpi kaikki reitit
    for (const auto &route_pair : routes_){

        const auto& route = route_pair.second; // Reitin osoitin
        const auto& points = route->get_points(); // Reitin pisteet

        // Tarkastetaan onko etsitty piste reitillä.
        for(size_t i = 0; i < points.size(); ++i){

            if (points[i]->x == points_.at(point_name)->x and
                points[i]->y == points_.at(point_name)->y and
                i < points.size() - 1){

                int current_rise = 0;
                for (size_t x = i; x < points.size() - 1; ++x) {
                    if (points[x+1]->height > points[x]->height) {
                        current_rise += points[x+1]->height - points[x]->height;
                    }
                    // Lopetetaan, jos reitti alkaa laskea.
                    else {
                        break;
                    }
                }
                // Tallennetaan uudet tiedot, jos suurempi
                if (current_rise > max_rise) {
                    max_rise = current_rise;
                    best_routes.clear();
                    best_routes.push_back(route->get_name());
                 // Lisätään vain reitti, jos sama
                } else if (current_rise == max_rise) {
                    best_routes.push_back(route->get_name());
                }
            }
        }
    }
    if (max_rise > 0){
        cout << "Greatest rise after point "<< point_name << ", ";
        cout << max_rise << " meters, is on route(s):" << endl;
        for (const auto& route : best_routes) {
            cout << "- " << route << endl;
        }
        return;
    }
    else{
        cout << "No route rises after point " << point_name << endl;
        return;
    }
}
