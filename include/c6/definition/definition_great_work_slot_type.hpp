#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GreatWorkSlotType : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkSlotTypeHash{};

    // Linux XP2 RVA 0x205ae00
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22db710
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkSlotTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkSlotType
    // XP2 declaration 0x2239280
    GreatWorkSlotType();
    // XP2 declaration 0x227cf40
    // XP2 declaration 0x227cf70
    virtual ~GreatWorkSlotType();  // virtual slot 0
    // No separate body
    GreatWorkSlotType(const GameCore::Definition::GreatWorkSlotType &);
    // No separate body
    GreatWorkSlotType(GameCore::Definition::GreatWorkSlotType &&);
    // No separate body
    GameCore::Definition::GreatWorkSlotType & operator=(const GameCore::Definition::GreatWorkSlotType &);
    // No separate body
    GameCore::Definition::GreatWorkSlotType & operator=(GameCore::Definition::GreatWorkSlotType &&);
    // XP2 declaration 0x22969d0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22392c0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22db1e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231c910
    const char * GetTypeName() const;
    // No separate body
    const char * GetGreatWorkSlotType() const;
    // No separate body
    uint32 GetGreatWorkSlotTypeHash() const;
    // XP2 declaration 0x21fdc40
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x231c8e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_GreatWorkSlotType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWorkSlotTypeCollectionBuilder
namespace GameCore::Definition {
class GreatWorkSlotTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fdc80
    static GameCore::Definition::GreatWorkSlotType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fdd00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fdd10
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
