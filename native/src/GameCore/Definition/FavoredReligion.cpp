#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/FavoredReligion.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x22336f0
void GameCore::Definition::FavoredReligion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22ca8e0
void GameCore::Definition::FavoredReligion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8740
void FavoredReligion::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) m_CivilizationType = civilizationType;
    else m_CivilizationType.Clear();
}

// Linux XP2 RVA 0x21f87a0
void FavoredReligion::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}

// Linux XP2 RVA 0x21f8800
void FavoredReligion::SetReligionType(const char * religionType) {
    if (religionType) {
        m_ReligionType = religionType;
    } else {
        m_ReligionType.Empty();
    }
}

// Linux XP2 RVA 0x231bef0
void FavoredReligion::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2233670
FavoredReligion::FavoredReligion() = default;

// Linux XP2 RVA 0x227bc40
// Linux XP2 RVA 0x227bc80
FavoredReligion::~FavoredReligion() = default;

} // namespace GameCore::Definition
