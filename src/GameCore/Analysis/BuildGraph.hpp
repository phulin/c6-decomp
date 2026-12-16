#pragma once

#include <EASTL/sort.h>
#include <EASTL/vector.h>

namespace GameCore::Analysis {

template<class Node, class Source, class Prerequisites, class Cost>
void BuildGraph(eastl::vector<Node>& graph, const Source& source, Prerequisites prerequisites, Cost cost) {
    graph.clear();
    for (auto id : source) {
        Node node{id};
        if ((source.*prerequisites)(id).empty())
            node.distanceCost = (source.*cost)(static_cast<int>(id), true);
        graph.push_back(node);
    }

    eastl::vector<const Node*> remaining;
    for (const auto& node : graph) remaining.push_back(&node);
    while (!remaining.empty()) {
        // Equal distances retain the order produced by each successive EASTL sort.
        eastl::sort(remaining.begin(), remaining.end(), [](const Node* a, const Node* b) {
            return a && b && a->distanceCost > b->distanceCost;
        });
        const Node* current = remaining.back();
        remaining.pop_back();
        for (auto id : source) {
            for (auto required : (source.*prerequisites)(id)) {
                if (required != current->nodeID) continue;
                auto node = eastl::find_if(graph.begin(), graph.end(),
                                           [id](const Node& candidate) { return candidate.nodeID == id; });
                if (node == graph.end()) continue;
                // XP2 adds even for unreachable nodes (INT_MAX), then compares signed.
                const auto distance = static_cast<int>(static_cast<unsigned>(current->distanceCost) +
                                                       (source.*cost)(static_cast<int>(id), true));
                if (distance <= node->distanceCost) {
                    node->distanceCost = distance;
                    node->previousNodeID = current->nodeID;
                }
                node->preReqs.push_back(current->nodeID);
            }
        }
    }
}

} // namespace GameCore::Analysis
