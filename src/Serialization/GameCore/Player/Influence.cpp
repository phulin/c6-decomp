#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/Player/Influence.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Influence = 22;

// Linux XP2 RVA 0x2b1ed50
OStream& operator<<(OStream& stream, const GameCore::Player::Influence& value) {
    stream << CurrentVersion_Player_Influence;

    const GameCore::PlayerTypes player = value.m_pPlayer != nullptr
        ? value.GetPlayer().GetID() : static_cast<GameCore::PlayerTypes>(-1);
    EnumToStream<GameCore::PlayerTypes>(stream, player);

    stream << value.m_xPointsEarned;
    stream << value.m_xBasePointsPerTurn;
    stream << value.m_bNotEarningPoints;
    stream << value.m_iPointsThreshold;
    stream << value.m_iTokensPerThreshold;
    stream << value.m_iTokensToGive;
    stream << value.m_iDuplicateFirstTokens;
    stream << value.m_iTokensOnFirstToMeet;
    stream << value.m_iTokensOnTradeRouteStarted;
    stream << value.m_aiTokensReceived;
    stream << value.m_aiVirtualTokensReceived;
    stream << value.m_disallowTokensFrom;
    WriteIndexHashArray(stream, value.m_axYieldPerGivenToken.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_eSuzerain;
    stream << value.m_iSuzerainChangedCount;
    stream << value.m_iSuzerainUniqueBonusDisabledCount;
    stream << value.m_iLevyTurnCounter;
    WriteIndexHashArray(stream, value.m_axYieldModifierPerTributary.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerTributary.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_aiOpenBordersCount;
    stream << value.m_aiLevyDiscountPercent;
    stream << value.m_aiCopyLuxuriesCount;
    stream << value.m_aiCopyStrategicsCount;
    stream << value.m_iDuplicateTokensWhenRivalGovernment;
    stream << value.m_iDuplicateTokensWhenTradeRouteTo;
    stream << value.m_iDuplicateTokensWhenSameReligion;
    stream << value.m_iSuzerainVisibilityCounter;
    stream << value.m_iLevyDiscountPercent;
    stream << value.m_aiTokensReceivedModifier;
    stream << value.m_aiMaxTokensReceived;
    return stream;
}

// Linux XP2 RVA 0x2b1eff0
IStream& operator>>(IStream& stream, GameCore::Player::Influence& value) {
    int iVersion;
    stream >> iVersion;

    GameCore::PlayerTypes ePlayer = static_cast<GameCore::PlayerTypes>(-1);
    EnumFromStream<GameCore::PlayerTypes>(stream, ePlayer);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(ePlayer));

    if (iVersion >= 3) {
        stream >> value.m_xPointsEarned;
        stream >> value.m_xBasePointsPerTurn;
    } else {
        int i;
        stream >> i;
        value.m_xPointsEarned = FixedPointT<8>(i);
        stream >> i;
        value.m_xBasePointsPerTurn = FixedPointT<8>(i);
    }

    ReadVersioned(stream, value.m_bNotEarningPoints, iVersion, 15, false);
    stream >> value.m_iPointsThreshold;
    stream >> value.m_iTokensPerThreshold;
    stream >> value.m_iTokensToGive;
    stream >> value.m_iDuplicateFirstTokens;
    ReadVersioned(stream, value.m_iTokensOnFirstToMeet, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iTokensOnTradeRouteStarted, iVersion, 21, 0);
    stream >> value.m_aiTokensReceived;
    if (iVersion >= 16) stream >> value.m_aiVirtualTokensReceived;
    stream >> value.m_disallowTokensFrom;
    ReadIndexHashArray(stream, value.m_axYieldPerGivenToken.edit().begin(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadVersioned(stream, value.m_eSuzerain.edit(), iVersion, 2,
                  static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.m_iSuzerainChangedCount.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_iSuzerainUniqueBonusDisabledCount.edit(), iVersion, 17, 0);
    ReadVersioned(stream, value.m_iLevyTurnCounter.edit(), iVersion, 2, -1);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldModifierPerTributary.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 4, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerTributary.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 5, 0);
    if (iVersion >= 6) stream >> value.m_aiOpenBordersCount;
    ReadVersioned(stream, value.m_aiLevyDiscountPercent.edit(), iVersion, 18,
                  value.m_aiLevyDiscountPercent.get());
    ReadVersioned(stream, value.m_aiCopyLuxuriesCount.edit(), iVersion, 13,
                  value.m_aiCopyLuxuriesCount.get());
    ReadVersioned(stream, value.m_aiCopyStrategicsCount.edit(), iVersion, 19,
                  value.m_aiCopyStrategicsCount.get());
    ReadVersioned(stream, value.m_iDuplicateTokensWhenRivalGovernment.edit(), iVersion, 7, 0);
    ReadVersioned(stream, value.m_iDuplicateTokensWhenTradeRouteTo.edit(), iVersion, 22, 0);
    ReadVersioned(stream, value.m_iDuplicateTokensWhenSameReligion.edit(), iVersion, 10, 0);
    const int iVisCount = value.HasSuzerain();
    ReadVersioned(stream, value.m_iSuzerainVisibilityCounter.edit(), iVersion, 8, iVisCount);
    ReadVersioned(stream, value.m_iLevyDiscountPercent, iVersion, 9, 0);
    if (iVersion > 10) stream >> value.m_aiTokensReceivedModifier;
    auto* maxTokensReceived = &value.m_aiMaxTokensReceived;
    if (iVersion >= 14) {
        stream >> *maxTokensReceived;
    } else {
        *maxTokensReceived = value.m_aiTokensReceived.get();
    }
    return stream;
}

} // namespace Serialization
