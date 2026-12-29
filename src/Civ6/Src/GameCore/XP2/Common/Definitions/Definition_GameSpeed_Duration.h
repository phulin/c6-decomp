#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GameSpeed_Duration final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_NumberOfTurnsOnStandard;
    int32 m_NumberOfTurnsScaled;
    ::String::Basic m_GameSpeedScalingType;
public:
    // XP2 declaration 0x22353e0
    GameSpeed_Duration() = default;
    // XP2 declaration 0x227c1d0
    // XP2 declaration 0x227c200
    GameSpeed_Duration(const GameCore::Definition::GameSpeed_Duration &);
    GameSpeed_Duration(GameCore::Definition::GameSpeed_Duration &&);
    GameCore::Definition::GameSpeed_Duration & operator=(const GameCore::Definition::GameSpeed_Duration &);
    GameCore::Definition::GameSpeed_Duration & operator=(GameCore::Definition::GameSpeed_Duration &&);
    // XP2 declaration 0x2294240
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2235420
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ce5c0
    void SetCollectionIndex(uint32 index);
    const char * GetGameSpeedScalingType() const;
    // XP2 declaration 0x21f9d20
    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    // XP2 declaration 0x2be5a00
    int32 GetNumberOfTurnsOnStandard() const;
    // XP2 declaration 0x2235430
    void SetNumberOfTurnsOnStandard(int32 numberOfTurnsOnStandard);
    // XP2 declaration 0x2be5a10
    int32 GetNumberOfTurnsScaled() const;
    // XP2 declaration 0x2235440
    void SetNumberOfTurnsScaled(int32 numberOfTurnsScaled);
    // XP2 declaration 0x231c140
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GameSpeed_Duration; }

namespace GameCore::Definition {

class GameSpeed_DurationCollectionBuilder {
public:
    // XP2 declaration 0x21f9d40
    static GameCore::Definition::GameSpeed_Duration * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9e00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9e10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GameSpeed_Duration::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsOnStandard(int32 numberOfTurnsOnStandard) {
    this->m_NumberOfTurnsOnStandard = numberOfTurnsOnStandard;
}
inline void GameCore::Definition::GameSpeed_Duration::SetNumberOfTurnsScaled(int32 numberOfTurnsScaled) {
    this->m_NumberOfTurnsScaled = numberOfTurnsScaled;
}
inline int32 GameCore::Definition::GameSpeed_Duration::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GameSpeed_Duration::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::GameSpeed_Duration::GetNumberOfTurnsOnStandard() const {
    return m_NumberOfTurnsOnStandard;
}
inline int32 GameCore::Definition::GameSpeed_Duration::GetNumberOfTurnsScaled() const {
    return m_NumberOfTurnsScaled;
}
namespace GameCore::Definition {
inline void GameSpeed_Duration::SetGameSpeedScalingType(const char * gameSpeedScalingType) {
    if (gameSpeedScalingType) {
        m_GameSpeedScalingType = gameSpeedScalingType;
    } else {
        m_GameSpeedScalingType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GameSpeed_Duration::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
