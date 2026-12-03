/*
 * Feature Classes Implementation
 * Moved from feature_classes.hpp to avoid circular includes and math.h conflicts
 */

#include "feature_classes.hpp"
#include "GLES2_common.h"
#include "log.h"
#include <fstream>
#include <iostream>

bool Favorites::isFavorite(const item_t &game) const {
    // THIS FUNCTION IS NOT USED AFTER LOADING THE INI GAMES LIST
    return favorites_.find(game.info.id) != favorites_.end();
}

void Favorites::addFavorite(const std::string &game) {
    favorites_.insert(game);
}

void Favorites::removeFavorite(const std::string &tid) {
    favorites_.erase(tid);
}

bool Favorites::saveToFile(const std::string &filename) const {
    std::ofstream file(filename);
    if (!file) {
        log_error("Error writing file: %s", filename.c_str());
        return false;
    }
    for (const auto &game_name : favorites_) {
        file << game_name << std::endl;
    }
    return true;
}

bool Favorites::loadFromFile(const std::string &filename) {
    std::ifstream file(filename);
    if (!file) {
        log_error("Error opening file for reading: %s", filename.c_str());
        return false;
    }
    favorites_.clear();
    std::string line;
    while (std::getline(file, line)) {
        favorites_.insert(line);
    }
    return true;
}

void SafeString::set(const std::string &value) {
    std::lock_guard<std::mutex> lock(mutex_);
    value_ = value;
}

std::string SafeString::get() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return value_;
}

void text_gl_extra(vertex_buffer_t *buffer, int num, GLuint texture, int idx,
                   vec4 col, GLuint sh_prog) {
    // Empty implementation - moved from feature_classes.hpp
}

// Custom deleter for VertexBuffer unique_ptr (forward declared in GLES2_common.h)
void vertex_buffer_delete_unique(VertexBuffer* ptr) {
    delete ptr;
}