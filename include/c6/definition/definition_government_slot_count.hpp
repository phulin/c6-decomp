#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Government_SlotCount : public IProperties {
public:
    const GovernmentSlot* m_SlotReference{};

    // Linux XP2 RVA 0x21d5bb0
    [[nodiscard]] const GovernmentSlot* GetSlotReference() const { return m_SlotReference; }

    std::int32_t m_NumSlots{};

    // Linux XP2 RVA 0x21d5ba0
    [[nodiscard]] std::int32_t GetNumSlots() const { return m_NumSlots; }

#if 0 // XP2 scaffold
// GameCore::Definition::Government_SlotCount
    // XP2 declaration 0x2236570
    Government_SlotCount();
    // XP2 declaration 0x227c6a0
    // XP2 declaration 0x227c6d0
    virtual ~Government_SlotCount();  // virtual slot 0
    // No separate body
    Government_SlotCount(const GameCore::Definition::Government_SlotCount &);
    // No separate body
    Government_SlotCount(GameCore::Definition::Government_SlotCount &&);
    // No separate body
    GameCore::Definition::Government_SlotCount & operator=(const GameCore::Definition::Government_SlotCount &);
    // No separate body
    GameCore::Definition::Government_SlotCount & operator=(GameCore::Definition::Government_SlotCount &&);
    // XP2 declaration 0x2294a60
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22365d0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d1cc0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGovernmentSlotType() const;
    // XP2 declaration 0x21fb180
    void SetGovernmentSlotType(const char * governmentSlotType);
    // No separate body
    const char * GetGovernmentType() const;
    // No separate body
    uint32 GetGovernmentTypeHash() const;
    // XP2 declaration 0x21fb1a0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x22365e0
    void SetNumSlots(int32 numSlots);
    // No separate body
    const GameCore::Definition::Government * GetGovernmentReference() const;
    // XP2 declaration 0x2294e60
    void SetGovernmentReference(const GameCore::Definition::Government * governmentReference);
    // XP2 declaration 0x2294ef0
    void SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference);
    // XP2 declaration 0x231c340
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_GovernmentTypeHash;  // offset 0x18
    String::Basic m_GovernmentSlotType;  // offset 0x20
    String::Basic m_GovernmentType;  // offset 0x28
    const GameCore::Definition::Government * m_GovernmentReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Government_SlotCountCollectionBuilder
namespace GameCore::Definition {
class Government_SlotCountCollectionBuilder {
public:
    // XP2 declaration 0x21fb1e0
    static GameCore::Definition::Government_SlotCount * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb2a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb2b0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Government_SlotCountGovernmentReferencePropertyBuilder
namespace GameCore::Definition {
class Government_SlotCountGovernmentReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Government_SlotCountGovernmentReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294e20
    static const char * GetPropertySql();
    // XP2 declaration 0x2294e50
    static void AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::Government * governmentReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder
namespace GameCore::Definition {
class Government_SlotCountSlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2294ed0
    static void AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::GovernmentSlot * slotReference);
};
}
#endif // XP2 scaffold
