#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GovernmentBonusName : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernmentBonusTypeHash{};

    // Linux XP2 RVA 0x295c9c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22d2d30
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernmentBonusTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentBonusName
    // XP2 declaration 0x2236300
    GovernmentBonusName();
    // XP2 declaration 0x227c5b0
    // XP2 declaration 0x227c5e0
    virtual ~GovernmentBonusName();  // virtual slot 0
    // No separate body
    GovernmentBonusName(const GameCore::Definition::GovernmentBonusName &);
    // No separate body
    GovernmentBonusName(GameCore::Definition::GovernmentBonusName &&);
    // No separate body
    GameCore::Definition::GovernmentBonusName & operator=(const GameCore::Definition::GovernmentBonusName &);
    // No separate body
    GameCore::Definition::GovernmentBonusName & operator=(GameCore::Definition::GovernmentBonusName &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236340
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22d2800
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231c400
    const char * GetTypeName() const;
    // No separate body
    const char * GetGovernmentBonusType() const;
    // No separate body
    uint32 GetGovernmentBonusTypeHash() const;
    // XP2 declaration 0x21fae50
    void SetGovernmentBonusType(const char * governmentBonusType);
    // XP2 declaration 0x231c3d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_GovernmentBonusType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GovernmentBonusNameCollectionBuilder
namespace GameCore::Definition {
class GovernmentBonusNameCollectionBuilder {
public:
    // XP2 declaration 0x21fae90
    static GameCore::Definition::GovernmentBonusName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21faf10
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21faf20
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
