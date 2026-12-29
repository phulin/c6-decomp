#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Player/Congress.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Congress = 12;

// Linux XP2 RVA 0x2a653e0
OStream& operator<<(OStream& stream, const GameCore::Player::ResolutionEffectRefund& value) {
    stream << CurrentVersion_Player_Congress;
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
    stream << CurrentVersion_Player_Congress;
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

// Linux XP2 RVA 0x2a65600
IStream& operator>>(IStream& stream, GameCore::Player::Congress& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlayerFavor;
    ReadVersioned(stream, value.m_iLifetimeFavor, version, 3, 0);
    ReadVersioned(stream, value.m_iPlayerFavorEnteringCongress, version, 7, 0);
    stream >> value.m_iExtraFavorPerTurn;
    stream >> value.m_iSuzerainFavorMultiplier;
    ReadVersioned(stream, value.m_iAllianceFavorMultiplier, version, 12, 0);

    value.m_aiSuzerainFavorByType.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiSuzerainFavorByType.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 4, 0);

    value.m_aiInfluenceTokenFavorByType.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiInfluenceTokenFavorByType.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 5, 0);

    value.m_aiTradeRouteFavorByType.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiTradeRouteFavorByType.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 5, 0);

    ReadVersioned(stream, value.m_iFavorFromGovernmentSlots, version, 9,
                  value.m_iFavorFromGovernmentSlots);

    value.m_aiTradeRouteByTypeModifier.edit().resize(
        GameCore::Definitions::GetMinorCivBonusDefinitions().GetCount());
    ReadIndexHashArrayVersioned(
        stream, &value.m_aiTradeRouteByTypeModifier.edit().front(),
        GameCore::Definitions::GetMinorCivBonusDefinitions(), version, 10, 0);

    stream >> value.m_iEmergencyTargetFavorModifier;
    stream >> value.m_iEmergencyMemberFavorModifier;
    ReadVersioned(stream, value.m_iGreatPersonFavorModifier, version, 8, 0);
    stream >> value.m_iBidCostModifier;
    ReadVersioned(stream, value.m_vResolutionEffectRefunds, version, 2,
                  value.m_vResolutionEffectRefunds);
    ReadVersioned(stream, value.m_bWantsCongresstoMeet, version, 6, false);
    ReadVersioned(stream, value.m_iDiploVPLastTurn, version, 11, 0);
    return stream;
}

} // namespace Serialization
