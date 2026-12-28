#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/CulturalIdentity.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_CulturalIdentity = 10;

// Linux XP2 RVA 0x2a6b4b0
OStream& operator<<(OStream& stream, const GameCore::Player::CulturalIdentity& value) {
    stream << CurrentVersion_Player_CulturalIdentity;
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

// Linux XP2 RVA 0x2a6b5b0
IStream& operator>>(IStream& stream, GameCore::Player::CulturalIdentity& value) {
    int version;
    stream >> version;
    stream >> value.m_iExtraCapitalPressureRadius;
    ReadVersioned(stream, value.m_xIdentityPerTurnForDomesticTradeRouteOrigin.edit(), version, 2, 0);
    ReadVersioned(stream, value.m_iMartialLawModifier, version, 3, 0);
    ReadVersioned(stream, value.m_iPostCombatForeignLoyalty, version, 4, 0);
    ReadVersioned(stream, value.m_iPostCombatLocalLoyalty, version, 4, 0);
    ReadVersioned(stream, value.m_iAdditionalGoldenAgePostCombatLoyalty, version, 10, 0);
    ReadVersioned(stream, value.m_iPostPillageForeignLoyalty, version, 5, 0);
    ReadVersioned(stream, value.m_iPostPillageLocalLoyalty, version, 5, 0);
    ReadVersioned(stream, value.m_iGetSkipFreeCityStep, version, 6, 0);
    ReadVersioned(stream, value.m_xForeignIdentityPerTurnFromNearbyGreatWorks, version, 7, 0);
    ReadVersioned(stream, value.m_xDomesticIdentityPerTurnFromNearbyGreatWorks, version, 7, 0);
    ReadVersioned(stream, value.m_xForeignIdentityPerTurnFromNearbyWonders, version, 9, 0);
    ReadVersioned(stream, value.m_xDomesticIdentityPerTurnFromNearbyWonders, version, 9, 0);
    ReadVersioned(stream, value.m_iAlwaysLoyalCoastalHomeContinentCount, version, 8, 0);
    return stream;
}

} // namespace Serialization
