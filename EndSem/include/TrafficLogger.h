#ifndef ENDSEM_TRAFFIC_LOGGER_H
#define ENDSEM_TRAFFIC_LOGGER_H

#include <cstddef>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

namespace endsem {

// Structured entry types to demonstrate TrafficLogger<T> with diverse types.
struct SimulationEvent {
    int step;
    std::string category;
    std::string message;

    SimulationEvent(int stepNum = 0,
                    const std::string& cat = "INFO",
                    const std::string& msg = "")
        : step(stepNum), category(cat), message(msg) {}
};

struct SignalLogEntry {
    int step;
    std::string direction;
    std::string previousState;
    std::string newState;

    SignalLogEntry(int stepNum = 0,
                   const std::string& dir = "",
                   const std::string& prev = "",
                   const std::string& next = "")
        : step(stepNum), direction(dir), previousState(prev), newState(next) {}
};

// Class template: Bounded in-memory logger (strictly no file I/O).
template <typename T>
class TrafficLogger {
private:
    std::deque<T> entries;
    std::size_t capacity;

protected:
    // Protected helper available to derived classes (used in InheritanceDemos).
    void setCapacity(std::size_t newCapacity) {
        capacity = (newCapacity == 0) ? 1 : newCapacity;
        while (entries.size() > capacity) {
            entries.pop_front();
        }
    }

public:
    explicit TrafficLogger(std::size_t maxEntries = 100)
        : capacity(maxEntries == 0 ? 1 : maxEntries) {}

    virtual ~TrafficLogger() {}

    void log(const T& entry) {
        if (entries.size() >= capacity) {
            entries.pop_front();
        }
        entries.push_back(entry);
    }

    std::size_t size() const noexcept {
        return entries.size();
    }

    bool isEmpty() const noexcept {
        return entries.empty();
    }

    std::size_t getCapacity() const noexcept {
        return capacity;
    }

    void clear() noexcept {
        entries.clear();
    }

    std::vector<T> getAll() const {
        return std::vector<T>(entries.begin(), entries.end());
    }

    std::vector<T> getRecent(std::size_t count) const {
        if (count >= entries.size()) {
            return getAll();
        }
        std::size_t offset = entries.size() - count;
        return std::vector<T>(entries.begin() + static_cast<std::ptrdiff_t>(offset),
                              entries.end());
    }
};

inline std::ostream& operator<<(std::ostream& out, const SimulationEvent& ev) {
    out << "[Step " << ev.step << "][" << ev.category << "] " << ev.message;
    return out;
}

inline std::ostream& operator<<(std::ostream& out, const SignalLogEntry& entry) {
    out << "[Step " << entry.step << "] " << entry.direction
        << ": " << entry.previousState << " -> " << entry.newState;
    return out;
}

} // namespace endsem

#endif
