#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GameSpeed_Scaling final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GameSpeedScalingTypeHash;
    uint32 m_ScalingTypeHash;
    int32 m_DefaultCostMultiplier;
    ::String::Basic m_GameSpeedScalingType;
    ::String::Basic m_GameSpeedType;
    ::String::Basic m_ScalingType;
    GameCore::Definition::GameSpeed_DurationReferenceCollection m_GameSpeedDurationCollection;
public:
    // XP2 declaration 0x2235450
    GameSpeed_Scaling() = default;
    // XP2 declaration 0x227c230
    // XP2 declaration 0x227c270
    GameSpeed_Scaling(const GameCore::Definition::GameSpeed_Scaling &);
    GameSpeed_Scaling(GameCore::Definition::GameSpeed_Scaling &&);
    GameCore::Definition::GameSpeed_Scaling & operator=(const GameCore::Definition::GameSpeed_Scaling &);
    GameCore::Definition::GameSpeed_Scaling & operator=(GameCore::Definition::GameSpeed_Scaling &&);
    // XP2 declaration 0x2293b20
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22354e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ce8e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22cee10
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c180
    const char * GetTypeName() const;
    // XP2 declaration 0x2be5a20
    int32 GetDefaultCostMultiplier() const;
    // XP2 declaration 0x22354f0
    void SetDefaultCostMultiplier(int32 defaultCostMultiplier);
    const char * GetGameSpeedScalingType() const;
    uint32 GetGameSpeedScalingTypeHash() const;
    // XP2 declaration 0x21f9e20
    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    const char * GetGameSpeedType() const;
    // XP2 declaration 0x21f9e60
    void SetGameSpeedType(const char * gameSpeedType);
    const char * GetScalingType() const;
    // XP2 declaration 0x2be59c0
    uint32 GetScalingTypeHash() const;
    // XP2 declaration 0x21f9e80
    void SetScalingType(const char * scalingType);
    // XP2 declaration 0x2be59d0
    const GameCore::Definition::GameSpeed_DurationReferenceCollection & GetGameSpeedDurationCollection() const;
    // XP2 declaration 0x2294480
    void SetGameSpeedDurationCollection(GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection);
    // XP2 declaration 0x231c150
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GameSpeed_Scaling; }

namespace GameCore::Definition {

class GameSpeed_ScalingCollectionBuilder {
public:
    // XP2 declaration 0x21f9ec0
    static GameCore::Definition::GameSpeed_Scaling * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9fa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9fb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
