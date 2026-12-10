#pragma once
#include <memory>

template <typename T>
class Node {
    private:
        T data;
        Node<T>* father;
        std::unique_ptr<Node<T>> son_1;
        std::unique_ptr<Node<T>> son_2;
    public:
        Node(Node<T>* father_node, T new_data) 
        : father(father_node), data(new_data), son_1(nullptr), son_2(nullptr) {} 
        
        T get_data() const { return data; }
        void set_data(T new_data) { data = new_data; }
    
        Node<T>* get_father() const { return father; }
        void set_father(Node<T>* new_father) { father = new_father; }

        Node<T>* get_son_1() const { return son_1.get(); }
        Node<T>* get_son_2() const { return son_2.get(); }

        std::unique_ptr<Node<T>>& get_son_1_ptr() { return son_1; }
        std::unique_ptr<Node<T>>& get_son_2_ptr() { return son_2; }
    
        void set_son_1(std::unique_ptr<Node<T>> son) { 
            son_1 = std::move(son); 
            if (son_1) son_1->set_father(this); 
        }
        void set_son_2(std::unique_ptr<Node<T>> son) { 
            son_2 = std::move(son); 
            if (son_2) son_2->set_father(this); 
        }
};
