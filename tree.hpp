#pragma once
#include "node.hpp"
#include <queue>
#include <iostream>

template <typename T>
class Tree {
    private:
        std::unique_ptr<Node<T>> root;

        Node<T>* find_min(Node<T>* current) const {
            while (current && current->get_son_1()) {
                current = current->get_son_1();
            }
            return current;
        }

        void insert_recursive(Node<T>* current, T value) {
            if (value < current->get_data()) {
                if (!current->get_son_1()) {
                    current->set_son_1(std::make_unique<Node<T>>(current, value));
                } else {
                    insert_recursive(current->get_son_1(), value);
                }
            } else if (value > current->get_data()) {
                if (!current->get_son_2()) {
                    current->set_son_2(std::make_unique<Node<T>>(current, value));
                } else {
                    insert_recursive(current->get_son_2(), value);
                }
            }
        }

        void delete_recursive(std::unique_ptr<Node<T>>& current, T value) {
            if (!current) return;
            if (value < current->get_data()) {
                delete_recursive(current->get_son_1_ptr(), value);
            } else if (value > current->get_data()) {
                delete_recursive(current->get_son_2_ptr(), value);
            } else {
                Node<T>* original_father = current->get_father();
                
                if (!current->get_son_1() && !current->get_son_2()) {
                    current.reset();
                } else if (!current->get_son_1()) {
                    current = std::move(current->get_son_2_ptr());
                    if (current) current->set_father(original_father);
                } else if (!current->get_son_2()) {
                    current = std::move(current->get_son_1_ptr());
                    if (current) current->set_father(original_father);
                } else {
                    Node<T>* min_right = find_min(current->get_son_2());
                    current->set_data(min_right->get_data());
                    delete_recursive(current->get_son_2_ptr(), min_right->get_data());
                }
            }
        }

        bool search_recursive(Node<T>* current, T value) const {
            if (!current) return false;
            if (current->get_data() == value) return true;
            if (value < current->get_data()) {
                return search_recursive(current->get_son_1(), value);
            } else {
                return search_recursive(current->get_son_2(), value);
            }
        }
        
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

        bool search_if(T value) const {
            return search_recursive(root.get(), value);
        }

        template <typename Func>
        std::unique_ptr<Tree<T>> map(Func func) const {
            if (!root) return nullptr;
            std::unique_ptr<Tree<T>> new_tree = nullptr;
            std::queue<Node<T>*> q;
            q.push(root.get());
            
            while (!q.empty()) {
                Node<T>* current = q.front();
                q.pop();
                
                T mapped_value = func(current->get_data());
                if (!new_tree) {
                    new_tree = std::make_unique<Tree<T>>(mapped_value);
                } else {
                    new_tree->insert(mapped_value);
                }
                
                if (current->get_son_1()) q.push(current->get_son_1());
                if (current->get_son_2()) q.push(current->get_son_2());
            }
            return new_tree;
        }

        template <typename Func>
        T reduce(Func func, T initial) const {
            T result = initial;
            if (!root) return result;
            std::queue<Node<T>*> q;
            q.push(root.get());
            
            while (!q.empty()) {
                Node<T>* current = q.front();
                q.pop();
                result = func(result, current->get_data());
                if (current->get_son_1()) q.push(current->get_son_1());
                if (current->get_son_2()) q.push(current->get_son_2());
            }
            return result;
        }

        template <typename Func>
        std::unique_ptr<Tree<T>> where(Func predicate) const {
            if (!root) return nullptr;
            std::unique_ptr<Tree<T>> new_tree = nullptr;
            std::queue<Node<T>*> q;
            q.push(root.get());
            
            while (!q.empty()) {
                Node<T>* current = q.front();
                q.pop();
                
                if (predicate(current->get_data())) {
                    if (!new_tree) {
                        new_tree = std::make_unique<Tree<T>>(current->get_data());
                    } else {
                        new_tree->insert(current->get_data());
                    }
                }
                
                if (current->get_son_1()) q.push(current->get_son_1());
                if (current->get_son_2()) q.push(current->get_son_2());
            }
            return new_tree;
        }
}; 