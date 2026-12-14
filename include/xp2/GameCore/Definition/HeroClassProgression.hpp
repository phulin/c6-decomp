#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class HeroClassProgression : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fec10
    void SetEraType(const char * eraType);
    // XP2 declaration 0x21fec50
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x2239c50
    HeroClassProgression();
    // XP2 declaration 0x2239cd0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2239ce0
    // DWARF: void SetAbilityCharges(const GameCore::Optional<int> & abilityCharges);
    void SetAbilityCharges(const xp2::Type<"GameCore::Optional<int>"> & abilityCharges);
    // XP2 declaration 0x2239cf0
    // DWARF: void SetCombatStrength(const GameCore::Optional<int> & combatStrength);
    void SetCombatStrength(const xp2::Type<"GameCore::Optional<int>"> & combatStrength);
    // XP2 declaration 0x2239d00
    // DWARF: void SetRangedCombatStrength(const GameCore::Optional<int> & rangedCombatStrength);
    void SetRangedCombatStrength(const xp2::Type<"GameCore::Optional<int>"> & rangedCombatStrength);
    // XP2 declaration 0x227d230
    // XP2 declaration 0x227d260
    virtual ~HeroClassProgression();
    // XP2 declaration 0x2296b00
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2296b70
    void SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference);
    // XP2 declaration 0x22dd280
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ca10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x265ae80
    uint32_t GetHeroClassTypeHash() const;
    // XP2 declaration 0x265ae90
    uint32_t GetEraTypeHash() const;
    // XP2 declaration 0x265b160
    // DWARF: GameCore::Optional<int> GetCombatStrength() const;
    xp2::Type<"GameCore::Optional<int>"> GetCombatStrength() const;
    // XP2 declaration 0x265b180
    // DWARF: GameCore::Optional<int> GetRangedCombatStrength() const;
    xp2::Type<"GameCore::Optional<int>"> GetRangedCombatStrength() const;
    // XP2 declaration 0x265b1a0
    // DWARF: GameCore::Optional<int> GetAbilityCharges() const;
    xp2::Type<"GameCore::Optional<int>"> GetAbilityCharges() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EraTypeHash;  // 0x18
    uint32_t m_HeroClassTypeHash;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_AbilityCharges;  // 0x20
    xp2::Type<"GameCore::Optional<int>"> m_CombatStrength;  // 0x28
    xp2::Type<"GameCore::Optional<int>"> m_RangedCombatStrength;  // 0x30
    String::Basic m_EraType;  // 0x38
    String::Basic m_HeroClassType;  // 0x40
    const GameCore::Definition::HeroClass * m_HeroClassReference;  // 0x48
};

} // namespace xp2::GameCore::Definition
