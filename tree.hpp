#pragma once
#include "node.hpp"
#include <iostream>
#include <string>
#include <sstream>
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

        void collect_inorder(Node<T>* current, MutDynamicSequence<T>& elements) const {
            if (!current) return;
            collect_inorder(current->get_son_1(), elements);
            elements.Append(current->get_data());
            collect_inorder(current->get_son_2(), elements);
        }

        std::unique_ptr<Node<T>> build_balanced(MutDynamicSequence<T>& elements, int start, int end, Node<T>* father) {
            if (start > end) return nullptr;
            int mid = start + (end - start) / 2;
            auto node = std::make_unique<Node<T>>(father, elements.Get(mid));
            
            node->set_son_1(build_balanced(elements, start, mid - 1, node.get()));
            node->set_son_2(build_balanced(elements, mid + 1, end, node.get()));
            
            return node;
        }

        void to_string_recursive(Node<T>* current, Traversal type, std::ostringstream& oss) const {
            if (!current) {
                oss << "# ";
                return;
            }
            if (type == Traversal::PreOrder) oss << current->get_data() << " ";
            to_string_recursive(current->get_son_1(), type, oss);
            if (type == Traversal::InOrder) oss << current->get_data() << " ";
            to_string_recursive(current->get_son_2(), type, oss);
            if (type == Traversal::PostOrder) oss << current->get_data() << " ";
        }

        bool is_identical(Node<T>* n1, Node<T>* n2) const {
            if (!n1 && !n2) return true;
            if (!n1 || !n2) return false;
            return (n1->get_data() == n2->get_data()) &&
                is_identical(n1->get_son_1(), n2->get_son_1()) &&
                is_identical(n1->get_son_2(), n2->get_son_2());
        }

        bool is_subtree(Node<T>* main, Node<T>* sub) const {
            if (!sub) return true;
            if (!main) return false;
            if (is_identical(main, sub)) return true;
            return is_subtree(main->get_son_1(), sub) || is_subtree(main->get_son_2(), sub);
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
                
                if (current->get_son_1()) q.Append(current->get_son_1());
                if (current->get_son_2()) q.Append(current->get_son_2());
            }
            return new_tree;
        }

        template <typename Func>
        T reduce(Func func, T initial) const {
            T result = initial;
            if (!root) return result;
            Queue<Node<T>*> q;
            std::cout<<"bruh";
            q.Append(root.get());
            std::cout<<"initial success";
            while (q.GetLength() != 0) {
                Node<T>* current = q.Pop();
                std::cout<<"nigga";
                result = func(result, current->get_data());
                if (current->get_son_1()) q.Append(current->get_son_1());
                if (current->get_son_2()) q.Append(current->get_son_2());
            }
            std::cout<<"lol";
            return result;
        }

        template <typename Func>
        std::unique_ptr<Tree<T>> where(Func predicate) const {
            if (!root) return nullptr;
            std::unique_ptr<Tree<T>> new_tree = nullptr;
            Queue<Node<T>*> q;
            q.Append(root.get());
            
            while (q.GetLength() != 0) {
                Node<T>* current = q.Pop();
                
                if (predicate(current->get_data())) {
                    if (!new_tree) {
                        new_tree = std::make_unique<Tree<T>>(current->get_data());
                    } else {
                        new_tree->insert(current->get_data());
                    }
                }
                
                if (current->get_son_1()) q.Append(current->get_son_1());
                if (current->get_son_2()) q.Append(current->get_son_2());
            }
            return new_tree;
        }

        void balance() {
            if (!root) return;
            MutDynamicSequence<T> elements;
            collect_inorder(root.get(), elements);
            root.reset();
            root = build_balanced(elements, 0, elements.GetLength() - 1, nullptr);
        }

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
                        q.Append(current->get_son_1());
                        q.Append(current->get_son_2());
                    } else {
                        oss << "# ";
                    }
                }
            } else {
                to_string_recursive(root.get(), type, oss);
            }
            return oss.str();
        }

        bool contains_subtree(const Tree<T>& sub) const {
            if (!sub.root) return true;
            if (!root) return false;
            return is_subtree(root.get(), sub.root.get());
        }
}; 