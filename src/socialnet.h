#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <unordered_set>

struct Post {
    int id;
    int userId;
    std::string content;
};

struct User {
    int id;
    std::string name;
    std::unordered_set<int> friends;
    std::vector<int> posts;
};

class SocialNet {
public:
    int createUser(const std::string& name);
    bool addFriend(int userId, int friendId);
    bool removeFriend(int userId, int friendId);
    int createPost(int userId, const std::string& content);
    std::vector<Post> getPosts(int userId) const;
    std::vector<int> suggestFriends(int userId, int topN = 10) const;
    bool userExists(int userId) const;
    void printStats() const;

private:
    int nextUserId = 1;
    int nextPostId = 1;
    std::unordered_map<int, User> users;
    std::unordered_map<int, Post> posts;
};
