#ifndef ENDSEM_TRAFFIC_QUEUE_H
#define ENDSEM_TRAFFIC_QUEUE_H

#include <cstddef>
#include <deque>
#include <vector>
#include "SimulationException.h"

namespace endsem {

// Class template: Generic traffic queue backed by STL deque for FIFO + priority handling.
template <typename T>
class TrafficQueue {
private:
    std::deque<T> items;
    std::size_t maxObservedSize;

public:
    TrafficQueue() : maxObservedSize(0) {}

    void enqueue(const T& item) {
        items.push_back(item);
        if (items.size() > maxObservedSize) {
            maxObservedSize = items.size();
        }
    }

    // Priority insertion (e.g., emergency vehicle advancing ahead of standard queue).
    void enqueueFront(const T& item) {
        items.push_front(item);
        if (items.size() > maxObservedSize) {
            maxObservedSize = items.size();
        }
    }

    // Inserts after existing priority items at index, or promotes matching item.
    template <typename Predicate>
    bool promoteFirstMatching(Predicate pred) {
        for (std::size_t i = 0; i < items.size(); ++i) {
            if (pred(items[i])) {
                if (i == 0) {
                    return true;
                }
                T chosen = items[i];
                items.erase(items.begin() + static_cast<std::ptrdiff_t>(i));
                items.push_front(chosen);
                return true;
            }
        }
        return false;
    }

    T dequeue() {
        if (items.empty()) {
            throw EmptyQueueException("Cannot dequeue from an empty TrafficQueue.");
        }
        T frontItem = items.front();
        items.pop_front();
        return frontItem;
    }

    const T& front() const {
        if (items.empty()) {
            throw EmptyQueueException("Cannot inspect front of an empty TrafficQueue.");
        }
        return items.front();
    }

    T& front() {
        if (items.empty()) {
            throw EmptyQueueException("Cannot access front of an empty TrafficQueue.");
        }
        return items.front();
    }

    bool isEmpty() const noexcept {
        return items.empty();
    }

    std::size_t size() const noexcept {
        return items.size();
    }

    std::size_t getMaxObservedSize() const noexcept {
        return maxObservedSize;
    }

    void clear() noexcept {
        items.clear();
    }

    std::vector<T> toVector() const {
        return std::vector<T>(items.begin(), items.end());
    }
};

} // namespace endsem

#endif
