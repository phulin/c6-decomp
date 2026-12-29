#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/Trade.cpp.h"

namespace Serialization {

using TradeYields = GameCore::IndexList<FixedPointT<8>,
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>,
    &GameCore::Definitions::GetYieldDefinitions, void>;

static const int CurrentVersion_Player_Trade = 35;

// Linux XP2 RVA 0x2b92910
OStream& operator<<(OStream& stream, const GameCore::Player::Trade& value) {
    stream << CurrentVersion_Player_Trade;

    const GameCore::PlayerTypes player = value.m_pPlayer != nullptr
        ? value.GetPlayer().GetID() : static_cast<GameCore::PlayerTypes>(-1);
    EnumToStream<GameCore::PlayerTypes>(stream, player);

    stream << value.m_iOutgoingRouteCapacity;
    stream << value.m_iNotifiedOutgoingRouteCapacity;
    stream << value.m_iExtraRouteRange;
    stream << value.m_iImprovedRouteLevel;
    stream << value.m_iImmediateTradingPostCount;
    stream << value.m_iGainTilesEnRouteRadius;
    stream << value.m_iAnyonePlunderFavor;
    stream << value.m_iAnyoneTradeToFavor;
    stream << value.m_iExtraLandRangeRefuel;
    stream << value.m_iExtraWaterRangeRefuel;
    stream << value.m_iFreeTechBoostFirstTradingPostEachCiv;
    stream << value.m_iFreeCivicBoostFirstTradingPostEachCiv;
    stream << value.m_iTradeRouteCapacityIncreaseOnMeeting;
    stream << value.m_iForbidLandRouteDomestic;
    stream << value.m_iForbidLandRouteInternational;
    stream << value.m_vbCivReceivedCivicBoostFirstTradingPost;
    stream << value.m_vbCivReceivedTechBoostFirstTradingPost;

    WriteIndexHashArray(stream, value.m_axFlatYieldBonus.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForDomestic.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForCityState.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForInternational.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForIntercontinentalDomestic.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForIntercontinentalInternational.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForCulturalDominance.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldBonusForDistrictsCityState.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axOriginYieldForAllyRoute.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axDestinationYieldForAllyRoute.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axOriginYieldForSuzerainRoute.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axDestinationYieldForSuzerainRoute.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusToOthers.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());

    stream << value.m_iTechsCivicsPerYield;
    WriteIndexHashArray(stream,
                        value.m_axPerSpecialtyDistrictYieldBonusForDomestic.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldBonusPerTradingPostInForeignCity.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldBonusPerTradingPostInOwnCity.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldBonusPerPathTile.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldBonusPerFollower.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axInternationalYieldModifier.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axOriginYieldModifier.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axDestinationYieldModifier.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());

    for (const TradeYields& mYieldType : value.m_axFlatYieldBonusPerPlayer.get())
        stream << mYieldType;
    WriteIndexHashArray(stream,
                        value.m_axFlatOriginYieldPerImprovementAtDestination.get().begin(),
                        GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexHashArray(stream,
                        value.m_axFlatDestinationYieldPerImprovementAtDestination.get().begin(),
                        GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexHashArray(stream,
                        value.m_axFlatInternationalYieldPerImprovementAtOrigin.get().begin(),
                        GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexHashArray(stream,
                        value.m_axPerSpecialtyDistrictYieldBonusForInternational.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatOriginYieldPerTerrainForDomestic.get().begin(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatDestinationYieldPerTerrainForDomestic.get().begin(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatOriginYieldPerTerrainForInternational.get().begin(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatDestinationYieldPerTerrainForInternational.get().begin(),
                        GameCore::Definitions::GetTerrainDefinitions());
    stream << value.m_iInternationalMajorsTradeDisabledCount;
    stream << value.m_iInternationalMinorsTradeDisabledCount;
    stream << value.m_iDomesticTradeDisabledCount;
    return stream;
}

// Linux XP2 RVA 0x2b92f00
IStream& operator>>(IStream& stream, GameCore::Player::Trade& value) {
    int iVersion;
    stream >> iVersion;

    GameCore::PlayerTypes player = static_cast<GameCore::PlayerTypes>(-1);
    EnumFromStream<GameCore::PlayerTypes>(stream, player);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(player));

    stream >> value.m_iOutgoingRouteCapacity;
    ReadVersioned(stream, value.m_iNotifiedOutgoingRouteCapacity.edit(), iVersion, 9,
                  value.m_iOutgoingRouteCapacity.get());
    ReadVersioned(stream, value.m_iExtraRouteRange.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_iImprovedRouteLevel.edit(), iVersion, 10, 0);
    ReadVersioned(stream, value.m_iImmediateTradingPostCount.edit(), iVersion, 14, 0);
    ReadVersioned(stream, value.m_iGainTilesEnRouteRadius.edit(), iVersion, 15, 0);
    ReadVersioned(stream, value.m_iAnyonePlunderFavor.edit(), iVersion, 21, 0);
    ReadVersioned(stream, value.m_iAnyoneTradeToFavor.edit(), iVersion, 22, 0);
    ReadVersioned(stream, value.m_iExtraLandRangeRefuel.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_iExtraWaterRangeRefuel.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_iFreeTechBoostFirstTradingPostEachCiv.edit(), iVersion, 24, 0);
    ReadVersioned(stream, value.m_iFreeCivicBoostFirstTradingPostEachCiv.edit(), iVersion, 29, 0);
    ReadVersioned(stream, value.m_iTradeRouteCapacityIncreaseOnMeeting.edit(), iVersion, 28, 0);
    ReadVersioned(stream, value.m_iForbidLandRouteDomestic.edit(), iVersion, 26, 0);
    ReadVersioned(stream, value.m_iForbidLandRouteInternational.edit(), iVersion, 26, 0);
    ReadVersioned(stream, value.m_vbCivReceivedCivicBoostFirstTradingPost.edit(), iVersion, 35,
                  value.m_vbCivReceivedCivicBoostFirstTradingPost.get());
    ReadVersioned(stream, value.m_vbCivReceivedTechBoostFirstTradingPost.edit(), iVersion, 35,
                  value.m_vbCivReceivedTechBoostFirstTradingPost.get());

    ReadIndexHashArray(stream, value.m_axFlatYieldBonus.edit().begin(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArray(stream, value.m_axFlatYieldBonusForDomestic.edit().begin(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusForCityState.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 30, 0);
    ReadIndexHashArray(stream, value.m_axFlatYieldBonusForInternational.edit().begin(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatYieldBonusForIntercontinentalDomestic.edit().begin(),
        GameCore::Definitions::GetYieldDefinitions(), iVersion, 5, 0);
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatYieldBonusForIntercontinentalInternational.edit().begin(),
        GameCore::Definitions::GetYieldDefinitions(), iVersion, 5, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusForCulturalDominance.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 34, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldBonusForDistrictsCityState.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 6, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axOriginYieldForAllyRoute.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 8, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axDestinationYieldForAllyRoute.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 8, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axOriginYieldForSuzerainRoute.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 33, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axDestinationYieldForSuzerainRoute.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 33, 0);
    ReadIndexHashArray(stream, value.m_axFlatYieldBonusToOthers.edit().begin(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadVersioned(stream, value.m_iTechsCivicsPerYield.edit(), iVersion, 3, 0);

    ReadIndexHashArrayVersioned(
        stream, value.m_axPerSpecialtyDistrictYieldBonusForDomestic.edit().begin(),
        GameCore::Definitions::GetYieldDefinitions(), iVersion, 4, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldBonusPerTradingPostInForeignCity.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 7, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldBonusPerTradingPostInOwnCity.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 7, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldBonusPerPathTile.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 25, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldBonusPerFollower.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 32, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axInternationalYieldModifier.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 27, 1);
    ReadIndexHashArrayVersioned(stream, value.m_axOriginYieldModifier.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 18, 1);
    ReadIndexHashArrayVersioned(stream, value.m_axDestinationYieldModifier.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 18, 1);

    if (iVersion == 11) {
        eastl::vector<short> dummy;
        stream >> dummy;
    }

    for (TradeYields& mYieldType : value.m_axFlatYieldBonusPerPlayer.edit())
        ReadVersioned(stream, mYieldType, iVersion, 12, TradeYields(GameCore::FixedPoint(0)));

    if (iVersion < 17) {
        for (TradeYields& mYieldType : value.m_axFlatOriginYieldPerImprovementAtDestination.edit())
            ReadVersioned(stream, mYieldType, iVersion, 16, TradeYields(GameCore::FixedPoint(0)));
        for (TradeYields& mYieldType : value.m_axFlatDestinationYieldPerImprovementAtDestination.edit())
            ReadVersioned(stream, mYieldType, iVersion, 16, TradeYields(GameCore::FixedPoint(0)));
    }

    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatOriginYieldPerImprovementAtDestination.edit().begin(),
        GameCore::Definitions::GetImprovementDefinitions(), iVersion, 17,
        TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatDestinationYieldPerImprovementAtDestination.edit().begin(),
        GameCore::Definitions::GetImprovementDefinitions(), iVersion, 17,
        TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatInternationalYieldPerImprovementAtOrigin.edit().begin(),
        GameCore::Definitions::GetImprovementDefinitions(), iVersion, 31,
        TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axPerSpecialtyDistrictYieldBonusForInternational.edit().begin(),
        GameCore::Definitions::GetYieldDefinitions(), iVersion, 13, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatOriginYieldPerTerrainForDomestic.edit().begin(),
                                GameCore::Definitions::GetTerrainDefinitions(), iVersion, 20,
                                TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatDestinationYieldPerTerrainForDomestic.edit().begin(),
        GameCore::Definitions::GetTerrainDefinitions(), iVersion, 20,
        TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatOriginYieldPerTerrainForInternational.edit().begin(),
        GameCore::Definitions::GetTerrainDefinitions(), iVersion, 19,
        TradeYields(GameCore::FixedPoint(0)));
    ReadIndexHashArrayVersioned(
        stream, value.m_axFlatDestinationYieldPerTerrainForInternational.edit().begin(),
        GameCore::Definitions::GetTerrainDefinitions(), iVersion, 19,
        TradeYields(GameCore::FixedPoint(0)));
    ReadVersioned(stream, value.m_iInternationalMajorsTradeDisabledCount.edit(), iVersion, 23, 0);
    ReadVersioned(stream, value.m_iInternationalMinorsTradeDisabledCount.edit(), iVersion, 23, 0);
    ReadVersioned(stream, value.m_iDomesticTradeDisabledCount.edit(), iVersion, 23, 0);
    return stream;
}

// Linux XP2 RVA 0x2b980f0
template IStream& ReadVersioned(IStream&, eastl::vector<bool>&, int, int&&, const eastl::vector<bool>&);

// Linux XP2 RVA 0x2b98240
template IStream& ReadVersioned(IStream&, TradeYields&, int, int&&, TradeYields&&);

} // namespace Serialization
