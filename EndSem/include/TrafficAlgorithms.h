#ifndef ENDSEM_TRAFFIC_ALGORITHMS_H
#define ENDSEM_TRAFFIC_ALGORITHMS_H

#include <iostream>
#include <string>
#include <vector>
#include "SimulationException.h"

namespace endsem {

// Function template 1: find maximum value in a non-empty collection.
template <typename T>
T findMaxValue(const std::vector<T>& items) {
    if (items.empty()) {
        throw SimulationException("Cannot find maximum value of an empty collection.", "EMPTY_COLLECTION");
    }
    T currentMax = items[0];
    for (std::size_t i = 1; i < items.size(); ++i) {
        if (currentMax < items[i]) {
            currentMax = items[i];
        }
    }
    return currentMax;
}

// Function template 2: count items matching a predicate.
template <typename T, typename Predicate>
int countMatching(const std::vector<T>& items, Predicate pred) {
    int matches = 0;
    for (typename std::vector<T>::const_iterator it = items.begin(); it != items.end(); ++it) {
        if (pred(*it)) {
            ++matches;
        }
    }
    return matches;
}

// Function template 3: compute arithmetic mean for numeric collections.
template <typename T>
double calculateAverage(const std::vector<T>& items) {
    if (items.empty()) {
        return 0.0;
    }
    double sum = 0.0;
    for (std::size_t i = 0; i < items.size(); ++i) {
        sum += static_cast<double>(items[i]);
    }
    return sum / static_cast<double>(items.size());
}

// Function template 4: display a collection to any std::ostream.
template <typename T>
void displayCollection(std::ostream& output, const std::vector<T>& items, const std::string& title) {
    output << title << " (" << items.size() << "):\n";
    if (items.empty()) {
        output << "  [none]\n";
        return;
    }
    for (std::size_t i = 0; i < items.size(); ++i) {
        output << "  " << (i + 1) << ". " << items[i] << "\n";
    }
}

// Function template 5: generic equality comparison using operator==.
template <typename T>
bool areEqual(const T& first, const T& second) {
    return first == second;
}

} // namespace endsem

#endif
