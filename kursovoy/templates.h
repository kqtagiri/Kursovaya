#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <vector>
#include <algorithm>
#include <memory>
#include <stdexcept>

namespace BudgetSystem {
    template<typename T>
    class Collection {
    private:
        std::vector<T> items;
        static int totalCollections;
    public:
        Collection() {
            totalCollections++;
        }
        ~Collection() {
            totalCollections--;
        }
        template<typename Predicate>
        std::vector<T> FindAll(Predicate pred) {
            std::vector<T> result;
            std::copy_if(items.begin(), items.end(), back_inserter(result), pred);
            return result;
        }
        void Add(const T& item) {
            items.push_back(item);
        }
        void Remove(const T& item) {
            items.erase(std::remove(items.begin(), items.end(), item), items.end());
        }
        int Size() const {
            return items.size();
        }
        const T& operator[](int index) const {
            if (index >= items.size()) {
                throw std::out_of_range("Index out of range");
            }
            return items[index];
        }
        static int GetTotalCollections() {
            return totalCollections;
        }
    };
    template<typename T>
    int Collection<T>::totalCollections = 0;
}

#endif