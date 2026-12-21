#include "String/BasicT.inl"
#include "GameCore/Definition/LeaderTrait.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x223e0a0
void GameCore::Definition::LeaderTrait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22e32a0
void GameCore::Definition::LeaderTrait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22016b0
void LeaderTrait::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
    } else {
        m_LeaderType.Empty();
    }
}

// Linux XP2 RVA 0x22016d0
void LeaderTrait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}

// Linux XP2 RVA 0x231cd50
void LeaderTrait::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x223e040
LeaderTrait::LeaderTrait() = default;

// Linux XP2 RVA 0x227dc30
// Linux XP2 RVA 0x227dc60
LeaderTrait::~LeaderTrait() = default;

} // namespace GameCore::Definition
