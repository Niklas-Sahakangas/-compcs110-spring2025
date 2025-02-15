#include "queue.hh"
#include <iostream>

// Implement the member functions of Queue here

Queue::Queue(unsigned int cycle) : first_(nullptr),
    last_(nullptr), is_green_(false),cycle_(cycle)
{

}

void Queue::enqueue(const std::string &reg)
{
    std::shared_ptr<Vehicle> new_vehicle = std::make_shared<Vehicle>(Vehicle{reg, nullptr});

    if (is_green_) {
        cout << "GREEN: The vehicle " << reg << " need not stop to wait" << std::endl;
        return;
    }

    if (last_ != nullptr) {
        last_->next = new_vehicle;
        last_ = new_vehicle;
    } else {
        first_ = new_vehicle;
        last_ = new_vehicle;
    }
}



void Queue::switch_light()
{
    if (is_green_){
        is_green_ = false;
        print();
    } else{
        is_green_ = true;
        print();
        dequeue();
    }
}

void Queue::reset_cycle(unsigned int cycle)
{
    cycle_=cycle;
}

void Queue::print() const
{
    if (is_green_){
        cout << "GREEN: ";
        if (first_ == nullptr){
            cout << "No vehicles waiting in traffic lights" << endl;
        }else{
        cout << " Vehicle(s) ";
        shared_ptr<const Vehicle> ptr = first_;
        for (unsigned int i = 0;i < cycle_ and ptr != nullptr; ++i) {
            std::cout << " " << ptr->reg_num;
            ptr = ptr->next;
        }
        cout << " can go on" << endl;
        }

    }else{
        cout << "RED: ";
        if (first_ == nullptr){
            cout << "No vehicles waiting in traffic lights"<< endl;
        } else{
            cout << " Vehicle(s) ";
            shared_ptr<const Vehicle> ptr = first_;
            while (ptr != nullptr) {
                cout << " " << ptr->reg_num;
                ptr = ptr->next;
            }
            cout << " waiting in traffic lights" << endl;
            }
        }
}

void Queue::dequeue()
{
    if (is_green_ && first_ != nullptr) {
        for (unsigned int i = 0; i < cycle_ && first_ != nullptr; ++i) {
            std::shared_ptr<Vehicle> temp = first_;
            first_ = first_->next;
            if (first_ == nullptr) {
                last_ = nullptr;
            }
        }
        is_green_ = false;
    }
}
