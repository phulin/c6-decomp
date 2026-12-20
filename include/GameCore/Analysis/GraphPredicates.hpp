#pragma once

namespace GameCore::Analysis {

template<class Node>
struct GreaterDistance {
    // Linux XP2 RVA 0x21dfbb0 0x21e5b80
    bool operator()(const Node* lhs, const Node* rhs) const {
        // Both null branches return true. The sorted range only holds live nodes.
        return !lhs || !rhs || lhs->distanceCost > rhs->distanceCost;
    }
};

template<class Node>
struct MatchesNode {
    decltype(Node::nodeID) id;

    // Linux XP2 RVA 0x21dfdd0 0x21e5da0
    bool operator()(const Node& node) const { return node.nodeID == id; }
};

} // namespace GameCore::Analysis
