#include "orienteeringmap.hh"
#include <iostream>
#include <string>
#include <route.hh>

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

}

void OrienteeringMap::print_routes() const
{

}

void OrienteeringMap::print_points() const
{

}

void OrienteeringMap::print_route(const std::string &name) const
{

}

void OrienteeringMap::route_length(const std::string &name) const
{

}

void OrienteeringMap::greatest_rise(const std::string &point_name) const
{

}
