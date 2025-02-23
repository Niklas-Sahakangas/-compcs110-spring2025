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


// Funktiossa asetetaan kartalle leveys ja korkeus.
// param: int width ja int int height
void OrienteeringMap::set_map_size(int width, int height)
{
    width_=width;
    height_=height;
}


void OrienteeringMap::add_point(std::string name, int x, int y, int height, char marker)
{
    // Tarkastetaan onko piste varattu
    for (const auto &pair : points_) {
                const Point &same_point = pair.second;
                if (same_point.x == x and same_point.y == y) {
                    return;
                }
            }

    // Tarkastetaan onko piste pelialueella
    if (x < 0 or x>width_ or y<0 or y>height_){
        return;
    }
    else{
        points_[name] = {x, y, height, marker};
    }
}


bool OrienteeringMap::connect_route(std::string from, std::string to, std::string route_name)
{
    if(points_.find(from)==points_.end() or points_.find(to)==points_.end()){
        return false;
    }
    if (routes_.find(route_name) == routes_.end()) {
            routes_[route_name] = new Route(route_name); // Luo uuden reitin
        }

        // Lisätään rastit reittiin
        routes_[route_name]->add_point(points_[from]); // Lisää lähtörastin
        routes_[route_name]->add_point(points_[to]);   // Lisää kohderastin

        return true;

}


void OrienteeringMap::print_map() const
{
    int x = 0;

    // Tehdään while-loop, joka tulostaa kartan ylärivin
    while (x < width_) {
        if ((x=0)){
            cout << " ";
        }else{
           cout << x << " ";
        }
        ++x;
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
                if (examined_point.second.x== horizontal and
                    examined_point.second.y== vertical){
                    cout << examined_point.second.marker;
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
    if(routes_.size() != 0){
        cout << "Routes:" << endl;
        for(auto exact_route : routes_){
            cout << &exact_route;
        }
    }
}


void OrienteeringMap::print_points() const
{
    if (points_.size() != 0){
        cout << "Points:" << endl;
        for (auto exact_point : points_){
            cout << " - " << &exact_point << " : " << exact_point.second.marker << endl;
        }
    }
}


void OrienteeringMap::print_route(const std::string &name) const
{
    if(name.size() != 1){
        cout <<  "Error: Wrong amount of parameters" << endl;
        return;
    }
    if(routes_.find(name)==routes_.end()){
        cout << "Error: Route named " << name <<" can't be found" << endl;
        return;
    }

    cout << "Route " << name << endl;

    while () {

    }
}


void OrienteeringMap::route_length(const std::string &name) const
{

}

void OrienteeringMap::greatest_rise(const std::string &point_name) const
{

}
