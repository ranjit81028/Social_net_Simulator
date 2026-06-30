#include "socialnet.h"
#include <queue>
#include <algorithm>
#include <iostream>

int SocialNet::createUser(const std::string& name) {
    int id = nextUserId++;
    users[id] = User{id, name, {}, {}};
    return id;
}

bool SocialNet::addFriend(int userId, int friendId) {
    if (userId == friendId) return false;
    auto uIt = users.find(userId);
    auto fIt = users.find(friendId);
    if (uIt == users.end() || fIt == users.end()) return false;
    uIt->second.friends.insert(friendId);
    fIt->second.friends.insert(userId);
    return true;
}

bool SocialNet::removeFriend(int userId, int friendId) {
    auto uIt = users.find(userId);
    auto fIt = users.find(friendId);
    if (uIt == users.end() || fIt == users.end()) return false;
    uIt->second.friends.erase(friendId);
    fIt->second.friends.erase(userId);
    return true;
}

int SocialNet::createPost(int userId, const std::string& content) {
    auto uIt = users.find(userId);
    if (uIt == users.end()) return -1;
    int id = nextPostId++;
    posts[id] = Post{id, userId, content};
    uIt->second.posts.push_back(id);
    return id;
}

std::vector<Post> SocialNet::getPosts(int userId) const {
    std::vector<Post> result;
    auto uIt = users.find(userId);
    if (uIt == users.end()) return result;
    for (int postId : uIt->second.posts) {
        auto pIt = posts.find(postId);
        if (pIt != posts.end()) {
            result.push_back(pIt->second);
        }
    }
    return result;
}

std::vector<int> SocialNet::suggestFriends(int userId, int topN) const {
    std::vector<int> suggestions;
    auto uIt = users.find(userId);
    if (uIt == users.end()) return suggestions;

    std::unordered_map<int, int> mutualCount;
    const auto& userFriends = uIt->second.friends;

    for (int friendId : userFriends) {
        auto fIt = users.find(friendId);
        if (fIt == users.end()) continue;
        for (int candidates : fIt->second.friends) {
            if (candidates == userId) continue;
            if (userFriends.find(candidates) != userFriends.end()) continue;
            mutualCount[candidates]++;
        }
    }

    std::vector<std::pair<int, int>> sorted;
    sorted.reserve(mutualCount.size());
    for (const auto& kv : mutualCount) {
        sorted.emplace_back(kv.first, kv.second);
    }

    std::sort(sorted.begin(), sorted.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    for (int i = 0; i < (int)sorted.size() && i < topN; ++i) {
        suggestions.push_back(sorted[i].first);
    }
    return suggestions;
}

bool SocialNet::userExists(int userId) const {
    return users.find(userId) != users.end();
}

void SocialNet::printStats() const {
    std::cout << "Users: " << users.size() << "\n";
    std::cout << "Posts: " << posts.size() << "\n";
}
