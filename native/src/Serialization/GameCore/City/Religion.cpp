#include "GameCore/City/Religion.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/City/ReligionInCity.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 5;

// Linux XP2 RVA 0x28c2810
OStream& operator<<(OStream& stream, const GameCore::City::ReligionInCity& value) {
    stream << CurrentVersion;
    stream << value.m_eReligion;
    stream << value.m_iFollowers;
    stream << value.m_xPressure;
    stream << value.m_bInitiationBonusPaid;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x28c28e0
OStream& operator<<(OStream& stream, const GameCore::City::Religion& value) {
    stream << CurrentVersion;
    stream << value.m_eMajorityReligion;
    stream << value.m_ReligionStatus;
    stream << value.m_eNextReligion;
    stream << value.m_iTurnsToNextReligion;
    stream << value.m_iPressureModifier;
    stream << value.m_iReligiousCombatBonus;
    stream << value.m_iExtraReligiousHeal;
    stream << value.m_bReligionIgnorePressure;
    stream << value.m_bReligionIgnoreCombat;
    stream << value.m_iNumExtraPromotions;
    stream << value.m_ePreviousRealReligion;
    return stream;
}

} // namespace Serialization
