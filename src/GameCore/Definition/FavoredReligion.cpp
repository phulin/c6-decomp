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

// XP2 pending 0x231bef0
void FavoredReligion::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bef0: ret
    */
    xp2::unimplemented(0x231bef0);
}

} // namespace GameCore::Definition
