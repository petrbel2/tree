#include "tests.hpp"
#include "tree.hpp"
#include <iostream>

int test_node() {
    Node<int> new_node(nullptr, 10);
    Node<int> son_node(nullptr, 3);
    int good_counter = 0;
    int result;
    try {
        result = new_node.get_data();
        if (result != 10) {throw std::runtime_error("Incorrect cache capacity in test_cache!\n");}
        good_counter++;
    }
    catch(const std::runtime_error& error) {std::cout<<error.what();}
    try {
        new_node.set_data(5);
        result = new_node.get_data();
        if (result != 5) {throw std::runtime_error("Incorrect cache capacity in test_cache!\n");}
        good_counter++;
    }
    catch(const std::runtime_error& error) {std::cout<<error.what();}
    return good_counter;
}