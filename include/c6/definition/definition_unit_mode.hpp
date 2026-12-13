#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Unit_MODE : public IProperties {
public:
    std::uint32_t m_UnitTypeHash{};
    std::int32_t m_ActionCharges{};

    // Linux XP2 RVA 0x21d64a0
    [[nodiscard]] std::int32_t GetActionCharges() const { return m_ActionCharges; }
    // Linux XP2 RVA 0x21d7440
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_MODE
    // XP2 declaration 0x2277230
    Unit_MODE();
    // XP2 declaration 0x2281ae0
    // XP2 declaration 0x2281b10
    virtual ~Unit_MODE();  // virtual slot 0
    // No separate body
    Unit_MODE(const GameCore::Definition::Unit_MODE &);
    // No separate body
    Unit_MODE(GameCore::Definition::Unit_MODE &&);
    // No separate body
    GameCore::Definition::Unit_MODE & operator=(const GameCore::Definition::Unit_MODE &);
    // No separate body
    GameCore::Definition::Unit_MODE & operator=(GameCore::Definition::Unit_MODE &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277270
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23101f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231ed50
    const char * GetTypeName() const;
    // XP2 declaration 0x2277280
    void SetActionCharges(int32 actionCharges);
    // No separate body
    const char * GetUnitType() const;
    // No separate body
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x221e490
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231ed20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_UnitType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Unit_MODECollectionBuilder
namespace GameCore::Definition {
class Unit_MODECollectionBuilder {
public:
    // XP2 declaration 0x221e4d0
    static GameCore::Definition::Unit_MODE * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e580
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
