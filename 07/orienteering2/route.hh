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
    Point(int x, int y, int height, char marker)
        : x(x), y(y), height(height), marker(marker) {}
};

class Route {
public:
    Route(const string name);
    ~Route();

    string get_name() const;

    void add_points(shared_ptr<Point> point);

    vector<shared_ptr<Point>>get_points();

    // Laskee reitin pituuden
    double calculate_length() const;

    // Laskee suurimman nousun reitillä
    int calculate_greatest_rise() const;

private:
    string name_; // Reitin nimi
    vector<shared_ptr<Point>> points_;
};
#endif // ROUTE_HH
