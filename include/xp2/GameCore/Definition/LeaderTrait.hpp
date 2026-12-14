#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class LeaderTrait : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22016b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x22016d0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x223e040
    LeaderTrait();
    // XP2 declaration 0x223e0a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227dc30
    // XP2 declaration 0x227dc60
    virtual ~LeaderTrait();
    // XP2 declaration 0x22e32a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cd50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_LeaderType;  // 0x18
    String::Basic m_TraitType;  // 0x20
};

} // namespace xp2::GameCore::Definition
