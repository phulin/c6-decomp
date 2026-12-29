#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class HeroClass; }
namespace GameCore::Definition { class UnitCommand; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class HeroClassUnitCommand final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_HeroClassTypeHash;
    uint32 m_UnitCommandTypeHash;
    ::String::Basic m_HeroClassType;
    ::String::Basic m_UnitCommandType;
    GameCore::Optional<bool> m_Passive;
    const GameCore::Definition::HeroClass * m_HeroClassReference;
    const GameCore::Definition::UnitCommand * m_UnitCommandReference;
public:
    // XP2 declaration 0x2239e10
    HeroClassUnitCommand() = default;
    // XP2 declaration 0x227d280
    // XP2 declaration 0x227d2b0
    HeroClassUnitCommand(const GameCore::Definition::HeroClassUnitCommand &);
    HeroClassUnitCommand(GameCore::Definition::HeroClassUnitCommand &&);
    GameCore::Definition::HeroClassUnitCommand & operator=(const GameCore::Definition::HeroClassUnitCommand &);
    GameCore::Definition::HeroClassUnitCommand & operator=(GameCore::Definition::HeroClassUnitCommand &&);
    // XP2 declaration 0x2296bb0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2239e80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dd580
    void SetCollectionIndex(uint32 index);
    const char * GetHeroClassType() const;
    uint32 GetHeroClassTypeHash() const;
    // XP2 declaration 0x21fee90
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x265b350
    GameCore::Optional<bool> IsPassive() const;
    // XP2 declaration 0x2239e90
    void SetIsPassive(const GameCore::Optional<bool> & passive);
    const char * GetUnitCommandType() const;
    // XP2 declaration 0x265b330
    uint32 GetUnitCommandTypeHash() const;
    // XP2 declaration 0x21feed0
    void SetUnitCommandType(const char * unitCommandType);
    // XP2 declaration 0x265b340
    const GameCore::Definition::HeroClass * GetHeroClassReference() const;
    // XP2 declaration 0x2296bd0
    void SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference);
    const GameCore::Definition::UnitCommand * GetUnitCommandReference() const;
    // XP2 declaration 0x2296c60
    void SetUnitCommandReference(const GameCore::Definition::UnitCommand * unitCommandReference);
    // XP2 declaration 0x231ca20
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class HeroClassUnitCommand; }

namespace GameCore::Definition {

class HeroClassUnitCommandCollectionBuilder {
public:
    // XP2 declaration 0x21fef10
    static GameCore::Definition::HeroClassUnitCommand * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ff020
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ff030
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

inline void GameCore::Definition::HeroClassUnitCommand::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::HeroClassUnitCommand::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::HeroClassUnitCommand::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::HeroClassUnitCommand::GetUnitCommandTypeHash() const {
    return m_UnitCommandTypeHash;
}

namespace GameCore::Definition {
inline void HeroClassUnitCommand::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) { m_HeroClassReference = heroClassReference; }
}
namespace GameCore::Definition {
inline void HeroClassUnitCommand::SetUnitCommandReference(const GameCore::Definition::UnitCommand * unitCommandReference) { m_UnitCommandReference = unitCommandReference; }
}
namespace GameCore::Definition {
inline void HeroClassUnitCommand::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::HeroClass * HeroClassUnitCommand::GetHeroClassReference() const { return m_HeroClassReference; }
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> HeroClassUnitCommand::IsPassive() const {
    return m_Passive;
}
}
namespace GameCore::Definition {
inline void HeroClassUnitCommand::SetIsPassive(const GameCore::Optional<bool> & passive) {
    m_Passive = passive;
}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ff040
void ResolveReferences_HeroClassUnitCommandHeroClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassUnitCommandCollection & heroClassUnitCommand, const GameCore::Definition::HeroClassCollection & heroClassDefinitions);
// XP2 declaration 0x21ff050
void ResolveReferences_HeroClassUnitCommandUnitCommandReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassUnitCommandCollection & heroClassUnitCommand, const GameCore::Definition::UnitCommandCollection & unitCommandDefinitions);

} // namespace GameCore::Definition
