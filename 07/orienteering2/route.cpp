#include "route.hh"
#include "cmath"

Route::Route(const string name) : name_(name)
{

}

Route::~Route()
{

}

string Route::get_name() const
{
    return name_;
}

void Route::add_points(shared_ptr<Point> point)
{
    points_.push_back(point);
}

vector<shared_ptr<Point> > Route::get_points() const
{
    return points_;
}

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

int Route::calculate_greatest_rise() const
{

}
