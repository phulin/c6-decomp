#include "GameCore/Analysis/Technology.hpp"

#include "GameCore/Game/Techs.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Utilities/Queue.inl"
#include "au/GameCore/Analysis/Technology.cpp.h"

#include <EASTL/algorithm.h>
#include <EASTL/sort.h>

#include <climits>

namespace GameCore::Analysis {


// Linux XP2 RVA 0x21e5250
void Technology::Initialize() { BuildTechGraph(); }

// Linux XP2 RVA 0x21e5520
void Technology::FindFullResearchPath(GameCore::TechTypes target, TechPath& techPath) const {
    GameCore::Utilities::Queue<GameCore::TechTypes, 4> queue;
    target = GameCore::Types::GetIndex(target);
    techPath.clear();
    queue.PushBack(target);
    while (!queue.IsEmpty()) {
        const auto current = *queue.Front();
        if (static_cast<unsigned>(current) >= m_vTechGraph.size()) break;
        const auto& prerequisites = m_vTechGraph[static_cast<unsigned>(current)].preReqs;
        for (unsigned i = 0; i < prerequisites.size(); ++i) {
            const auto required = prerequisites[i];
            if (required != static_cast<GameCore::TechTypes>(-1)) queue.PushBack(required);
        }
        queue.PopFront();
        for (unsigned i = 0; i < techPath.size(); ++i) {
            if (techPath[i] == current) techPath.erase(&techPath[i]);
        }
        techPath.push_back(current);
    }
    eastl::reverse(techPath.begin(), techPath.end());
}

// Linux XP2 RVA 0x21e56b0
int Technology::ComputeScienceCost(const TechPath& techPath) const {
    const auto& techs = GameCore::Game::Techs::Get();
    int total = 0;
    for (auto id : techPath) total += techs.GetTechCost(id, true);
    return total;
}

// Linux XP2 RVA 0x21e5710
Technology::GraphSearchNode::GraphSearchNode()
    : nodeID(static_cast<decltype(nodeID)>(-1)), previousNodeID(static_cast<decltype(previousNodeID)>(-1)), distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21e5730
Technology::GraphSearchNode::GraphSearchNode(GameCore::TechTypes id)
    : nodeID(static_cast<decltype(nodeID)>(id)), previousNodeID(static_cast<decltype(previousNodeID)>(-1)), distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21e5260
void Technology::BuildTechGraph() {
    const auto& techs = GameCore::Game::Techs::Get();
    m_vTechGraph.clear();
    for (auto id : techs) {
        GraphSearchNode node{id};
        if (techs.GetTechPrerequisites(id).empty())
            node.distanceCost = techs.GetTechCost(id, true);
        m_vTechGraph.push_back(node);
    }

    eastl::vector<const GraphSearchNode*, eastl::allocator> remaining;
    for (const auto& node : m_vTechGraph) remaining.push_back(&node);
    while (!remaining.empty()) {
        eastl::sort(remaining.begin(), remaining.end(),
                    // Linux XP2 RVA 0x21e5b80
                    [](const GraphSearchNode* left, const GraphSearchNode* right) {
            if (!left || !right) return true;
            return left->distanceCost > right->distanceCost;
        });
        const GraphSearchNode* current = remaining.back();
        remaining.pop_back();
        if (!current) continue;
        const auto currentID = current->nodeID;
        for (auto id : techs) {
            for (const auto& required : techs.GetTechPrerequisites(id)) {
                if (currentID != required) continue;
                auto node = eastl::find_if(m_vTechGraph.begin(), m_vTechGraph.end(),
                                           // Linux XP2 RVA 0x21e5da0
                                           [id](const GraphSearchNode& candidate) {
                    return candidate.nodeID == id;
                });
                if (!node || node == m_vTechGraph.end()) continue;
                const auto distance = static_cast<int>(static_cast<unsigned>(current->distanceCost) +
                                                       static_cast<unsigned>(techs.GetTechCost(id, true)));
                if (distance <= node->distanceCost) {
                    node->distanceCost = distance;
                    node->previousNodeID = currentID;
                }
                node->preReqs.push_back(currentID);
            }
        }
    }
}

} // namespace GameCore::Analysis

namespace GameCore::Analysis {
Technology::Technology() = default;
}
