#pragma once

/*
 * ThreadSafeVector - thread-safe wrapper around std::vector
 * Moved to separate header to avoid circular dependency between
 * GLES2_common.h and feature_classes.hpp
 */

#include <vector>
#include <mutex>
#include <utility>
#include <stddef.h>
#include "log.h"

template <typename T>
class ThreadSafeVector {
private:
    std::vector<T> data;
    mutable std::mutex mtx;

public:
    ThreadSafeVector() = default;
    ThreadSafeVector(size_t n) {
        std::lock_guard<std::mutex> lock(mtx);
        data.resize(n);
    }

    T& operator[](size_t i) {
        std::lock_guard<std::mutex> lock(mtx);
        if (i >= data.size()) {
            log_error("ThreadSafeVector: Out of bounds");
        }
        return data[i];
    }

    const T& operator[](size_t i) const {
        std::lock_guard<std::mutex> lock(mtx);
        if (i >= data.size()) {
            log_error("ThreadSafeVector: Out of bounds");
        }
        return data[i];
    }

    T& at(size_t i) {
        std::lock_guard<std::mutex> lock(mtx);
        return data.at(i);
    }

    const T& at(size_t i) const {
        std::lock_guard<std::mutex> lock(mtx);
        return data.at(i);
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mtx);
        return data.size();
    }

    void push_back(const T& value) {
        std::lock_guard<std::mutex> lock(mtx);
        data.push_back(value);
    }

    void push_back(T&& value) {
        std::lock_guard<std::mutex> lock(mtx);
        data.push_back(std::move(value));
    }

    void clear() {
        std::lock_guard<std::mutex> lock(mtx);
        data.clear();
    }

    void resize(size_t n) {
        std::lock_guard<std::mutex> lock(mtx);
        data.resize(n);
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mtx);
        return data.empty();
    }

    // Copy constructor
    ThreadSafeVector(const ThreadSafeVector& other) {
        std::lock_guard<std::mutex> lock(other.mtx);
        data = other.data;
    }

    // Copy assignment
    ThreadSafeVector& operator=(const ThreadSafeVector& other) {
        if (this != &other) {
            std::lock_guard<std::mutex> lock_this(mtx);
            std::lock_guard<std::mutex> lock_other(other.mtx);
            data = other.data;
        }
        return *this;
    }

    // Assignment from std::vector
    ThreadSafeVector& operator=(const std::vector<T>& other) {
        std::lock_guard<std::mutex> lock(mtx);
        data = other;
        return *this;
    }

    // Iterator support (non-thread-safe, use with caution)
    typename std::vector<T>::iterator begin() {
        return data.begin();
    }
    typename std::vector<T>::iterator end() {
        return data.end();
    }
    typename std::vector<T>::const_iterator begin() const {
        return data.begin();
    }
    typename std::vector<T>::const_iterator end() const {
        return data.end();
    }

    // Access underlying vector (non-thread-safe, use with caution)
    std::vector<T>& get_unsafe() {
        return data;
    }
    const std::vector<T>& get_unsafe() const {
        return data;
    }
};