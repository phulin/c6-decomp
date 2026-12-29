#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GameSpeed final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GameSpeedTypeHash;
    int32 m_CivicUnlockMaxCost;
    int32 m_CivicUnlockMinCost;
    int32 m_CivicUnlockPerTurnDrop;
    int32 m_CostMultiplier;
    ::String::Basic m_GameSpeedType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Name;
    GameCore::Definition::GameSpeed_ScalingReferenceCollection m_GameSpeedScalingCollection;
    GameCore::Definition::GameSpeed_TurnReferenceCollection m_GameSpeedTurnCollection;
public:
    // XP2 declaration 0x22350a0
    GameSpeed() = default;
    // XP2 declaration 0x227c100
    // XP2 declaration 0x227c150
    GameSpeed(const GameCore::Definition::GameSpeed &);
    GameSpeed(GameCore::Definition::GameSpeed &&);
    GameCore::Definition::GameSpeed & operator=(const GameCore::Definition::GameSpeed &);
    GameCore::Definition::GameSpeed & operator=(GameCore::Definition::GameSpeed &&);
    // XP2 declaration 0x2293a80
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2235130
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295bd60
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cddc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21e4d50
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c110
    const char * GetTypeName() const;
    // XP2 declaration 0x2a812f0
    int32 GetCivicUnlockMaxCost() const;
    // XP2 declaration 0x2235140
    void SetCivicUnlockMaxCost(int32 civicUnlockMaxCost);
    // XP2 declaration 0x2a81300
    int32 GetCivicUnlockMinCost() const;
    // XP2 declaration 0x2235150
    void SetCivicUnlockMinCost(int32 civicUnlockMinCost);
    // XP2 declaration 0x2a81310
    int32 GetCivicUnlockPerTurnDrop() const;
    // XP2 declaration 0x2235160
    void SetCivicUnlockPerTurnDrop(int32 civicUnlockPerTurnDrop);
    // XP2 declaration 0x2973f00
    int32 GetCostMultiplier() const;
    // XP2 declaration 0x2235170
    void SetCostMultiplier(int32 costMultiplier);
    const char * GetDescription() const;
    // XP2 declaration 0x21f9a50
    void SetDescription(const char * description);
    // XP2 declaration 0x21e3cd0
    const char * GetGameSpeedType() const;
    uint32 GetGameSpeedTypeHash() const;
    // XP2 declaration 0x21f9ab0
    void SetGameSpeedType(const char * gameSpeedType);
    // XP2 declaration 0x295bd70
    const char * GetName() const;
    // XP2 declaration 0x21f9af0
    void SetName(const char * name);
    // XP2 declaration 0x2be5990
    const GameCore::Definition::GameSpeed_ScalingReferenceCollection & GetGameSpeedScalingCollection() const;
    // XP2 declaration 0x2293d60
    void SetGameSpeedScalingCollection(GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection);
    // XP2 declaration 0x2667970
    const GameCore::Definition::GameSpeed_TurnReferenceCollection & GetGameSpeedTurnCollection() const;
    // XP2 declaration 0x22940e0
    void SetGameSpeedTurnCollection(GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection);
    // XP2 declaration 0x231c0e0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GameSpeed; }

namespace GameCore::Definition {

class GameSpeedCollectionBuilder {
public:
    // XP2 declaration 0x21f9b50
    static GameCore::Definition::GameSpeed * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9ce0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9cf0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
