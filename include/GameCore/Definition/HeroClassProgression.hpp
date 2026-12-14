#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class HeroClassProgression : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2296b00
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2239cd0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22dd280
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x265b1a0
    [[nodiscard]] std::optional<std::int32_t> GetAbilityCharges() const { return m_AbilityCharges; }
    // Linux XP2 RVA 0x2239ce0
    void SetAbilityCharges(const std::optional<std::int32_t>& abilityCharges) { m_AbilityCharges = abilityCharges; }
    // Linux XP2 RVA 0x265b160
    [[nodiscard]] std::optional<std::int32_t> GetCombatStrength() const { return m_CombatStrength; }
    // Linux XP2 RVA 0x2239cf0
    void SetCombatStrength(const std::optional<std::int32_t>& combatStrength) { m_CombatStrength = combatStrength; }
    // Linux XP2 RVA 0x265ae90
    [[nodiscard]] std::uint32_t GetEraTypeHash() const { return m_EraTypeHash; }
    // Linux XP2 RVA 0x265ae80
    [[nodiscard]] std::uint32_t GetHeroClassTypeHash() const { return m_HeroClassTypeHash; }
    // Linux XP2 RVA 0x265b180
    [[nodiscard]] std::optional<std::int32_t> GetRangedCombatStrength() const { return m_RangedCombatStrength; }
    // Linux XP2 RVA 0x2239d00
    void SetRangedCombatStrength(const std::optional<std::int32_t>& rangedCombatStrength) { m_RangedCombatStrength = rangedCombatStrength; }
    // Linux XP2 RVA 0x2296b70
    void SetHeroClassReference(const HeroClass* heroClassReference) { m_HeroClassReference = heroClassReference; }

    // XP2 declaration 0x21fec10
    void SetEraType(const char * eraType);
    // XP2 declaration 0x21fec50
    void SetHeroClassType(const char * heroClassType);
    HeroClassProgression();
    virtual ~HeroClassProgression();
    // XP2 declaration 0x231ca10
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_EraTypeHash;  // 0x18
    std::uint32_t m_HeroClassTypeHash;  // 0x1c
    std::optional<std::int32_t> m_AbilityCharges;  // 0x20
    std::optional<std::int32_t> m_CombatStrength;  // 0x28
    std::optional<std::int32_t> m_RangedCombatStrength;  // 0x30
    std::string m_EraType;  // 0x38
    std::string m_HeroClassType;  // 0x40
    const HeroClass* m_HeroClassReference;  // 0x48
};

} // namespace GameCore::Definition
