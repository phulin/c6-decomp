#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GoodyHutSubType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_SubTypeGoodyHutHash;
    int32 m_Heal;
    int32 m_Turn;
    int32 m_Weight;
    ::String::Basic m_GoodyHut;
    ::String::Basic m_ModifierID;
    ::String::Basic m_SubTypeGoodyHut;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    bool m_Experience : 1;
    bool m_MinOneCity : 1;
    bool m_Relic : 1;
    bool m_RequiresUnit : 1;
    bool m_Trader : 1;
    bool m_UpgradeUnit : 1;
public:
    // XP2 declaration 0x2235a70
    GoodyHutSubType() = default;
    // XP2 declaration 0x227c3b0
    // XP2 declaration 0x227c3f0
    GoodyHutSubType(const GameCore::Definition::GoodyHutSubType &);
    GoodyHutSubType(GameCore::Definition::GoodyHutSubType &&);
    GameCore::Definition::GoodyHutSubType & operator=(const GameCore::Definition::GoodyHutSubType &);
    GameCore::Definition::GoodyHutSubType & operator=(GameCore::Definition::GoodyHutSubType &&);
    // XP2 declaration 0x22946c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2235b00
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2b07c90
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cfc40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d0170
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c230
    const char * GetTypeName() const;
    // XP2 declaration 0x2b07dd0
    const char * GetDescription() const;
    // XP2 declaration 0x21fa260
    void SetDescription(const char * description);
    // XP2 declaration 0x2b07ba0
    bool IsExperience() const;
    // XP2 declaration 0x2235b10
    void SetIsExperience(bool experience);
    // XP2 declaration 0x29eb680
    const char * GetGoodyHut() const;
    // XP2 declaration 0x21fa2c0
    void SetGoodyHut(const char * goodyHut);
    // XP2 declaration 0x2b07bb0
    int32 GetHeal() const;
    // XP2 declaration 0x2235b20
    void SetHeal(int32 heal);
    // XP2 declaration 0x2b07b80
    bool IsMinOneCity() const;
    // XP2 declaration 0x2235b30
    void SetIsMinOneCity(bool minOneCity);
    const char * GetModifierID() const;
    // XP2 declaration 0x21fa2e0
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2b07bc0
    bool IsRelic() const;
    // XP2 declaration 0x2235b40
    void SetIsRelic(bool relic);
    // XP2 declaration 0x2b07c80
    bool IsRequiresUnit() const;
    // XP2 declaration 0x2235b50
    void SetIsRequiresUnit(bool requiresUnit);
    // XP2 declaration 0x242f9a0
    const char * GetSubTypeGoodyHut() const;
    // XP2 declaration 0x2b07c50
    uint32 GetSubTypeGoodyHutHash() const;
    // XP2 declaration 0x21fa300
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x2b07bd0
    bool IsTrader() const;
    // XP2 declaration 0x2235b60
    void SetIsTrader(bool trader);
    // XP2 declaration 0x2b07b70
    int32 GetTurn() const;
    // XP2 declaration 0x2235b70
    void SetTurn(int32 turn);
    // XP2 declaration 0x2b07b90
    bool IsUpgradeUnit() const;
    // XP2 declaration 0x2235b80
    void SetIsUpgradeUnit(bool upgradeUnit);
    // XP2 declaration 0x2b07a70
    int32 GetWeight() const;
    // XP2 declaration 0x2235b90
    void SetWeight(int32 weight);
    // XP2 declaration 0x231c200
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GoodyHutSubType; }

namespace GameCore::Definition {

class GoodyHutSubTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fa340
    static GameCore::Definition::GoodyHutSubType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa540
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa550
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
