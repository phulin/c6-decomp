#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GreatWork_ValidSubType : public IProperties {
public:
    std::uint32_t m_GreatWorkObjectTypeHash{};
    std::uint32_t m_GreatWorkSlotTypeHash{};

    // Linux XP2 RVA 0x297abe0
    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const { return m_GreatWorkObjectTypeHash; }
    // Linux XP2 RVA 0x297abd0
    [[nodiscard]] std::uint32_t GetGreatWorkSlotTypeHash() const { return m_GreatWorkSlotTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_ValidSubType
    // XP2 declaration 0x22393d0
    GreatWork_ValidSubType();
    // XP2 declaration 0x227d040
    // XP2 declaration 0x227d070
    virtual ~GreatWork_ValidSubType();  // virtual slot 0
    // No separate body
    GreatWork_ValidSubType(const GameCore::Definition::GreatWork_ValidSubType &);
    // No separate body
    GreatWork_ValidSubType(GameCore::Definition::GreatWork_ValidSubType &&);
    // No separate body
    GameCore::Definition::GreatWork_ValidSubType & operator=(const GameCore::Definition::GreatWork_ValidSubType &);
    // No separate body
    GameCore::Definition::GreatWork_ValidSubType & operator=(GameCore::Definition::GreatWork_ValidSubType &&);
    // XP2 declaration 0x2296930
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239430
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22da0b0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGreatWorkObjectType() const;
    // XP2 declaration 0x21fe120
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // No separate body
    const char * GetGreatWorkSlotType() const;
    // XP2 declaration 0x21fe160
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x205ae10
    const GameCore::Definition::GreatWorkObjectType * GetObjectReference() const;
    // XP2 declaration 0x2296950
    void SetObjectReference(const GameCore::Definition::GreatWorkObjectType * objectReference);
    // XP2 declaration 0x205adf0
    const GameCore::Definition::GreatWorkSlotType * GetSlotReference() const;
    // XP2 declaration 0x22969e0
    void SetSlotReference(const GameCore::Definition::GreatWorkSlotType * slotReference);
    // XP2 declaration 0x231c840
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GreatWorkObjectType;  // offset 0x20
    String::Basic m_GreatWorkSlotType;  // offset 0x28
    const GameCore::Definition::GreatWorkObjectType * m_ObjectReference;  // offset 0x30
    const GameCore::Definition::GreatWorkSlotType * m_SlotReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_ValidSubTypeCollectionBuilder
namespace GameCore::Definition {
class GreatWork_ValidSubTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fe1a0
    static GameCore::Definition::GreatWork_ValidSubType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe240
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe250
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder
namespace GameCore::Definition {
class GreatWork_ValidSubTypeObjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296900
    static const char * GetPropertySql();
    // XP2 declaration 0x2296940
    static void AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkObjectType * objectReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder
namespace GameCore::Definition {
class GreatWork_ValidSubTypeSlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296960
    static const char * GetPropertySql();
    // XP2 declaration 0x22969c0
    static void AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkSlotType * slotReference);
};
}
#endif // XP2 scaffold
