#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class HeroClass; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class HeroClassProgression final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EraTypeHash;
    uint32 m_HeroClassTypeHash;
    GameCore::Optional<int> m_AbilityCharges;
    GameCore::Optional<int> m_CombatStrength;
    GameCore::Optional<int> m_RangedCombatStrength;
    ::String::Basic m_EraType;
    ::String::Basic m_HeroClassType;
    const GameCore::Definition::HeroClass * m_HeroClassReference;
public:
    // XP2 declaration 0x2239c50
    HeroClassProgression() = default;
    // XP2 declaration 0x227d230
    // XP2 declaration 0x227d260
    virtual ~HeroClassProgression();
    HeroClassProgression(const GameCore::Definition::HeroClassProgression &);
    HeroClassProgression(GameCore::Definition::HeroClassProgression &&);
    GameCore::Definition::HeroClassProgression & operator=(const GameCore::Definition::HeroClassProgression &);
    GameCore::Definition::HeroClassProgression & operator=(GameCore::Definition::HeroClassProgression &&);
    // XP2 declaration 0x2296b00
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2239cd0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dd280
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x265b1a0
    GameCore::Optional<int> GetAbilityCharges() const;
    // XP2 declaration 0x2239ce0
    void SetAbilityCharges(const GameCore::Optional<int> & abilityCharges);
    // XP2 declaration 0x265b160
    GameCore::Optional<int> GetCombatStrength() const;
    // XP2 declaration 0x2239cf0
    void SetCombatStrength(const GameCore::Optional<int> & combatStrength);
    const char * GetEraType() const;
    // XP2 declaration 0x265ae90
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x21fec10
    void SetEraType(const char * eraType);
    const char * GetHeroClassType() const;
    // XP2 declaration 0x265ae80
    uint32 GetHeroClassTypeHash() const;
    // XP2 declaration 0x21fec50
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x265b180
    GameCore::Optional<int> GetRangedCombatStrength() const;
    // XP2 declaration 0x2239d00
    void SetRangedCombatStrength(const GameCore::Optional<int> & rangedCombatStrength);
    const GameCore::Definition::HeroClass * GetHeroClassReference() const;
    // XP2 declaration 0x2296b70
    void SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference);
    // XP2 declaration 0x231ca10
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
