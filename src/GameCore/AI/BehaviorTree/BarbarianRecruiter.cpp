#include "GameCore/AI/BehaviorTree/BarbarianRecruiter.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Barbarian/Manager.hpp"

#include <algorithm>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b2420
bool BarbarianRecruiter::ChooseUnitsFrom(std::vector<Unit::Instance*>& availableUnits) {
    const auto& name = manager.names.at(manager.GetTribeType(m_tribe));
    const auto& type = manager.types.at(name.type);
    enum Role { melee, ranged, siege, support };
    const std::array tags{
        m_attackDef ? m_attackDef->GetMeleeTag() : type.melee.c_str(),
        m_attackDef ? m_attackDef->GetRangeTag() : type.ranged.c_str(),
        m_attackDef ? m_attackDef->GetSiegeTag() : type.siege.c_str(),
        m_attackDef ? m_attackDef->GetSupportTag() : type.support.c_str()
    };
    std::array<std::vector<Unit::Instance*>, 4> selected;
    for (auto* unit : availableUnits) {
        if (unit->GetBarbarianTribeIndex() != m_tribe) continue;
        const auto& unitTags = manager.player->definitions.at(unit->type).tags;
        auto has = [&](const char* tag) {
            return tag && *tag && std::ranges::find(unitTags, tag) != unitTags.end();
        };
        // The first matching role owns the candidate even when its quota is zero.
        for (Role role : {melee, ranged, support, siege}) {
            if (!has(tags[role]) || (role == melee && has("CLASS_ZOMBIE"))) continue;
            auto& group = selected[role];
            if (group.size() < m_counts[role]) group.push_back(unit);
            else {
                for (auto*& incumbent : group) {
                    if (unit->health.damage >= incumbent->health.damage) continue;
                    incumbent = unit;
                    break;
                }
            }
            break;
        }
    }

    for (Role role : {melee, ranged, support, siege}) {
        if (selected[role].size() >= m_counts[role]) continue;
        // A second recruitment pass cannot overwrite the original shortages.
        if (m_neededTags.empty()) {
            for (Role i : {melee, ranged, siege, support})
                m_neededTags.insert(m_neededTags.end(), m_counts[i] - selected[i].size(), tags[i] ? tags[i] : "");
        }
        return false;
    }
    availableUnits = selected[melee];
    for (Role i : {ranged, siege, support})
        availableUnits.insert(availableUnits.end(), selected[i].begin(), selected[i].end());
    return true;
}

// Linux XP2 RVA 0x26b3460
BarbarianRecruiter::BarbarianRecruiter(const GameCore::Barbarian::Manager& barbarians, int tribe,
    unsigned melee, unsigned ranged, unsigned siege, unsigned support, Definition::BarbarianAttackForceReference def)
    : m_tribe(tribe), m_counts{melee, ranged, siege, support}, m_attackDef(def), manager(barbarians) {}

// Linux XP2 RVA 0x26b34d0
const BarbarianRecruiter::TagList& BarbarianRecruiter::GetNeededUnitTags() {
    return m_neededTags;
}

// Linux XP2 RVA 0x26b34e0
BarbarianRecruiter::~BarbarianRecruiter() = default;

} // namespace GameCore::AI::BehaviorTree
