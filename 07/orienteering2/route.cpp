#include "route.hh"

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

void Route::add_point(shared_ptr<Point> point)
{
    points_.push_back(point);
}

vector<shared_ptr<Point> > Route::get_points() const
{

}

double Route::calculate_length() const
{

}

int Route::calculate_greatest_rise() const
{

}
