#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClassProgression.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void HeroClassProgression::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void HeroClassProgression::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void HeroClassProgression::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) { m_HeroClassReference = heroClassReference; }
}
namespace GameCore::Definition {
inline void HeroClassProgression::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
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
