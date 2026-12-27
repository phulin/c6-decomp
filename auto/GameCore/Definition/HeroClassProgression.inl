#pragma once
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Optional.inl"
inline void GameCore::Definition::HeroClassProgression::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::HeroClassProgression::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::HeroClassProgression::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::HeroClassProgression::GetHeroClassTypeHash() const {
    return m_HeroClassTypeHash;
}
inline uint32 GameCore::Definition::HeroClassProgression::GetEraTypeHash() const {
    return m_EraTypeHash;
}
namespace GameCore::Definition {
inline void HeroClassProgression::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) { m_HeroClassReference = heroClassReference; }
}
namespace GameCore::Definition {
inline void HeroClassProgression::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline HeroClassProgression::~HeroClassProgression() = default;
}
namespace GameCore::Definition {
inline GameCore::Optional<int> HeroClassProgression::GetAbilityCharges() const {
    return m_AbilityCharges;
}
}
namespace GameCore::Definition {
inline void HeroClassProgression::SetAbilityCharges(const GameCore::Optional<int> & abilityCharges) {
    m_AbilityCharges = abilityCharges;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> HeroClassProgression::GetCombatStrength() const {
    return m_CombatStrength;
}
}
namespace GameCore::Definition {
inline void HeroClassProgression::SetCombatStrength(const GameCore::Optional<int> & combatStrength) {
    m_CombatStrength = combatStrength;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> HeroClassProgression::GetRangedCombatStrength() const {
    return m_RangedCombatStrength;
}
}
namespace GameCore::Definition {
inline void HeroClassProgression::SetRangedCombatStrength(const GameCore::Optional<int> & rangedCombatStrength) {
    m_RangedCombatStrength = rangedCombatStrength;
}
}
