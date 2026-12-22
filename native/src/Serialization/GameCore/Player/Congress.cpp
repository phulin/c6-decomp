#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Congress.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Player/ResolutionEffectRefund.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 12;

// Linux XP2 RVA 0x2a653e0
OStream& operator<<(OStream& stream, const GameCore::Player::ResolutionEffectRefund& value) {
    stream << CurrentVersion;
    stream << value.eResolution;
    stream << value.iWhichEffect;
    stream << value.iRefundPercent;
    return stream;
}

// Linux XP2 RVA 0x2a65430
IStream& operator>>(IStream& stream, GameCore::Player::ResolutionEffectRefund& value) {
    int version;
    stream >> version;
    stream >> value.eResolution;
    stream >> value.iWhichEffect;
    stream >> value.iRefundPercent;
    return stream;
}

// Linux XP2 RVA 0x2a65480
OStream& operator<<(OStream& stream, const GameCore::Player::Congress& value) {
    stream << CurrentVersion;
    stream << value.m_iPlayerFavor;
    stream << value.m_iLifetimeFavor;
    stream << value.m_iPlayerFavorEnteringCongress;
    stream << value.m_iExtraFavorPerTurn;
    stream << value.m_iSuzerainFavorMultiplier;
    stream << value.m_iAllianceFavorMultiplier;
    WriteIndexHashArray(stream, &value.m_aiSuzerainFavorByType.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    WriteIndexHashArray(stream, &value.m_aiInfluenceTokenFavorByType.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    WriteIndexHashArray(stream, &value.m_aiTradeRouteFavorByType.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    stream << value.m_iFavorFromGovernmentSlots;
    WriteIndexHashArray(stream, &value.m_aiTradeRouteByTypeModifier.get().front(),
                        GameCore::Definitions::GetMinorCivBonusDefinitions());
    stream << value.m_iEmergencyTargetFavorModifier;
    stream << value.m_iEmergencyMemberFavorModifier;
    stream << value.m_iGreatPersonFavorModifier;
    stream << value.m_iBidCostModifier;
    stream << value.m_vResolutionEffectRefunds;
    stream << value.m_bWantsCongresstoMeet;
    stream << value.m_iDiploVPLastTurn;
    return stream;
}

} // namespace Serialization
