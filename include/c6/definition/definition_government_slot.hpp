#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GovernmentSlot : public IProperties {
public:
    std::string m_GovernmentSlotType{};
    bool m_AllowsAnyPolicy{};

    // Linux XP2 RVA 0x20e2de0
    [[nodiscard]] const char* GetTypeName() const { return m_GovernmentSlotType.c_str(); }
    // Linux XP2 RVA 0x203b490
    [[nodiscard]] bool IsAllowsAnyPolicy() const { return m_AllowsAnyPolicy; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernmentSlotTypeHash{};

    // Linux XP2 RVA 0x2036810
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x203c3e0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernmentSlotTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentSlot
    // XP2 declaration 0x2236350
    GovernmentSlot();
    // XP2 declaration 0x227c600
    // XP2 declaration 0x227c630
    virtual ~GovernmentSlot();  // virtual slot 0
    // No separate body
    GovernmentSlot(const GameCore::Definition::GovernmentSlot &);
    // No separate body
    GovernmentSlot(GameCore::Definition::GovernmentSlot &&);
    // No separate body
    GameCore::Definition::GovernmentSlot & operator=(const GameCore::Definition::GovernmentSlot &);
    // No separate body
    GameCore::Definition::GovernmentSlot & operator=(GameCore::Definition::GovernmentSlot &&);
    // XP2 declaration 0x2294ee0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22363b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22d3030
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22363c0
    void SetIsAllowsAnyPolicy(bool allowsAnyPolicy);
    // No separate body
    const char * GetGovernmentSlotType() const;
    // No separate body
    uint32 GetGovernmentSlotTypeHash() const;
    // XP2 declaration 0x21faf30
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x29c6000
    const char * GetName() const;
    // XP2 declaration 0x21faf70
    void SetName(const char * name);
    // XP2 declaration 0x231c430
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_Name;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentSlotCollectionBuilder
namespace GameCore::Definition {
class GovernmentSlotCollectionBuilder {
public:
    // XP2 declaration 0x21faf90
    static GameCore::Definition::GovernmentSlot * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb060
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
