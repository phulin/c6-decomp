#include "GameCore/Player/CulturalIdentity.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x2a6b4b0
OStream& operator<<(OStream& stream, const GameCore::Player::CulturalIdentity& value) {
    stream << CurrentVersion;
    stream << value.m_iExtraCapitalPressureRadius;
    stream << value.m_xIdentityPerTurnForDomesticTradeRouteOrigin;
    stream << value.m_iMartialLawModifier;
    stream << value.m_iPostCombatForeignLoyalty;
    stream << value.m_iPostCombatLocalLoyalty;
    stream << value.m_iAdditionalGoldenAgePostCombatLoyalty;
    stream << value.m_iPostPillageForeignLoyalty;
    stream << value.m_iPostPillageLocalLoyalty;
    stream << value.m_iGetSkipFreeCityStep;
    stream << value.m_xForeignIdentityPerTurnFromNearbyGreatWorks;
    stream << value.m_xDomesticIdentityPerTurnFromNearbyGreatWorks;
    stream << value.m_xForeignIdentityPerTurnFromNearbyWonders;
    stream << value.m_xDomesticIdentityPerTurnFromNearbyWonders;
    stream << value.m_iAlwaysLoyalCoastalHomeContinentCount;
    return stream;
}

} // namespace Serialization
