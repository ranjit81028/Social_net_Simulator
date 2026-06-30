#include "socialnet.h"
#include <iostream>

int main() {
    SocialNet net;
    int alice = net.createUser("Alice");
    int bob = net.createUser("Bob");
    int carol = net.createUser("Carol");
    int dave = net.createUser("Dave");

    net.addFriend(alice, bob);
    net.addFriend(bob, carol);
    net.addFriend(carol, dave);

    net.createPost(alice, "Hello, world!");
    net.createPost(bob, "Today I learned friend suggestion.");
    net.createPost(carol, "Graph algorithms are fun.");

    std::cout << "SocialNet Simulator sample run:\n";
    net.printStats();

    auto alicePosts = net.getPosts(alice);
    std::cout << "Alice posts:\n";
    for (auto& post : alicePosts) {
        std::cout << "  [" << post.id << "] " << post.content << "\n";
    }

    auto suggestions = net.suggestFriends(alice);
    std::cout << "Friend suggestions for Alice:\n";
    for (int id : suggestions) {
        std::cout << "  " << id << "\n";
    }

    return 0;
}
