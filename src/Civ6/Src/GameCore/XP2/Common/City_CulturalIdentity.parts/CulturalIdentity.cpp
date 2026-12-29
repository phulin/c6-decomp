#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/City/CulturalIdentity.cpp.h"
#include <climits>

namespace Serialization {

static const int CurrentVersion_City_CulturalIdentity = 14;

// Linux XP2 RVA 0x2872120
OStream& operator<<(OStream& stream, const GameCore::City::PlayerIdentityPresence& value) {
    stream << CurrentVersion_City_CulturalIdentity;
    stream << value.ePlayer;
    stream << value.xIdentityTotal;
    stream << value.bRejectedCity;
    return stream;
}

// Linux XP2 RVA 0x2872170
IStream& operator>>(IStream& stream, GameCore::City::PlayerIdentityPresence& value) {
    int version;
    stream >> version;
    stream >> value.ePlayer;
    if (version < 6) {
        int oldIdentity;
        GameCore::FixedPoint oldPressure;
        stream >> oldIdentity;
        stream >> oldPressure;
        value.xIdentityTotal = oldIdentity * 20;
    } else {
        stream >> value.xIdentityTotal;
    }
    ReadVersioned(stream, value.bRejectedCity, version, 14, false);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2872220
OStream& operator<<(OStream& stream, const GameCore::City::CulturalIdentity& value) {
    stream << CurrentVersion_City_CulturalIdentity;
    stream << value.m_xLoyalty;
    stream << value.m_xLastLoyaltyChange;
    stream << value.m_aIdentitiesPresent;
    stream << value.m_eConversionOutcome;
    stream << value.m_iTurnsToConversion;
    stream << value.m_eTransferTo;
    stream << value.m_xIdentityPressureFromAges;
    stream << value.m_xIdentityPressureFromGovernorOnDomestic;
    stream << value.m_xIdentityPressureFromGovernorOnForeign;
    stream << value.m_xIdentityPressureFromModifiers;
    stream << value.m_iTurnLastNotifiedLosingCulturalIdentity;
    stream << value.m_eMartialLawTarget;
    stream << value.m_iAlwaysLoyalFlagCount;
    stream << value.m_xIdentityPerTurnFromModifiers;
    stream << value.m_eLoyaltyLevel;
    stream << value.m_xExtraIdentityPerTurnPerCitizen;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2872340
IStream& operator>>(IStream& stream, GameCore::City::CulturalIdentity& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.m_xLoyalty, version, 6, 100);
    ReadVersioned(stream, value.m_xLastLoyaltyChange, version, 11, 0);
    stream >> value.m_aIdentitiesPresent;
    ReadVersioned(stream, value.m_eConversionOutcome, version, 2, static_cast<GameCore::IdentityConversionOutcome>(0));
    ReadVersioned(stream, value.m_iTurnsToConversion, version, 2, -1);
    ReadVersioned(stream, value.m_eTransferTo, version, 5, static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.m_xIdentityPressureFromAges, version, 3, 0);
    ReadVersioned(stream, value.m_xIdentityPressureFromGovernorOnDomestic, version, 9, 0);
    ReadVersioned(stream, value.m_xIdentityPressureFromGovernorOnForeign, version, 9, 0);
    ReadVersioned(stream, value.m_xIdentityPressureFromModifiers, version, 6, 0);
    ReadVersioned(stream, value.m_iTurnLastNotifiedLosingCulturalIdentity, version, 4, INT_MIN);
    ReadVersioned(stream, value.m_eMartialLawTarget, version, 7, static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.m_iAlwaysLoyalFlagCount, version, 8, 0);
    ReadVersioned(stream, value.m_xIdentityPerTurnFromModifiers, version, 10, 0);
    ReadVersioned(stream, value.m_eLoyaltyLevel, version, 12, static_cast<GameCore::LoyaltyLevels>(-1));
    ReadVersioned(stream, value.m_xExtraIdentityPerTurnPerCitizen, version, 13, 0);
    return stream;
}

} // namespace Serialization
