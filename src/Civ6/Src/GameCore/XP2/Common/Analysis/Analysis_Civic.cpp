#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include <EASTL/algorithm.h>
#include <EASTL/sort.h>

#include <climits>

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21df280
void Civic::Initialize() { BuildCivicGraph(); }

// Linux XP2 RVA 0x21df550
void Civic::FindFullCulturePath(GameCore::CivicTypes target, CivicPath& civicPath) const {
    GameCore::Utilities::Queue<GameCore::CivicTypes, 4> queue;
    target = GameCore::Types::GetIndex(target);
    civicPath.clear();
    queue.PushBack(target);
    while (!queue.IsEmpty()) {
        const auto current = *queue.Front();
        if (static_cast<unsigned>(current) >= m_vCivicGraph.size()) break;
        const auto& prerequisites = m_vCivicGraph[static_cast<unsigned>(current)].preReqs;
        for (unsigned i = 0; i < prerequisites.size(); ++i) {
            const auto required = prerequisites[i];
            if (required != static_cast<GameCore::CivicTypes>(-1)) queue.PushBack(required);
        }
        queue.PopFront();
        for (unsigned i = 0; i < civicPath.size(); ++i) {
            if (civicPath[i] == current) civicPath.erase(&civicPath[i]);
        }
        civicPath.push_back(current);
    }
    eastl::reverse(civicPath.begin(), civicPath.end());
}

// Linux XP2 RVA 0x21df740
Civic::GraphSearchNode::GraphSearchNode()
    : nodeID(static_cast<decltype(nodeID)>(-1)), previousNodeID(static_cast<decltype(previousNodeID)>(-1)), distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21df760
Civic::GraphSearchNode::GraphSearchNode(GameCore::CivicTypes id)
    : nodeID(static_cast<decltype(nodeID)>(id)), previousNodeID(static_cast<decltype(previousNodeID)>(-1)), distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21df290
void Civic::BuildCivicGraph() {
    const auto& culture = GameCore::Game::Culture::Get();
    m_vCivicGraph.clear();
    for (auto id : culture) {
        GraphSearchNode node{id};
        if (culture.GetCivicPrerequisites(id).empty())
            node.distanceCost = culture.GetCivicCost(id, true);
        m_vCivicGraph.push_back(node);
    }

    eastl::vector<const GraphSearchNode*, eastl::allocator> remaining;
    for (const auto& node : m_vCivicGraph) remaining.push_back(&node);
    while (!remaining.empty()) {
        eastl::sort(remaining.begin(), remaining.end(),
                    // Linux XP2 RVA 0x21dfbb0
                    [](const GraphSearchNode* left, const GraphSearchNode* right) {
            if (!left || !right) return true;
            return left->distanceCost > right->distanceCost;
        });
        const GraphSearchNode* current = remaining.back();
        remaining.pop_back();
        if (!current) continue;
        const auto currentID = current->nodeID;
        for (auto id : culture) {
            for (const auto& required : culture.GetCivicPrerequisites(id)) {
                if (currentID != required) continue;
                auto node = eastl::find_if(m_vCivicGraph.begin(), m_vCivicGraph.end(),
                                           // Linux XP2 RVA 0x21dfdd0
                                           [id](const GraphSearchNode& candidate) {
                    return candidate.nodeID == id;
                });
                if (!node || node == m_vCivicGraph.end()) continue;
                const auto distance = static_cast<int>(static_cast<unsigned>(current->distanceCost) +
                                                       static_cast<unsigned>(culture.GetCivicCost(id, true)));
                if (distance <= node->distanceCost) {
                    node->distanceCost = distance;
                    node->previousNodeID = currentID;
                }
                node->preReqs.push_back(currentID);
            }
        }
    }
}

Civic::Civic() = default;
}

namespace GameCore::Analysis {

// Linux XP2 RVA 0x21df6e0
int Civic::ComputeCultureCost(const CivicPath& civicPath) const {
    const auto& culture = GameCore::Game::Culture::Get();
    int total = 0;
    for (auto id : civicPath) total += culture.GetCivicCost(id, true);
    return total;
}

} // namespace GameCore::Analysis
