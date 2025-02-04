#ifndef BOOK_H
#define BOOK_H

#include <date.hh>
#include <iostream>

using namespace std;
class Book
{
public:
    Book(const string& Author, const string& title);

    ~Book();

    // Uusii kirjan lainauksen, jos mahdollista
    void renew();

    // Lainaa kirjan, jos mahdollista
    void loan(const Date& loan_date);

    // Palauttaa kirjan
    void give_back();

    void print() const;

private:
    string author_;
    string title_;
    Date loan_date_;
    Date due_date_;
    bool is_loaned_;
};

#endif // BOOK_H
