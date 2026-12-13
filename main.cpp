#include "tests.hpp"
#include "tree.hpp"
#include <iostream>


//int main() {
//    std::cout<<test_node();
//    std::cout<<test_tree();
//} 

static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

Traversal choose_traversal() {
    int traversal_choice;
    std::cout << "Choose traversal type:\n";
    std::cout << " [1] InOrder (Left - Root - Right)\n";
    std::cout << " [2] PreOrder (Root - Left - Right)\n";
    std::cout << " [3] PostOrder (Left - Right - Root)\n";
    std::cout << " [4] LevelOrder (BFS)\n";
    std::cout << "Your choice: ";
    
    if (!(std::cin >> traversal_choice)) {
        std::cout << "Error: not a number. Defaulting to InOrder.\n";
        clear_input_buffer();
        return Traversal::InOrder;
    }
    
    switch (traversal_choice) {
        case 1: return Traversal::InOrder;
        case 2: return Traversal::PreOrder;
        case 3: return Traversal::PostOrder;
        case 4: return Traversal::LevelOrder;
        default: 
            std::cout << "Wrong number. Defaulting to InOrder.\n";
            return Traversal::InOrder;
    }
}

void use_tree() {
    int choice;
    int buffer;
    
    std::cout << "Enter initial root value: ";
    if (!(std::cin >> buffer)) {
        std::cout << "Error: not a number. Defaulting to 0.\n";
        clear_input_buffer();
        buffer = 0;
    }
    
    Tree<int>* tree = new Tree<int>(buffer);
    
    std::cout << " [1] Insert value\n";
    std::cout << " [2] Delete value\n";
    std::cout << " [3] Search value\n";
    std::cout << " [4] Map (multiply all by 2)\n";
    std::cout << " [5] Where (keep only even numbers)\n";
    std::cout << " [6] Reduce (sum all elements)\n";
    //std::cout << " [7] Print tree (level order)\n";
    std::cout << " [8] Balance tree\n";
    std::cout << " [9] Save to string (by traversal)\n";
    std::cout << " [10] Search subtree\n";
    std::cout << " [0] Exit\n";
    std::cout << "----------------------------\n";
    
    while (true) {
        std::cout << "Choose: ";
        if (!(std::cin >> choice)) {
            std::cout << "Error: not a number.\n";
            clear_input_buffer();
            continue;
        }
        
        switch (choice) {
            case 1:
                std::cout << "Value to insert: ";
                std::cin >> buffer;
                tree->insert(buffer);
                std::cout << "Inserted " << buffer << "\n";
                break;
                
            case 2:
                std::cout << "Value to delete: ";
                std::cin >> buffer;
                tree->del(buffer);
                std::cout << "Attempted to delete " << buffer << "\n";
                break;
                
            case 3:
                std::cout << "Value to search: ";
                std::cin >> buffer;
                try {
                    if (tree->search_if(buffer)) {
                        std::cout << "Found: " << buffer << "\n";
                    } else {
                        std::cout << "Not found: " << buffer << "\n";
                    }
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
                break;
                
            case 4:
                {
                    auto new_tree = tree->map([](int val) { return val * 2; });
                    delete tree;
                    tree = new_tree.release();
                    std::cout << "Mapped sequence (all values * 2)\n";
                }
                break;
                
            case 5:
                {
                    auto new_tree = tree->where([](int val) { return val % 2 == 0; });
                    if (new_tree) {
                        delete tree;
                        tree = new_tree.release();
                        std::cout << "Filtered tree (kept only even numbers)\n";
                    } else {
                        std::cout << "No elements matched the predicate. Tree is now empty.\n";
                    }
                }
                break;
                
            case 6:
                try {
                    int result = tree->reduce([](int acc, int val) { return acc + val; }, 0);
                    std::cout << "Reduced result (sum): " << result << "\n";
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
                break;
                
            //case 7:
            //    {
                    // Используем reduce для простой печати элементов через пробел
            //        std::string printed = tree->reduce([](std::string acc, int val) { 
            //            return acc + std::to_string(val) + " "; 
            //        }, std::string("Tree elements: "));
             //       std::cout << printed << "\n";
            //    }
            //    break;
                
            case 8:
                try {
                    tree->balance();
                    std::cout << "Tree balanced successfully.\n";
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
                break;
                
            case 9:
                try {
                    Traversal trav = choose_traversal();
                    std::string result = tree->to_string(trav);
                    std::cout << "Tree as string: " << result << "\n";
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
                break;
                
            case 10:
                try {
                    int subtree_size;
                    std::cout << "Enter subtree size: ";
                    if (!(std::cin >> subtree_size) || subtree_size <= 0) {
                        std::cout << "Error: invalid size.\n";
                        clear_input_buffer();
                        break;
                    }
                    
                    std::cout << "Enter subtree root value: ";
                    int root_val;
                    if (!(std::cin >> root_val)) {
                        std::cout << "Error: not a number.\n";
                        clear_input_buffer();
                        break;
                    }
                    
                    Tree<int>* sub_tree = new Tree<int>(root_val);
                    
                    for (int i = 1; i < subtree_size; i++) {
                        std::cout << "Enter element " << (i + 1) << ": ";
                        int val;
                        if (!(std::cin >> val)) {
                            std::cout << "Error: not a number.\n";
                            clear_input_buffer();
                            delete sub_tree;
                            break;
                        }
                        sub_tree->insert(val);
                    }
                    
                    if (tree->contains_subtree(*sub_tree)) {
                        std::cout << "Subtree FOUND in main tree.\n";
                    } else {
                        std::cout << "Subtree NOT FOUND in main tree.\n";
                    }
                    
                    delete sub_tree;
                } catch (const std::exception& e) {
                    std::cout << "Error: " << e.what() << "\n";
                }
                break;
            case 0:
                std::cout << "Leaving\n";
                delete tree;
                return;
                
            default:
                std::cout << "Wrong number.\n";
                break;
        }
    }
}

int main() {  
    int choosing;
    std::cout << "Enter a number: 1 - run tests, 2 - use tree, 3 - exit\n";
    
    if (!(std::cin >> choosing)) {
        std::cout << "Incorrect input\n";
        return 1;
    }
    
    if (choosing == 1) {
        std::cout << "Running tests...\n";
        std::cout << "Node tests passed: " << test_node() << "/5\n";
        std::cout << "Tree tests passed: " << test_tree() << "/13\n";
        speed_on_volumes(10000);
        speed_on_volumes(1000000);
    }
    else if (choosing == 2) {
        use_tree();
    }
    else if (choosing == 3) {
        std::cout << "Exiting.\n";
    }
    else {
        std::cout << "Incorrect input\n";
    }
    
    return 0;
}