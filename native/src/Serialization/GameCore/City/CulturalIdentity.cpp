#include "GameCore/City/CulturalIdentity.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/City/PlayerIdentityPresence.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 14;

// Linux XP2 RVA 0x2872120
OStream& operator<<(OStream& stream, const GameCore::City::PlayerIdentityPresence& value) {
    stream << CurrentVersion;
    stream << value.ePlayer;
    stream << value.xIdentityTotal;
    stream << value.bRejectedCity;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2872220
OStream& operator<<(OStream& stream, const GameCore::City::CulturalIdentity& value) {
    stream << CurrentVersion;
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
