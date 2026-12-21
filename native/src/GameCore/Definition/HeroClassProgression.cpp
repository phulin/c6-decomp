#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/HeroClassProgression.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2239cd0
void GameCore::Definition::HeroClassProgression::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2296b00
int32 GameCore::Definition::HeroClassProgression::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22dd280
void GameCore::Definition::HeroClassProgression::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x265ae80
uint32 GameCore::Definition::HeroClassProgression::GetHeroClassTypeHash() const {
    return m_HeroClassTypeHash;
}

// Linux XP2 RVA 0x265ae90
uint32 GameCore::Definition::HeroClassProgression::GetEraTypeHash() const {
    return m_EraTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fec10
void HeroClassProgression::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fec50
void HeroClassProgression::SetHeroClassType(const char * heroClassType) {
    if (heroClassType) {
        m_HeroClassType = heroClassType;
        m_HeroClassTypeHash = GameCore::Utilities::MakeHash(heroClassType);
    } else {
        m_HeroClassType.Empty();
        m_HeroClassTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2296b70
void HeroClassProgression::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) { m_HeroClassReference = heroClassReference; }

// Linux XP2 RVA 0x231ca10
void HeroClassProgression::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2239c50
HeroClassProgression::HeroClassProgression() = default;

// Linux XP2 RVA 0x227d230
// Linux XP2 RVA 0x227d260
HeroClassProgression::~HeroClassProgression() = default;

// Linux XP2 RVA 0x265b1a0
GameCore::Optional<int> HeroClassProgression::GetAbilityCharges() const {
    return m_AbilityCharges;
}

// Linux XP2 RVA 0x2239ce0
void HeroClassProgression::SetAbilityCharges(const GameCore::Optional<int> & abilityCharges) {
    m_AbilityCharges = abilityCharges;
}

// Linux XP2 RVA 0x265b160
GameCore::Optional<int> HeroClassProgression::GetCombatStrength() const {
    return m_CombatStrength;
}

// Linux XP2 RVA 0x2239cf0
void HeroClassProgression::SetCombatStrength(const GameCore::Optional<int> & combatStrength) {
    m_CombatStrength = combatStrength;
}

// Linux XP2 RVA 0x265b180
GameCore::Optional<int> HeroClassProgression::GetRangedCombatStrength() const {
    return m_RangedCombatStrength;
}

// Linux XP2 RVA 0x2239d00
void HeroClassProgression::SetRangedCombatStrength(const GameCore::Optional<int> & rangedCombatStrength) {
    m_RangedCombatStrength = rangedCombatStrength;
}

} // namespace GameCore::Definition
