#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GameSpeed; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class GameSpeed_Turn final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_MonthIncrement;
    int32 m_TurnsPerIncrement;
    ::String::Basic m_GameSpeedType;
    const GameCore::Definition::GameSpeed * m_GameSpeedReference;
public:
    // XP2 declaration 0x2235630
    GameSpeed_Turn() = default;
    // XP2 declaration 0x227c2c0
    // XP2 declaration 0x227c2f0
    GameSpeed_Turn(const GameCore::Definition::GameSpeed_Turn &);
    GameSpeed_Turn(GameCore::Definition::GameSpeed_Turn &&);
    GameCore::Definition::GameSpeed_Turn & operator=(const GameCore::Definition::GameSpeed_Turn &);
    GameCore::Definition::GameSpeed_Turn & operator=(GameCore::Definition::GameSpeed_Turn &&);
    // XP2 declaration 0x2293ea0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2235670
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cf0f0
    void SetCollectionIndex(uint32 index);
    const char * GetGameSpeedType() const;
    // XP2 declaration 0x21f9fd0
    void SetGameSpeedType(const char * gameSpeedType);
    // XP2 declaration 0x2965230
    int32 GetMonthIncrement() const;
    // XP2 declaration 0x2235680
    void SetMonthIncrement(int32 monthIncrement);
    // XP2 declaration 0x26679a0
    int32 GetTurnsPerIncrement() const;
    // XP2 declaration 0x2235690
    void SetTurnsPerIncrement(int32 turnsPerIncrement);
    const GameCore::Definition::GameSpeed * GetGameSpeedReference() const;
    // XP2 declaration 0x22945b0
    void SetGameSpeedReference(const GameCore::Definition::GameSpeed * gameSpeedReference);
    // XP2 declaration 0x231c190
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GameSpeed_Turn; }

namespace GameCore::Definition {

class GameSpeed_TurnCollectionBuilder {
public:
    // XP2 declaration 0x21f9ff0
    static GameCore::Definition::GameSpeed_Turn * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa0b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa0c0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::GameSpeed_Turn::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GameSpeed_Turn::SetMonthIncrement(int32 monthIncrement) {
    this->m_MonthIncrement = monthIncrement;
}
inline void GameCore::Definition::GameSpeed_Turn::SetTurnsPerIncrement(int32 turnsPerIncrement) {
    this->m_TurnsPerIncrement = turnsPerIncrement;
}
inline int32 GameCore::Definition::GameSpeed_Turn::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GameSpeed_Turn::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::GameSpeed_Turn::GetTurnsPerIncrement() const {
    return m_TurnsPerIncrement;
}
inline int32 GameCore::Definition::GameSpeed_Turn::GetMonthIncrement() const {
    return m_MonthIncrement;
}

namespace GameCore::Definition {
inline void GameSpeed_Turn::SetGameSpeedReference(const GameCore::Definition::GameSpeed * gameSpeedReference) { m_GameSpeedReference = gameSpeedReference; }
}
namespace GameCore::Definition {
inline void GameSpeed_Turn::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21fa0d0
void ResolveReferences_GameSpeed_TurnGameSpeedReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GameSpeed_TurnCollection & gameSpeed_Turn, const GameCore::Definition::GameSpeedCollection & gameSpeedDefinitions);

} // namespace GameCore::Definition
