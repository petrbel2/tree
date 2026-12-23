#pragma once
#include <iostream>
#include <memory>
#include <string>
#include <sstream>
#include <optional>
#include <functional>
#include "dynamic_sequence.hpp"
#include "queue.hpp"

enum class Traversal {
    InOrder,  
    PreOrder,  
    PostOrder, 
    LevelOrder 
};

template <typename T>
class Tree {
    //friend class TreeSerializer;
    private:
        template <typename t>
        class Node {
            private:
                T data;
                std::unique_ptr<Node<T>> left_son;
                std::unique_ptr<Node<T>> right_son;
            public:
                Node(Node<T>* father_node, T new_data) 
                : data(new_data), left_son(nullptr), right_son(nullptr) {} 
                T get_data() const { return data; }
                void set_data(T new_data) { data = new_data; }
            
                Node<T>* get_left_son() const { return left_son.get(); }
                Node<T>* get_right_son() const { return right_son.get(); }

                std::unique_ptr<Node<T>>& get_left_son_ptr() { return left_son; }
                std::unique_ptr<Node<T>>& get_right_son_ptr() { return right_son; }
            
                void set_left_son(std::unique_ptr<Node<T>> son) { 
                    left_son = std::move(son); 
                }
                void set_right_son(std::unique_ptr<Node<T>> son) { 
                    right_son = std::move(son); 
                }
        };

        std::unique_ptr<Node<T>> root;

        Node<T>* find_min(Node<T>* current) const {
            while (current && current->get_left_son()) {
                current = current->get_left_son();
            }
            return current;
        }

        void insert_recursive(Node<T>* current, T value) {
            if (value < current->get_data()) {
                if (!current->get_left_son()) {
                    current->set_left_son(std::make_unique<Node<T>>(current, value));
                } else {
                    insert_recursive(current->get_left_son(), value);
                }
            } else if (value > current->get_data()) {
                if (!current->get_right_son()) {
                    current->set_right_son(std::make_unique<Node<T>>(current, value));
                } else {
                    insert_recursive(current->get_right_son(), value);
                }
            }
        }

        void delete_recursive(std::unique_ptr<Node<T>>& current, T value) {
            if (!current) return;
            if (value < current->get_data()) {
                delete_recursive(current->get_left_son_ptr(), value);
            } else if (value > current->get_data()) {
                delete_recursive(current->get_right_son_ptr(), value);
            } else {
                
                if (!current->get_left_son() && !current->get_right_son()) {
                    current.reset();
                } 
                else if (!current->get_left_son()) {
                    current = std::move(current->get_right_son_ptr());
                } 
                else if (!current->get_right_son()) {
                    current = std::move(current->get_left_son_ptr());
                } 
                else {
                    Node<T>* min_right = find_min(current->get_right_son());
                    current->set_data(min_right->get_data());
                    delete_recursive(current->get_right_son_ptr(), min_right->get_data());
                }
            }
        }

        bool search_recursive(Node<T>* current, T value) const {
            if (!current) return false;
            if (current->get_data() == value) return true;
            if (value < current->get_data()) {
                return search_recursive(current->get_left_son(), value);
            } else {
                return search_recursive(current->get_right_son(), value);
            }
        }

        void to_string_recursive(Node<T>* current, Traversal type, std::ostringstream& oss) const {
            if (!current) {
                oss << "# ";
                return;
            }
            if (type == Traversal::PreOrder) oss << current->get_data() << " ";
            to_string_recursive(current->get_left_son(), type, oss);
            if (type == Traversal::InOrder) oss << current->get_data() << " ";
            to_string_recursive(current->get_right_son(), type, oss);
            if (type == Traversal::PostOrder) oss << current->get_data() << " ";
        }

        bool is_identical(Node<T>* n1, Node<T>* n2) const {
            if (!n1 && !n2) return true;
            if (!n1 || !n2) return false;
            return (n1->get_data() == n2->get_data()) &&
                is_identical(n1->get_left_son(), n2->get_left_son()) &&
                is_identical(n1->get_right_son(), n2->get_right_son());
        }

        bool is_subtree(Node<T>* main, Node<T>* sub) const {
            if (!sub) return true;
            if (!main) return false;
            if (is_identical(main, sub)) return true;
            return is_subtree(main->get_left_son(), sub) || is_subtree(main->get_right_son(), sub);
        }

        void traverse_recursive(Node<T>* current, Traversal type, std::function<void(std::optional<T>)>& visitor) const {
            if (!current) {
                std::cout<<" 2 ";
                visitor(std::nullopt);
                return;
            }
            if (type == Traversal::PreOrder) visitor(current->get_data());
            traverse_recursive(current->get_left_son(), type, visitor);
            if (type == Traversal::InOrder) visitor(current->get_data());
            traverse_recursive(current->get_right_son(), type, visitor);
            if (type == Traversal::PostOrder) visitor(current->get_data());
        }
/*
        void traverse_recursive(Node<T>* current, Traversal type, std::function<void(std::optional<T>)>& visitor) const {
            //if (!current) {
              //  std::cout<<" 2 ";
                //visitor(std::nullopt);
                //return;
            //}
            if (type == Traversal::PreOrder) visitor(current->get_data());
            if (current->get_left_son_ptr() == nullptr) {
                visitor(std::nullopt);
            }
            else {
                traverse_recursive(current->get_left_son(), type, visitor);
            }
            if (type == Traversal::InOrder) visitor(current->get_data());
            if (current->get_right_son_ptr() == nullptr) {
                visitor(std::nullopt);
            }
            else {
                traverse_recursive(current->get_right_son(), type, visitor);
            }
            if (type == Traversal::PostOrder) visitor(current->get_data());
        }
        */
    public:
        Tree(T value) {
            root = std::make_unique<Node<T>>(nullptr, value);
        }

