#pragma once

#include <string>
#include <unordered_set>
#include <vector>

struct User {
    int id;
    std::string name;
    std::unordered_set<int> friends;
    std::vector<int> posts;
};
