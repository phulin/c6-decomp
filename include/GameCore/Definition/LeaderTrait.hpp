#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class LeaderTrait : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x223e0a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e32a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x22016b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x22016d0
    void SetTraitType(const char * traitType);
    LeaderTrait();
    virtual ~LeaderTrait();
    // XP2 declaration 0x231cd50
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_LeaderType;  // 0x18
    std::string m_TraitType;  // 0x20
};

} // namespace GameCore::Definition
