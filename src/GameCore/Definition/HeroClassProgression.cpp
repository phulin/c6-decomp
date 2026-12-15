#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fec10
void HeroClassProgression::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x21fec50
void HeroClassProgression::SetHeroClassType(const char* heroClassType) {
    m_HeroClassType = heroClassType ? heroClassType : "";
    m_HeroClassTypeHash = heroClassType ? GameCore::Utilities::MakeHash(heroClassType) : 0;
}

// Linux XP2 RVA 0x2239c50
HeroClassProgression::HeroClassProgression() = default;

// Linux XP2 RVA 0x227d230
// Linux XP2 RVA 0x227d260
HeroClassProgression::~HeroClassProgression() = default;

// Linux XP2 RVA 0x231ca10
void HeroClassProgression::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2296b00
    [[nodiscard]] std::int32_t HeroClassProgression::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2239cd0
    void HeroClassProgression::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22dd280
    void HeroClassProgression::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x265b1a0
    [[nodiscard]] std::optional<std::int32_t> HeroClassProgression::GetAbilityCharges() const { return m_AbilityCharges; }

    // Linux XP2 RVA 0x2239ce0
    void HeroClassProgression::SetAbilityCharges(const std::optional<std::int32_t>& abilityCharges) { m_AbilityCharges = abilityCharges; }

    // Linux XP2 RVA 0x265b160
    [[nodiscard]] std::optional<std::int32_t> HeroClassProgression::GetCombatStrength() const { return m_CombatStrength; }

    // Linux XP2 RVA 0x2239cf0
    void HeroClassProgression::SetCombatStrength(const std::optional<std::int32_t>& combatStrength) { m_CombatStrength = combatStrength; }

    // Linux XP2 RVA 0x265ae90
    [[nodiscard]] std::uint32_t HeroClassProgression::GetEraTypeHash() const { return m_EraTypeHash; }

    // Linux XP2 RVA 0x265ae80
    [[nodiscard]] std::uint32_t HeroClassProgression::GetHeroClassTypeHash() const { return m_HeroClassTypeHash; }

    // Linux XP2 RVA 0x265b180
    [[nodiscard]] std::optional<std::int32_t> HeroClassProgression::GetRangedCombatStrength() const { return m_RangedCombatStrength; }

    // Linux XP2 RVA 0x2239d00
    void HeroClassProgression::SetRangedCombatStrength(const std::optional<std::int32_t>& rangedCombatStrength) { m_RangedCombatStrength = rangedCombatStrength; }

    // Linux XP2 RVA 0x2296b70
    void HeroClassProgression::SetHeroClassReference(const HeroClass* heroClassReference) { m_HeroClassReference = heroClassReference; }

    [[nodiscard]] const HeroClass* HeroClassProgression::hero_class_reference() const { return m_HeroClassReference; }

}
