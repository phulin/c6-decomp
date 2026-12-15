#include "GameCore/Definition/FavoredReligion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8740
void FavoredReligion::SetCivilizationType(const char* civilizationType) {
    if (civilizationType) m_CivilizationType = civilizationType;
    else m_CivilizationType.reset();
}

// Linux XP2 RVA 0x21f87a0
void FavoredReligion::SetLeaderType(const char* leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.reset();
}

// Linux XP2 RVA 0x21f8800
void FavoredReligion::SetReligionType(const char* religionType) {
    m_ReligionType = religionType ? religionType : "";
}

// Linux XP2 RVA 0x2233670
FavoredReligion::FavoredReligion() = default;

// Linux XP2 RVA 0x227bc40
// Linux XP2 RVA 0x227bc80
FavoredReligion::~FavoredReligion() = default;

// Linux XP2 RVA 0x231bef0
void FavoredReligion::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22336f0
    void FavoredReligion::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ca8e0
    void FavoredReligion::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
