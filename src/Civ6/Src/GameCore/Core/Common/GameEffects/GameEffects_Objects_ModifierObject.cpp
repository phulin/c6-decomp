#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

#include <algorithm>

#include <cstdint>

#include <functional>

#include <tuple>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23357f0
ModifierObject::ModifierObject()
    : m_InstanceId(0),
      m_OnDestroyedEvent(std::function<void(GameEffects::ModifierObjectReference&)>{}) {}

// Linux XP2 RVA 0x2335920
GameEffects::ModifierObjectReference ModifierObject::GetPrimaryObject() {
    return shared_from_this();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x2335940
int GameEffects::Objects::ModifierObject::GetInstanceId() const { return m_InstanceId; }

// Linux XP2 RVA 0x2335950
void GameEffects::Objects::ModifierObject::SetInstanceId(int value) { this->m_InstanceId = value; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2335960
bool ModifierObject::Equals(const GameEffects::IModifierObject& rhs) const {
    return *this == rhs;
}

// Linux XP2 RVA 0x2335970
void ModifierObject::MarkAsOwner(int instanceId) {
    const auto range = std::equal_range(m_ModifiersOwnedByThis.begin(), m_ModifiersOwnedByThis.end(), instanceId);
    if (range.first == range.second) m_ModifiersOwnedByThis.emplace(range.first, instanceId);
}

// Linux XP2 RVA 0x23359c0
void ModifierObject::ClearOwner(int instanceId) {
    const auto range = std::equal_range(m_ModifiersOwnedByThis.begin(), m_ModifiersOwnedByThis.end(), instanceId);
    if (range.first != range.second) m_ModifiersOwnedByThis.erase(range.first);
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x2335a20
const std::vector<int, std::allocator<int> > & GameEffects::Objects::ModifierObject::GetOwnedModifiers() const { return m_ModifiersOwnedByThis; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2335a30
void ModifierObject::MarkAsAffected(const GameEffects::ModifierId& modifierId, int instanceId) {
    const auto first = ASL::StdLib::Lower_bound::lower_bound(m_ModifiersAffectingThis.begin(), m_ModifiersAffectingThis.end(), modifierId,
        // Linux XP2 RVA 0x23f9580
        [](const std::tuple<std::string, int>& item, const std::string& key) { return std::get<0>(item) < key; });
    const auto last = std::upper_bound(first, m_ModifiersAffectingThis.end(), modifierId,
        // Linux XP2 RVA 0x23f9660
        [](const std::string& key, const std::tuple<std::string, int>& item) { return key < std::get<0>(item); });
    if (first != last) {
        auto it = first;
        do {
            if (std::get<1>(*it) == instanceId) return;
            ++it;
        } while (it != last);
    }
    m_ModifiersAffectingThis.emplace(first, modifierId, instanceId);
}

// Linux XP2 RVA 0x2335ac0
void ModifierObject::ClearAffected(int instanceId) {
    const auto newEnd = std::remove_if(m_ModifiersAffectingThis.begin(), m_ModifiersAffectingThis.end(),
        // Linux XP2 RVA 0x23f96c0
        [instanceId](const std::tuple<std::string, int>& item) { return std::get<1>(item) == instanceId; });
    m_ModifiersAffectingThis.erase(newEnd, m_ModifiersAffectingThis.end());
}

// Linux XP2 RVA 0x2335c10
void ModifierObject::GetModifiersAffecting(const GameEffects::ModifierId& modifierId, std::vector<int>& modifiers) const {
    const auto first = ASL::StdLib::Lower_bound::lower_bound(m_ModifiersAffectingThis.begin(), m_ModifiersAffectingThis.end(), modifierId,
        // Linux XP2 RVA 0x23f9760
        [](const std::tuple<std::string, int>& item, const std::string& key) { return std::get<0>(item) < key; });
    const auto last = std::upper_bound(first, m_ModifiersAffectingThis.end(), modifierId,
        // Linux XP2 RVA 0x23f9840
        [](const std::string& key, const std::tuple<std::string, int>& item) { return key < std::get<0>(item); });
    modifiers.reserve(last - first);
    for (auto it = first; it != last; ++it) modifiers.push_back(std::get<1>(*it));
}

// Linux XP2 RVA 0x2335cd0
void ModifierObject::GetModifiersAffecting(std::vector<int>& modifiers) const {
    modifiers.reserve(m_ModifiersAffectingThis.size());
    for (const auto& item : m_ModifiersAffectingThis) modifiers.push_back(std::get<1>(item));
}

// Linux XP2 RVA 0x2335d50
void ModifierObject::CacheRequirement(GameEffects::RequirementReference requirement) {
    const std::string id = requirement->GetDefinition()->GetId();
    const auto& context = requirement->GetContext();
    const int contextId = context ? context->GetInstanceId() : 0;
    const auto hash = GameCore::Utilities::MakeHash(id.c_str());
    auto& cached = m_Requirements[{contextId, hash, id}];
    cached = requirement;
}

// Linux XP2 RVA 0x2335e80
void ModifierObject::CacheRequirementSet(GameEffects::RequirementSetReference requirementSet) {
    const std::string id = requirementSet->GetDefinition()->GetId();
    const auto& context = requirementSet->GetContext();
    const int contextId = context ? context->GetInstanceId() : 0;
    const auto hash = GameCore::Utilities::MakeHash(id.c_str());
    auto& cached = m_RequirementSets[{contextId, hash, id}];
    cached = requirementSet;
}

// Linux XP2 RVA 0x2335fb0
GameEffects::RequirementReference ModifierObject::GetRequirement(const GameEffects::RequirementId& id, int contextId) const {
    const auto hash = GameCore::Utilities::MakeHash(id.c_str());
    const auto it = m_Requirements.find({contextId, hash, id});
    if (it == m_Requirements.end()) return nullptr;
    return it->second.lock();
}

// Linux XP2 RVA 0x2336060
GameEffects::RequirementSetReference ModifierObject::GetRequirementSet(const GameEffects::RequirementSetId& id, int contextId) const {
    const auto hash = GameCore::Utilities::MakeHash(id.c_str());
    const auto it = m_RequirementSets.find({contextId, hash, id});
    if (it == m_RequirementSets.end()) return nullptr;
    return it->second.lock();
}

// Linux XP2 RVA 0x2336110
size_t ModifierObject::LookupKeyHasher::operator()(const LookupKey& key) const {
    std::uint64_t seed = 0;
    GameEffects::MakeHash(seed, std::get<0>(key), std::get<1>(key));
    return seed;
}

ModifierObject::~ModifierObject() = default;

} // namespace GameEffects::Objects
