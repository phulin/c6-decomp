#include "GameCore/Definition/LeaderTrait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22016b0
void LeaderTrait::SetLeaderType(const char* leaderType) {
    m_LeaderType = leaderType ? leaderType : "";
}

// Linux XP2 RVA 0x22016d0
void LeaderTrait::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
}

// Linux XP2 RVA 0x223e040
LeaderTrait::LeaderTrait() = default;

// Linux XP2 RVA 0x227dc30
// Linux XP2 RVA 0x227dc60
LeaderTrait::~LeaderTrait() = default;

// Linux XP2 RVA 0x231cd50
void LeaderTrait::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x223e0a0
    void LeaderTrait::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e32a0
    void LeaderTrait::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
