#include <iostream>
#include <unordered_map>
using namespace std;

class Node {
public:
    int key, value;
    Node* prev;
    Node* next;

    Node(int k, int v) {
        key = k;
        value = v;
        prev = NULL;
        next = NULL;
    }
};

class LRUCache {
private:
    int capacity;
    unordered_map<int, Node*> mp;
    Node* head; // Most recently used
    Node* tail; // Least recently used

    void removeNode(Node* node) {
        if (!node) return;

        if (node->prev) node->prev->next = node->next;
        if (node->next) node->next->prev = node->prev;

        if (node == head) head = node->next;
        if (node == tail) tail = node->prev;
    }

    void addToFront(Node* node) {
        node->next = head;
        node->prev = NULL;

        if (head) head->prev = node;
        head = node;

        if (tail == NULL) tail = node;
    }

public:
    LRUCache(int cap) {
        capacity = cap;
        head = NULL;
        tail = NULL;
    }

    int get(int key) {
        if (mp.find(key) == mp.end()) {
            return -1; // Cache miss
        }

        Node* node = mp[key];
        removeNode(node);
        addToFront(node);
        return node->value;
    }

    void put(int key, int value) {
        if (mp.find(key) != mp.end()) {
            Node* node = mp[key];
            node->value = value;
            removeNode(node);
            addToFront(node);
        } else {
            if (mp.size() == capacity) {
                // remove LRU
                mp.erase(tail->key);
                removeNode(tail);
            }

            Node* newNode = new Node(key, value);
            addToFront(newNode);
            mp[key] = newNode;
        }
    }

    void display() {
        Node* temp = head;
        cout << "Cache (MRU -> LRU): ";
        while (temp) {
            cout << "[" << temp->key << ":" << temp->value << "] ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main() {
    LRUCache cache(3);

    cache.put(1, 100);
    cache.put(2, 200);
    cache.put(3, 300);
    cache.display();

    cout << "Get key 2: " << cache.get(2) << endl;
    cache.display();

    cache.put(4, 400); // evicts key 1
    cache.display();

    cout << "Get key 1: " << cache.get(1) << endl;

    return 0;
}
