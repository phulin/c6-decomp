#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class HeroClass; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class HeroClassProgression; }

namespace GameCore::Definition {

class HeroClassProgressionCollectionBuilder {
public:
    // XP2 declaration 0x21fec90
    static GameCore::Definition::HeroClassProgression * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fee60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fee70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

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

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21fee80
void ResolveReferences_HeroClassProgressionHeroClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassProgressionCollection & heroClassProgression, const GameCore::Definition::HeroClassCollection & heroClassDefinitions);

} // namespace GameCore::Definition
