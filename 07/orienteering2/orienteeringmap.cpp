#include "orienteeringmap.hh"
#include <iostream>
#include <string>
#include <memory>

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


void OrienteeringMap::print_map() const
{
    int x = 1;

    // Tehdään while-loop, joka tulostaa kartan ylärivin
    while (x <= width_) {
        if ((x=0)){
            cout << " ";
            ++x;
        }else{
           cout << x << " ";
           ++x;
        }

    }

    // Tulostaa tietyn rivin numeron
    for(int vertical = 1;vertical<height_; ++vertical){
        if (vertical < 10) {
            cout << vertical << "  ";
        } else {
            cout << vertical << " ";
        }
        // Tulostaa tietyn rivin sisällön
        for (int horizontal = 1; horizontal < width_; ++horizontal){
            for (const auto &examined_point:points_){
                if (examined_point.second->x== horizontal and
                    examined_point.second->y== vertical){
                    cout << examined_point.second->marker;
                }
                else{
                    cout << ". ";
                }
            }
        }
    }
}


void OrienteeringMap::print_routes() const
{
    if(!routes_.empty()){
        cout << "Routes:" << endl;
        for(const auto &exact_route : routes_){
            cout << exact_route.first << endl;
        }
    }
}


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

    cout << "Route " << name << ":" << endl;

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


void OrienteeringMap::route_length(const std::string &name) const
{
    if (routes_.find(name)!=routes_.end()){
        cout << routes_.at(name)->calculate_length() << endl;
    }else{
        return;
    }
}

void OrienteeringMap::greatest_rise(const std::string &point_name) const
{

}
