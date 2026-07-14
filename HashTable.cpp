using namespace std;

#include <iostream>
#include <list>
#include <vector>
#include <string>
#include <optional>
#include <functional>

// Template class for a Hash Map using Separate Chaining
template <typename K, typename V>
class HashTable {
private:
    // Represents a key-value pair node
    struct Node {
        K key;
        V value;
        Node(K k, V v) : key(k), value(v) {}
    };

    std::vector<std::list<Node>> table; // Array of buckets (linked lists)
    size_t capacity;                    // Total capacity of the table
    size_t num_elements;                // Track total stored items

    // Internal hash function mapping key to bucket index
    size_t getHash(const K& key) const {
        return std::hash<K>{}(key) % capacity;
    }

public:
    // Initialize hash table with a default bucket size
    explicit HashTable(size_t size = 10) : capacity(size), num_elements(0) {
        table.resize(capacity);
    }

    // Insert or update a key-value pair
    void insert(const K& key, const V& value) {
        size_t index = getHash(key);

        // Check if key already exists to update it
        for (auto& node : table[index]) {
            if (node.key == key) {
                node.value = value;
                return;
            }
        }

        // Key doesn't exist, append new entry
        table[index].emplace_back(key, value);
        num_elements++;
    }

    // Search for a key and retrieve its value via pointer
    V* search(const K& key) {
        size_t index = getHash(key);
        for (auto& node : table[index]) {
            if (node.key == key) {
                return &(node.value);
            }
        }
        return nullptr; // Key not found
    }

    // Remove a key-value pair from the table
    bool remove(const K& key) {
        size_t index = getHash(key);
        auto& bucket = table[index];

        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->key == key) {
                bucket.erase(it);
                num_elements--;
                return true;
            }
        }
        return false; // Key didn't exist
    }

    // Get current number of unique items
    size_t size() const {
        return num_elements;
    }

    // Print internal layout for debugging purposes
    void display() const {
        for (size_t i = 0; i < capacity; ++i) {
            std::cout << "Bucket [" << i << "]: ";
            for (const auto& node : table[i]) {
                std::cout << "{" << node.key << ": " << node.value << "} -> ";
            }
            std::cout << "nullptr\n";
        }
    }

    // Retrieve a value by its key. Returns std::nullopt if not found.
    optional<std::string> get(const std::string& key) const {
            int bucketIndex =  getHash(key);
            const auto& bucket = table[bucketIndex];

            // Search the linked list at the calculated bucket index
            for (const auto& entry : bucket) {
                if (entry.key == key) {
                    return entry.value; // Key found
                }
            }

            return nullopt; // Key not found
        }
};
