#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class HeroClassProgression : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::optional<std::int32_t> GetAbilityCharges() const;
    void SetAbilityCharges(const std::optional<std::int32_t>& abilityCharges);
    [[nodiscard]] std::optional<std::int32_t> GetCombatStrength() const;
    void SetCombatStrength(const std::optional<std::int32_t>& combatStrength);
    [[nodiscard]] std::uint32_t GetEraTypeHash() const;
    [[nodiscard]] std::uint32_t GetHeroClassTypeHash() const;
    [[nodiscard]] std::optional<std::int32_t> GetRangedCombatStrength() const;
    void SetRangedCombatStrength(const std::optional<std::int32_t>& rangedCombatStrength);
    void SetHeroClassReference(const HeroClass* heroClassReference);

    void SetEraType(const char * eraType);
    void SetHeroClassType(const char * heroClassType);
    HeroClassProgression();
    virtual ~HeroClassProgression();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const HeroClass* hero_class_reference() const;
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
