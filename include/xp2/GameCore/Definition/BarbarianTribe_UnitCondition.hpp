#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribe_UnitCondition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21eacd0
    void SetReplacesUnitType(const char * replacesUnitType);
    // XP2 declaration 0x21ead50
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x21ead90
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2222cf0
    BarbarianTribe_UnitCondition();
    // XP2 declaration 0x2222d70
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2222d80
    void SetMaxPerTribe(int32_t maxPerTribe);
    // XP2 declaration 0x2278ad0
    // XP2 declaration 0x2278b10
    virtual ~BarbarianTribe_UnitCondition();
    // XP2 declaration 0x22ad730
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ade0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x263d530
    uint32_t GetTribeTypeHash() const;
    // XP2 declaration 0x263d540
    uint32_t GetUnitTypeHash() const;
    // XP2 declaration 0x263d550
    const char * GetReplacesUnitType() const;
    // XP2 declaration 0x263d580
    uint32_t GetReplacesUnitTypeHash() const;
    // XP2 declaration 0x263d610
    int32_t GetMaxPerTribe() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TribeTypeHash;  // 0x18
    uint32_t m_UnitTypeHash;  // 0x1c
    uint32_t m_ReplacesUnitTypeHash;  // 0x20
    int32_t m_MaxPerTribe;  // 0x24
    String::Basic m_TribeType;  // 0x28
    String::Basic m_UnitType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ReplacesUnitType;  // 0x38
};

} // namespace xp2::GameCore::Definition
