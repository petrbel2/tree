#include "tests.hpp"
#include "tree.hpp"
#include "dynamic_sequence.hpp"
#include <iostream>
#include <ctime>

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
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(15);
        if (!tree.search_if(5) || !tree.search_if(15) || tree.search_if(20)) { 
            throw std::runtime_error("test_tree: insert or search_if failed!\n"); 
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.del(5);
        if (tree.search_if(5)) { throw std::runtime_error("test_tree: del leaf failed!\n"); }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(3);
        tree.del(5);
        if (tree.search_if(5) || !tree.search_if(3)) { throw std::runtime_error("test_tree: del one child failed!\n"); }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(15);
        int sum = tree.reduce([](int acc, int val) { return acc + val; }, 0);
        if (sum != 30) { throw std::runtime_error("test_tree: reduce failed!\n"); }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(10);
        tree.insert(5);
        auto mapped_tree = tree.map([](int val) { return val * 2; });
        if (!mapped_tree || !mapped_tree->search_if(20) || !mapped_tree->search_if(10)) { 
            throw std::runtime_error("test_tree: map failed!\n"); 
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }
    std::cout<<good_counter<<'\n';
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
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(1);
        tree.insert(2);
        tree.insert(3);
        tree.insert(4);
        tree.insert(5);
        tree.balance();
        
        if (!tree.search_if(1) || !tree.search_if(2) || !tree.search_if(3) || 
            !tree.search_if(4) || !tree.search_if(5)) {
            throw std::runtime_error("test_tree: balance lost elements!\n");
        }
        
        std::string preorder = tree.to_string(Traversal::PreOrder);
        if (preorder.find("3 ") != 0) {
            throw std::runtime_error("test_tree: balance did not create balanced tree!\n");
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(15);
        
        std::string result = tree.to_string(Traversal::PreOrder);
        if (result.find("10 ") != 0 || result.find("5 ") == std::string::npos || 
            result.find("15 ") == std::string::npos) {
            throw std::runtime_error("test_tree: to_string PreOrder incorrect!\n");
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(15);
        
        std::string result = tree.to_string(Traversal::InOrder);
        if (result.find("5 ") == std::string::npos || result.find("10 ") == std::string::npos || 
            result.find("15 ") == std::string::npos) {
            throw std::runtime_error("test_tree: to_string InOrder incorrect!\n");
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(15);
        tree.insert(3);
        tree.insert(7);
        
        Tree<int> sub_tree(5);
        sub_tree.insert(3);
        sub_tree.insert(7);
        
        if (!tree.contains_subtree(sub_tree)) {
            throw std::runtime_error("test_tree: contains_subtree failed to find existing subtree!\n");
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(10);
        tree.insert(5);
        tree.insert(15);
        
        Tree<int> sub_tree(5);
        sub_tree.insert(3);
        sub_tree.insert(99);
        
        if (tree.contains_subtree(sub_tree)) {
            throw std::runtime_error("test_tree: contains_subtree found non-existing subtree!\n");
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }
    std::cout<<good_counter<<'\n';
    try {
        Tree<int> tree(10);
        tree.insert(5);
        
        Tree<int> empty_tree(0);
        empty_tree.del(0);
        
        if (!tree.contains_subtree(empty_tree)) {
            throw std::runtime_error("test_tree: empty subtree should always be contained!\n");
        }
        good_counter++;
    } catch(const std::runtime_error& error) { std::cout << error.what(); }

    return good_counter;
}

void speed_on_volumes(int iter) {
    clock_t before = clock();
    for (int i = 0; i < iter; i++) {
        Tree<int> time_tree(5);
        time_tree.insert(10);
        time_tree.search_if(10);
        time_tree.del(10);
    }
    clock_t duration = clock() - before;
    std::cout<<"Tree: "<<(float)duration / CLOCKS_PER_SEC<<" seconds for "<<iter<<" repeats insert - search - del\n";
}

int test_array() {
    int arr[3] = {1, 2, 3};
    MutDynamicSequence<int> bro(arr, 3);
    int good_counter = 0;
    int result;
    try {
        result = bro.GetLength();
        if (result != 3) {throw std::runtime_error("Incorrect GetLength result in test_array!\n");}
        good_counter++;
    }
    catch(const std::runtime_error& error) {std::cout<<error.what();}
    bro.Prepend(7);
    try {
        result = bro.Get(0);
        if (result != 7) {throw std::runtime_error("Incorrect Prepend result in test_array!\n");}
        good_counter++;
    }
    catch(const std::runtime_error& error) {std::cout<<error.what();}
    bro.Append(8);
    try {
        result = bro.Get(4);
        if (result != 8) {throw std::runtime_error("Incorrect Append result in test_array!\n");}
        good_counter++;
    }
    catch(const std::runtime_error& error) {std::cout<<error.what();}
    bro.InsertAt(9, 3);
    try {
        result = bro.Get(3);
        if (result != 9) {throw std::runtime_error("Incorrect InsertAt result in test_array!\n");}
        good_counter++;
    }
    catch(const std::runtime_error& error) {std::cout<<error.what();}
    MutDynamicSequence<int> subArray = *(static_cast<MutDynamicSequence<int>*>(bro.GetSubList(2, 4)));
    try {
        if (subArray.Get(0) != 2 or subArray.Get(1) != 9) {throw std::runtime_error("Incorrect GetSubList result in test_array!\n");}
        good_counter++;
    }
    catch(const std::runtime_error& error) {std::cout<<error.what();}
    return good_counter;
}

void test_Queue() {
    std::cout<<"Testing Queue\n";
    int arr[3] = {1, 2, 3};
    Queue<int> bro(arr, 3);
    if (bro.GetLength() == 3) {
        std::cout<<"Length returned correctly\n";
    }
    else {
        std::cout<<"Length request failture\n";
    }
    bro.Append(8);
    if (bro.Pop() == 1) {
        std::cout<<"Pop works correctly\n";
    }
    else {
        std::cout<<"Pop failture\n";
    }
    bro.Pop();
    bro.Pop();
    if (bro.Pop() == 8) {
        std::cout<<"Append works correctly\n";
    }
    else {
        std::cout<<"Append failture\n";
    }
}