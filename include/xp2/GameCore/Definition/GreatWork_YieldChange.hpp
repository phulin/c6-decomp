#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GreatWork_YieldChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fe280
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x21fe2a0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2239640
    GreatWork_YieldChange();
    // XP2 declaration 0x22396a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22396b0
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227d090
    // XP2 declaration 0x227d0c0
    virtual ~GreatWork_YieldChange();
    // XP2 declaration 0x22965a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2296a30
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22da3b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c850
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_YieldChange;  // 0x18
    String::Basic m_GreatWorkType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    const GameCore::Definition::Yield * m_YieldReference;  // 0x30
};

} // namespace xp2::GameCore::Definition
