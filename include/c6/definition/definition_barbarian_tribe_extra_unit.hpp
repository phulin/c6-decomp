#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class BarbarianTribe_ExtraUnit : public IProperties {
public:
    std::string m_UnitType{};

    // Linux XP2 RVA 0x28298d0
    [[nodiscard]] const char* GetUnitType() const { return m_UnitType.c_str(); }

    std::uint32_t m_TribeTypeHash{};
    std::int32_t m_Number{};

    // Linux XP2 RVA 0x28298e0
    [[nodiscard]] std::int32_t GetNumber() const { return m_Number; }
    // Linux XP2 RVA 0x28298b0
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const { return m_TribeTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_ExtraUnit
    // XP2 declaration 0x2222910
    BarbarianTribe_ExtraUnit();
    // XP2 declaration 0x22789c0
    // XP2 declaration 0x22789f0
    virtual ~BarbarianTribe_ExtraUnit();  // virtual slot 0
    // No separate body
    BarbarianTribe_ExtraUnit(const GameCore::Definition::BarbarianTribe_ExtraUnit &);
    // No separate body
    BarbarianTribe_ExtraUnit(GameCore::Definition::BarbarianTribe_ExtraUnit &&);
    // No separate body
    GameCore::Definition::BarbarianTribe_ExtraUnit & operator=(const GameCore::Definition::BarbarianTribe_ExtraUnit &);
    // No separate body
    GameCore::Definition::BarbarianTribe_ExtraUnit & operator=(GameCore::Definition::BarbarianTribe_ExtraUnit &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222970
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ac900
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2222980
    void SetNumber(int32 number);
    // No separate body
    const char * GetTribeType() const;
    // XP2 declaration 0x21ea630
    void SetTribeType(const char * tribeType);
    // No separate body
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x21ea670
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231ad60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_UnitTypeHash;  // offset 0x1c
    String::Basic m_TribeType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_ExtraUnitCollectionBuilder
namespace GameCore::Definition {
class BarbarianTribe_ExtraUnitCollectionBuilder {
public:
    // XP2 declaration 0x21ea6b0
    static GameCore::Definition::BarbarianTribe_ExtraUnit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ea770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ea780
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
