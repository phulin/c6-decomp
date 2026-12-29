#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/City/Religion.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_Religion = 5;

// Linux XP2 RVA 0x28c2810
OStream& operator<<(OStream& stream, const GameCore::City::ReligionInCity& value) {
    stream << CurrentVersion_City_Religion;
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
    stream << CurrentVersion_City_Religion;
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

namespace Serialization {

// Linux XP2 RVA 0x28c29b0
IStream& operator>>(IStream& stream, GameCore::City::Religion& value) {
    int version;
    stream >> version;
    stream >> value.m_eMajorityReligion;
    stream >> value.m_ReligionStatus;
    ReadVersioned(stream, value.m_eNextReligion, version, 2, static_cast<GameCore::ReligionTypes>(-1));
    ReadVersioned(stream, value.m_iTurnsToNextReligion, version, 2, 0);
    ReadVersioned(stream, value.m_iPressureModifier, version, 3, 0);
    ReadVersioned(stream, value.m_iReligiousCombatBonus, version, 3, 0);
    ReadVersioned(stream, value.m_iExtraReligiousHeal, version, 3, 0);
    ReadVersioned(stream, value.m_bReligionIgnorePressure, version, 3, false);
    ReadVersioned(stream, value.m_bReligionIgnoreCombat, version, 3, false);
    ReadVersioned(stream, value.m_iNumExtraPromotions, version, 3, 0);
    ReadVersioned(stream, value.m_ePreviousRealReligion, version, 5, static_cast<GameCore::ReligionTypes>(-1));
    return stream;
}

} // namespace Serialization