        void insert(T value) {
            if (!root) {
                root = std::make_unique<Node<T>>(nullptr, value);
                return;
            }
            insert_recursive(root.get(), value);
        }

        void del(T value) {
            delete_recursive(root, value);
        }

        bool search(T value) const {
            return search_recursive(root.get(), value);
        }

        std::unique_ptr<Tree<T>> map(T (*func)(T)) const {
            if (!root) return nullptr;
            std::unique_ptr<Tree<T>> new_tree = nullptr;
            Queue<Node<T>*> q;
            q.Append(root.get());
            
            while (q.GetLength() != 0) {
                Node<T>* current = q.Pop();
                
                T mapped_value = func(current->get_data());
                if (!new_tree) {
                    new_tree = std::make_unique<Tree<T>>(mapped_value);
                } else {
                    new_tree->insert(mapped_value);
                }
                
                if (current->get_left_son()) q.Append(current->get_left_son());
                if (current->get_right_son()) q.Append(current->get_right_son());
            }
            return new_tree;
        }

        T reduce(T (*func)(T, T), T initial) const {
            T result = initial;
            if (!root) return result;
            Queue<Node<T>*> q;
            q.Append(root.get());
            while (q.GetLength() != 0) {
                Node<T>* current = q.Pop();
                result = func(result, current->get_data());
                if (current->get_left_son()) q.Append(current->get_left_son());
                if (current->get_right_son()) q.Append(current->get_right_son());
            }
            return result;
        }

        std::unique_ptr<Tree<T>> where(bool (*func)(T)) const {
            if (!root) return nullptr;
            std::unique_ptr<Tree<T>> new_tree = nullptr;
            Queue<Node<T>*> q;
            q.Append(root.get());
            
            while (q.GetLength() != 0) {
                Node<T>* current = q.Pop();
                
                if (func(current->get_data())) {
                    if (!new_tree) {
                        new_tree = std::make_unique<Tree<T>>(current->get_data());
                    } else {
                        new_tree->insert(current->get_data());
                    }
                }
                
                if (current->get_left_son()) q.Append(current->get_left_son());
                if (current->get_right_son()) q.Append(current->get_right_son());
            }
            return new_tree;
        }
/*
        std::string to_string(Traversal type) const {
            std::ostringstream oss;
            if (type == Traversal::LevelOrder) {
                if (!root) return "# ";
                Queue<Node<T>*> q;
                q.Append(root.get());
                
                while (q.GetLength() != 0) {
                    Node<T>* current = q.Pop();
                    if (current) {
                        oss << current->get_data() << " ";
                        q.Append(current->get_left_son());
                        q.Append(current->get_right_son());
                    } else {
                        oss << "# ";
                    }
                }
            } else {
                to_string_recursive(root.get(), type, oss);
            }
            return oss.str();
        }*/

        bool contains_subtree(const Tree<T>& sub) const {
            if (!sub.root) return true;
            if (!root) return false;
            return is_subtree(root.get(), sub.root.get());
        }

        void traverse(Traversal type, std::function<void(std::optional<T>)> visitor) const {
            if (type == Traversal::LevelOrder) {
                if (!root) {
                    visitor(std::nullopt);
                    return;
                }
                Queue<Node<T>*> q;
                q.Append(root.get());
                
                while (q.GetLength() != 0) {
                    Node<T>* current = q.Pop();
                    if (current) {
                        visitor(current->get_data());
                        q.Append(current->get_left_son());
                        q.Append(current->get_right_son());
                    } else {
                        visitor(std::nullopt);
                    }
                }
            } else {
                std::cout<<" 1 ";
                traverse_recursive(root.get(), type, visitor);
            }
        }
}; 
/*
template <typename U>
class TreeSerializer {
    private:
        Tree<U>* tree;
    public:
        TreeSerializer(Tree<U>* tree): tree(tree) {}

        std::string to_string(Traversal type) const {
            std::ostringstream oss;
            if (type == Traversal::LevelOrder) {
                if (!root) return "# ";
                Queue<Node<T>*> q;
                q.Append(root.get());
                
                while (q.GetLength() != 0) {
                    Node<T>* current = q.Pop();
                    if (current) {
                        oss << current->get_data() << " ";
                        q.Append(current->get_left_son());
                        q.Append(current->get_right_son());
                    } else {
                        oss << "# ";
                    }
                }
            } else {
                to_string_recursive(root.get(), type, oss);
            }
            return oss.str();
        }
};
*/
template <typename U>
class TreeSerializer {
private:
    const Tree<U>* tree; // const, так как сериализация не должна модифицировать дерево

public:
    explicit TreeSerializer(const Tree<U>* tree) : tree(tree) {}

    std::string to_string(Traversal type) const {
        if (!tree) return "";
        
        std::ostringstream oss;
        tree->traverse(type, [&oss](std::optional<U> value) {
            if (value.has_value()) {
                oss << value.value() << " ";
            } else {
                oss << "# ";
            }
        });
        
        return oss.str();
    }
};