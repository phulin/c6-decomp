#pragma once

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Queue.hpp"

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

template<class Node, class Id, class Source, class Find>
void FindFullPath(const eastl::vector<Node>& graph, Id target, eastl::vector<Id>& path,
                  const Source& source, Find find) {
    Utilities::Queue<Id, 4> queue;
    if (Context::Globals::GetContext() && Context::Globals::GetDefinitions()) {
        target = Types::GetIndex(target);
    } else if (static_cast<unsigned>(target) >= source.definitions.size()) {
        // In detached games the component owns the definition slots.
        const auto key = static_cast<unsigned>(target);
        const auto* row = Simulation::IsHash(key) ? (source.*find)(key) : nullptr;
        target = row ? static_cast<Id>(row->GetCollectionIndex()) : Id{-1};
    }
    path.clear();
    queue.PushBack(target);
    while (!queue.IsEmpty()) {
        const auto current = *queue.Front();
        const auto index = static_cast<unsigned>(current);
        if (index >= graph.size()) break;
        for (auto required : graph[index].preReqs)
            if (required != Id{-1}) queue.PushBack(required);
        queue.PopFront();
        // A repeated prerequisite is expanded again and moved to its last
        // visit position before XP2 reverses the entire sequence.
        for (unsigned i = 0; i < path.size(); ++i)
            if (path[i] == current) path.erase(path.begin() + i);
        path.push_back(current);
    }
    eastl::reverse(path.begin(), path.end());
}

} // namespace GameCore::Analysis
