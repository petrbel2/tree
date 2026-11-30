#include <memory>

template <typename T>
class Node {
    private:
        T data;
        Node<T>* father;
        std::unique_ptr<T> son_1;
        std::unique_ptr<T> son_2;
    public:
        Node(Node<T>* father_node, T new_data) {
            father = father_node;
            data = new_data;
        }        
};