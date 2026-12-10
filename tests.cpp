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
        try {
        Node<int> father_node(nullptr, 20);
        Node<int> child_node(&father_node, 30);
        if (child_node.get_father() != &father_node) { throw std::runtime_error("test_node: Incorrect father link!\n"); }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    try {
        Node<int> father_node(nullptr, 20);
        auto child_ptr = std::make_unique<Node<int>>(&father_node, 30);
        father_node.set_son_1(std::move(child_ptr));
        if (!father_node.get_son_1() || father_node.get_son_1()->get_data() != 30) { 
            throw std::runtime_error("test_node: Incorrect son_1 data!\n"); 
        }
        if (father_node.get_son_1()->get_father() != &father_node) {
            throw std::runtime_error("test_node: son_1 father link not updated!\n");
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    try {
        Node<int> father_node(nullptr, 20);
        auto child_ptr = std::make_unique<Node<int>>(&father_node, 40);
        father_node.set_son_2(std::move(child_ptr));
        if (!father_node.get_son_2() || father_node.get_son_2()->get_data() != 40) { 
            throw std::runtime_error("test_node: Incorrect son_2 data!\n"); 
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    return good_counter;
}

int test_tree() {
    int good_counter = 0;

    try {
        Tree<int> tree(10);
        if (!tree.search_if(10)) { throw std::runtime_error("test_tree: search_if failed for root!\n"); }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(15);
        if (!tree.search_if(5) || !tree.search_if(15) || tree.search_if(20)) { 
            throw std::runtime_error("test_tree: insert or search_if failed!\n"); 
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.del(5);
        if (tree.search_if(5)) { throw std::runtime_error("test_tree: del leaf failed!\n"); }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(3);
        tree.del(5);
        if (tree.search_if(5) || !tree.search_if(3)) { throw std::runtime_error("test_tree: del one child failed!\n"); }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(15);
        int sum = tree.reduce([](int acc, int val) { return acc + val; }, 0);
        if (sum != 30) { throw std::runtime_error("test_tree: reduce failed!\n"); }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    try {
        Tree<int> tree(10);
        tree.insert(5);
        auto mapped_tree = tree.map([](int val) { return val * 2; });
        if (!mapped_tree || !mapped_tree->search_if(20) || !mapped_tree->search_if(10)) { 
            throw std::runtime_error("test_tree: map failed!\n"); 
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(15);
        auto filtered_tree = tree.where([](int val) { return val > 8; });
        if (!filtered_tree || filtered_tree->search_if(5) || !filtered_tree->search_if(10) || !filtered_tree->search_if(15)) { 
            throw std::runtime_error("test_tree: where failed!\n"); 
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    return good_counter;
}