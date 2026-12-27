#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class BarbarianTribe_UnitCondition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TribeTypeHash;
    uint32 m_UnitTypeHash;
    uint32 m_ReplacesUnitTypeHash;
    int32 m_MaxPerTribe;
    ::String::Basic m_TribeType;
    ::String::Basic m_UnitType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ReplacesUnitType;
public:
    // XP2 declaration 0x2222cf0
    BarbarianTribe_UnitCondition() = default;
    // XP2 declaration 0x2278ad0
    // XP2 declaration 0x2278b10
    virtual ~BarbarianTribe_UnitCondition();
    BarbarianTribe_UnitCondition(const GameCore::Definition::BarbarianTribe_UnitCondition &);
    BarbarianTribe_UnitCondition(GameCore::Definition::BarbarianTribe_UnitCondition &&);
    GameCore::Definition::BarbarianTribe_UnitCondition & operator=(const GameCore::Definition::BarbarianTribe_UnitCondition &);
    GameCore::Definition::BarbarianTribe_UnitCondition & operator=(GameCore::Definition::BarbarianTribe_UnitCondition &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222d70
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ad730
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x263d610
    int32 GetMaxPerTribe() const;
    // XP2 declaration 0x2222d80
    void SetMaxPerTribe(int32 maxPerTribe);
    // XP2 declaration 0x263d550
    const char * GetReplacesUnitType() const;
    // XP2 declaration 0x263d580
    uint32 GetReplacesUnitTypeHash() const;
    // XP2 declaration 0x21eacd0
    void SetReplacesUnitType(const char * replacesUnitType);
    const char * GetTribeType() const;
    // XP2 declaration 0x263d530
    uint32 GetTribeTypeHash() const;
    // XP2 declaration 0x21ead50
    void SetTribeType(const char * tribeType);
    const char * GetUnitType() const;
    // XP2 declaration 0x263d540
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x21ead90
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231ade0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
