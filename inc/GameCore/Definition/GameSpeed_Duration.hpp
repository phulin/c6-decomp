#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~GameSpeed_Duration();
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
