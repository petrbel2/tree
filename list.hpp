#pragma once
#include <iostream>
#include <string>

template <typename data_type>
struct ListNode {
    data_type node_data;
    ListNode<data_type>* next;
};

template <typename data_type>
class LinkedList
{
private:
    ListNode<data_type>* data;
    int length;

public:
    LinkedList(data_type* items, int count) {
        ListNode<data_type>* current_next = nullptr;
        for (int i = count - 1; i >= 0; --i) {
            current_next = new ListNode<data_type>{items[i], current_next};
        }
        data = current_next;
        length = count;
    }

    LinkedList () {
        length = 0;
        data = NULL;
    }

    LinkedList(LinkedList<data_type> &linkedList) {
        length = linkedList.GetLength();
        ListNode<data_type>* current_next = nullptr;
        for (int i = length - 1; i >= 0; --i) {
            current_next = new ListNode<data_type>{linkedList.Get(i), current_next};
        }
        data = current_next;
    }

    data_type GetFirst() {
        return data->node_data;
    }

    data_type Get(int index) {
        ListNode<data_type>* current = data;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current->node_data;
    }

    data_type GetLast() {
        ListNode<data_type>* current = data;
        for (int i = 0; i < length - 1; i++) {
            current = current->next;
        }
        return current->node_data;
    }

    int GetLength() {
        return length;
    }

    void Prepend(data_type new_data) {
        if (length == 0) {
            data = new ListNode<data_type>{new_data, nullptr};
            length = 1;
            return;
        }
        ListNode<data_type>* new_head = nullptr;
        new_head = new ListNode<data_type>{new_data, data};
        data = new_head;
        length += 1;
    }

    void Append(data_type new_data) {
        if (length == 0) {
            data = new ListNode<data_type>{new_data, nullptr};
            length = 1;
            return;
        }
        ListNode<data_type>* current = data;
        ListNode<data_type>* new_end = nullptr;
        new_end = new ListNode<data_type>{new_data, NULL};
        for (int i = 0; i < length - 1; i++) {
            current = current->next;
        }
        current->next = new_end;
        length += 1;
    }

    void InsertAt(data_type new_elem, int position) {
        if (length == 0) {
            data = new ListNode<data_type>{new_elem, nullptr};
            length = 1;
            return;
        }
        ListNode<data_type>* current = data;
        ListNode<data_type>* new_node = nullptr;
        for (int i = 0; i < position - 1; i++) {
            current = current->next;
        }
        new_node = new ListNode<data_type>{new_elem, current->next};
        current->next = new_node;
        length += 1;
    }

    void GetSubList(int startIndex, int endIndex) {
        ListNode<data_type>* current = data;
        ListNode<data_type>* previous = data;
        for (int i = 0; i < startIndex; i++) {
            current = current->next;
            delete previous;
            previous = current;
        }
        data = current;
        length = endIndex - startIndex;
        for (int i = startIndex; i < endIndex; i++) {
            current = current->next;
            previous = current;
        }
        for (int i = endIndex; i < length; i++) {
            current = current->next;
            previous = current;
            delete previous;
        }
    }

    void DeleteFirst() {
        ListNode<data_type>* current = data;
        data = current->next;
        delete current;
        length -= 1;
    }

    void DeleteLast() {
        ListNode<data_type>* current = data;
        ListNode<data_type>* precurrent = nullptr;
        for (int i = 0; i < length - 1; i++) {
            precurrent = current;
            current = current->next;
        }
        delete current;
        precurrent->next = nullptr;
        length -= 1;
    }

    ~LinkedList() {
        ListNode<data_type>* current = data;
        while (current != nullptr) {
            ListNode<data_type>* to_delete = current;
            current = current->next;
            delete to_delete;
        }
    }
};

