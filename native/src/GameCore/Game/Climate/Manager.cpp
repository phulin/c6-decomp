#include "GameCore/Map/IInstance.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Climate/Manager.inl"
#include "GameCore/Game/Climate/NotificationData.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.inl"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definition/PrevailingWind.hpp"
#include "GameCore/Definition/RandomEvent_Feature.hpp"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/RandomEventEffectOperatorTypes/TypeHash.hpp"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Game/Climate/AtmosphereModel.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/ClimateDataModel.hpp"
#include "GameCore/Game/Climate/Drought.hpp"
#include "GameCore/Game/Climate/DroughtModel.hpp"
#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/Game/Climate/NotificationData.hpp"
#include "GameCore/Game/Climate/ResourceModel.hpp"
#include "GameCore/Game/Climate/SeaLevelModel.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/Game/Climate/StormModel.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/StartingValues.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Types/Vector.inl"
#include "Data/TypedVariantVectorMap.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/DiplomaticSourceTypes.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Definition/Utility.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "Platform/Memory.hpp"

// Linux XP2 RVA 0x296b100
void GameCore::Game::Climate::Manager::Uninitialize() {
}

namespace GameCore::Game::Climate {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x296af40
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Game_Climate.cpp",
        1575, 51, 0) Manager();
}

// Linux XP2 RVA 0x296afb0
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("Game::Climate"), AutoVariable::GetSyncManager()),
      m_kValues(m_syncArchive) {
    Player::ComponentID kComponentID(PlayerTypes::NO_PLAYER, 0, Player::ComponentID::GAME_CLIMATE);
    m_syncArchive.SetID(kComponentID.GetBits());
}

// Linux XP2 RVA 0x296b090
Manager::~Manager() {}

// Linux XP2 RVA 0x296c310
void Manager::ResetPlayerTurnResourceConsumption(GameCore::PlayerTypes ePlayer) {
    auto & resources = EditValues().m_aResourcesExpended.edit();
    for (GameCore::Game::Climate::ResourceConsumed & record : resources) {
        if (record.m_ePlayer == ePlayer) {
            record.m_xLastTurnAmount = 0;
            record.m_xRawLastTurnAmount = 0;
        }
    }
}

// Linux XP2 RVA 0x296be00
void Manager::ConsumeResource(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, int iAmount, GameCore::ResourceUsageType eUsageType) {
    if (iAmount < 0) {
        return;
    }
    const GameCore::Definition::Resource * const pkResourceInfo =
        GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource));
    if (pkResourceInfo == nullptr) {
        return;
    }
    const GameCore::Definition::Resource_Consumption * const pkResourceConsumptionInfo =
        GameCore::Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetResourceTypeHash());
    if (iAmount == 0 || pkResourceConsumptionInfo == nullptr || pkResourceConsumptionInfo->GetCO2perkWh() <= 0) {
        return;
    }
    if (!GameCore::Context::Globals::GetPlayer(ePlayer).IsMajor()) {
        return;
    }
    GameCore::FixedPoint xAmount(iAmount);
    GameCore::FixedPoint xRawAmount(iAmount);
    if (eUsageType == static_cast<GameCore::ResourceUsageType>(3)) {
        xAmount = (xAmount * GameCore::FixedPoint(
            GameCore::Context::Globals::GetParameters()->CLIMATE_CO2_PERCENT_FROM_UNITS())) / GameCore::FixedPoint(100);
    }
    int iDiscount = GameCore::Context::Globals::GetPlayer(ePlayer).GetCO2GenerationReduction(eUsageType);
    if (iDiscount > 0) {
        xAmount = (xAmount * GameCore::FixedPoint(100 - iDiscount)) / GameCore::FixedPoint(100);
        xRawAmount = (xRawAmount * GameCore::FixedPoint(100 - iDiscount)) / GameCore::FixedPoint(100);
    }
    bool bFoundExisting = false;
    auto & resources = EditValues().m_aResourcesExpended.edit();
    for (GameCore::Game::Climate::ResourceConsumed & kExistingRecord : resources) {
        if (kExistingRecord.m_ePlayer == ePlayer && kExistingRecord.m_eResource == eResource) {
            kExistingRecord.m_xAmount += xAmount;
            kExistingRecord.m_xRawAmount += xRawAmount;
            kExistingRecord.m_xLastTurnAmount += xAmount;
            kExistingRecord.m_xRawLastTurnAmount += xRawAmount;
            bFoundExisting = true;
            break;
        }
    }
    if (!bFoundExisting) {
        GameCore::Game::Climate::ResourceConsumed kResource;
        kResource.m_ePlayer = ePlayer;
        kResource.m_eResource = eResource;
        kResource.m_xAmount = xAmount;
        kResource.m_xRawAmount = xRawAmount;
        kResource.m_xLastTurnAmount = xAmount;
        kResource.m_xRawLastTurnAmount = xRawAmount;
        m_kValues.EditValues().m_aResourcesExpended.edit().push_back(kResource);
    }
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Type kEvent(0x0d7c38a3);
        GameCore::Reporting::Value kPlayer(0xf06a2af2, static_cast<int>(ePlayer));
        GameCore::Reporting::Value kResource(0x74c62f28, static_cast<int>(eResource));
        GameCore::Reporting::Value kAmount(0x55762793, iAmount);
        GameCore::Reporting::Event::Send(kEvent, kPlayer, kResource, kAmount);
    }
    if (static_cast<uint>(eUsageType) > 3) {
        return;
    }
    GameCore::FixedPoint xCO2Footprint(0);
    GameCore::FixedPoint xPowerCreated = xAmount * GameCore::FixedPoint(pkResourceConsumptionInfo->GetPowerProvided());
    if (xPowerCreated > GameCore::FixedPoint(0)) {
        xCO2Footprint = xPowerCreated * GameCore::FixedPoint(pkResourceConsumptionInfo->GetCO2perkWh());
        xCO2Footprint = GameCore::Rules::Economic::Get().AdjustForGameSpeedInverted(xCO2Footprint);
        int iCO2Footprint = xCO2Footprint.AsInt();
        auto & co2ByUsage = m_kValues.EditValues().m_aCO2ByUsageType.edit();
        co2ByUsage[static_cast<uint>(eUsageType)] += iCO2Footprint;
    }
}

// Linux XP2 RVA 0x296c380
void Manager::SequesterCarbon(GameCore::PlayerTypes ePlayer, int iAmount) {
    if (!GameCore::Context::Globals::GetPlayer(ePlayer).IsMajor()) {
        return;
    }
    bool bFoundExisting = false;
    auto & carbonSequestered = EditValues().m_aCarbonSequestered.edit();
    for (GameCore::Game::Climate::CarbonSequestered & kExistingRecord : carbonSequestered) {
        if (kExistingRecord.m_ePlayer == ePlayer) {
            kExistingRecord.m_iAmount += iAmount;
            bFoundExisting = true;
            break;
        }
    }
    if (!bFoundExisting) {
        GameCore::Game::Climate::CarbonSequestered kCarbon;
        kCarbon.m_ePlayer = ePlayer;
        kCarbon.m_iAmount = iAmount;
        m_kValues.EditValues().m_aCarbonSequestered.edit().push_back(kCarbon);
    }
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Type kEvent(0xaef5f54f);
        GameCore::Reporting::Value kPlayer(0xf06a2af2, static_cast<int>(ePlayer));
        GameCore::Reporting::Value kAmount(0x55762793, iAmount);
        GameCore::Reporting::Event::Send(kEvent, kPlayer, kAmount);
    }
}

// Linux XP2 RVA 0x296bc30
int Manager::GetCurrentTurnDeforestationPoints() {
    int iReturnValue = 0;
    int iTotalChoppedTiles = 0;
    int iTotalWoodsPlanted = 0;
    if (m_kValues.GetValues().m_iTotalForestedTiles.get() <= 0) {
        return iReturnValue;
    }
    for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetWasEverAlive()) {
        for (GameCore::Player::Instance * pkBarbarianPlayer : GameCore::Player::Manager::GetInstance().GetAliveBarbarians()) {
            if (pkBarbarianPlayer != nullptr) {
                iTotalChoppedTiles += pkBarbarianPlayer->GetStats().GetMetOtherPlayerPlotFeatureRemovedCount(pkPlayer->GetID());
                iTotalWoodsPlanted += pkBarbarianPlayer->GetStats().GetMetOtherPlayerPlacedForestCount(pkPlayer->GetID());
                break;
            }
        }
    }
    int iPercentDeforested = (iTotalChoppedTiles - iTotalWoodsPlanted) * 100 /
        m_kValues.GetValues().m_iTotalForestedTiles.get();
    const auto & kDeforestDefs = GameCore::Definitions::GetDeforestationLevelDefinitions();
    auto deforestDef = kDeforestDefs.begin();
    const auto deforestEnd = kDeforestDefs.end();
    for (; deforestDef != deforestEnd; ++deforestDef) {
        if (iPercentDeforested < (*deforestDef)->GetMaxDeforestationPercent()) {
            m_kValues.EditValues().m_eDeforestationType =
                static_cast<GameCore::DeforestationTypes>((*deforestDef)->GetCollectionIndex());
            iReturnValue = (*deforestDef)->GetDeforestationPointsPerTurn();
            break;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x29709d0
int Manager::GetScaledWeightForMap(int iInitialWeight) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    int iGridWidth = pkMap->GetGridWidth();
    int iGridHeight = pkMap->GetGridHeight();
    const GameCore::Definition::Map * pMapSizeInfo = GameCore::Definitions::GetMapDefinitions().Find("MAPSIZE_STANDARD");
    if (pMapSizeInfo != nullptr) {
        int iStandardWidth = pMapSizeInfo->GetGridWidth();
        int iStandardHeight = pMapSizeInfo->GetGridHeight();
        int iHexesStandard = iStandardHeight * iStandardWidth;
        int iHexesThisSize = iGridWidth * iInitialWeight * iGridHeight;
        iInitialWeight = iHexesThisSize / iHexesStandard;
    }
    return iInitialWeight;
}

// Linux XP2 RVA 0x296c600
void Manager::TriggerEvent(GameCore::Game::PossibleEvent & kEvent,
                           GameCore::Game::HistoricalEvent & kThisTurnEvent) {
    GameCore::Game::RandomEvents & kRandEvts = GameCore::Game::RandomEvents::Edit();
    const GameCore::Definition::RandomEvent * const pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kEvent.m_eRandomEvent));

    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(kEvent.m_iLocationPlotIndex);
    const auto eOperator = static_cast<GameCore::RandomEventEffectOperatorTypes::TypeHash>(
        pkEvent->GetEffectOperatorTypeHash());
    if (eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::SEA_LEVEL) {
        const uint32 uiEventTypeHash = pkEvent->GetTypeHash();
        for (const GameCore::Definition::CoastalLowland * const pkLowland :
             GameCore::Definitions::GetCoastalLowlandDefinitions()) {
            const GameCore::CoastalLowlandTypes eLowland =
                static_cast<GameCore::CoastalLowlandTypes>(pkLowland->GetCollectionIndex());
            if (pkLowland->GetFloodedEventHash() == uiEventTypeHash) {
                GameCore::Map::Terrain::Manager::Edit().FloodCoast(eLowland, kEvent.m_eRandomEvent);
            }
            if (pkLowland->GetSubmergedEventHash() == uiEventTypeHash) {
                GameCore::Map::Terrain::Manager::Edit().SubmergeCoast(eLowland, kEvent.m_eRandomEvent);
            }
        }

        SetClimateChangeForLastSeaLevelEvent(pkEvent->GetClimateChangePoints());
        SetSeverityForLastSeaLevelEvent(pkEvent->GetSeverity());
        m_kValues.EditValues().m_bHaltFloodFertility = pkEvent->IsHaltsFloodFertility();
        m_kValues.EditValues().m_bHaltStormFertility = pkEvent->IsHaltsStormFertility();
        m_kValues.EditValues().m_iFertilityRemovalChance = pkEvent->GetFertilityRemovalChance();
        GameCore::Map::Feature::Manager::Edit().MeltIce(
            static_cast<GameCore::RandomEventTypes>(pkEvent->GetCollectionIndex()));
        GameCore::Game::Instance * const pkGame = GameCore::Context::Globals::GetGame();
        if (pkGame != nullptr) {
            pkGame->GetSignals().OnRandomEventSeaLevel.Dispatch(kEvent.m_eRandomEvent);
        }
        GameCore::Reporting::Event::Type kEventType(0x2bea7bcb);
        GameCore::Reporting::Value kEventName(0x0b7da8da, pkEvent->GetRandomEventType());
        GameCore::Reporting::Value kTypeHash(0xa1e5a149, pkEvent->GetRandomEventTypeHash());
        GameCore::Reporting::Event::Send(kEventType, kEventName, kTypeHash);
        return;
    }

    if (eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::STORM) {
        int iPlotIndex = kEvent.m_iLocationPlotIndex;
        if (pkPlot == nullptr || !IsTerrainValid(kEvent.m_eRandomEvent, pkPlot->GetTerrainType())) {
            iPlotIndex = ChooseStormStartPlot(kEvent);
        }
        if (iPlotIndex < 0) {
            return;
        }

        GameCore::Game::Climate::Storm kStorm;
        kStorm.m_eStormType = kEvent.m_eRandomEvent;
        kStorm.m_eSeverity = kEvent.m_eSeverity;
        kStorm.m_bActive = true;
        kStorm.m_iStartTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        kStorm.m_iStartPlot = iPlotIndex;
        kStorm.m_iCurrentPlot = iPlotIndex;
        kStorm.m_eCurrentDirection = GetStormDirection(iPlotIndex);
        kStorm.m_aTurnEndPlots.push_back(iPlotIndex);
        kStorm.m_aPlotsAffected.clear();
        kStorm.m_szName = GetStormName(iPlotIndex);

        const uint uiStormID = static_cast<uint>(GetValues().m_aStorms.get().size());
        EditValues().m_aStorms.edit().push_back(kStorm);
        EditValues().m_aActiveStorms.push_back(GameCore::StormID(uiStormID));
        int iTilesDamaged = 0;
        int iPopLost = 0;
        int iFertilityAdded = 0;
        int iUnitsLost = 0;
        ApplyStormEffects(kStorm, 100, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
        SendNotification(kStorm, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);

        kThisTurnEvent.m_iStartPlot = iPlotIndex;
        kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
        kThisTurnEvent.m_eCurrentDirection = kStorm.m_eCurrentDirection;
        kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
        kThisTurnEvent.m_iPopLost += iPopLost;
        kThisTurnEvent.m_iUnitsLost += iUnitsLost;
        kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
        kThisTurnEvent.m_szName = kStorm.m_szName;

        if (!GameCore::Context::Globals::IsGenerating()) {
            {
                GameCore::Reporting::Event::Type kEventType(0x13b135e4);
                GameCore::Reporting::Value kID(0x57c6ed, uiStormID);
                const GameCore::PlotCoord kLocation = GameCore::Map::GetInstance().GetPlotXY(iPlotIndex);
                GameCore::Reporting::Value kPlot(0x8c468e3c, kLocation);
                const GameCore::Map::Player::Visibility::Instance & kPlayerVisibility =
                    pkMap->GetPlayerVisibility().GetVisibility(GameCore::Context::Globals::GetLocalObserver());
                GameCore::Reporting::Value kRevealed(0xd6fcf3e4,
                    static_cast<int>(kPlayerVisibility.GetRevealedState(iPlotIndex)));
                GameCore::Reporting::Event::Send(kEventType, kID, kPlot, kRevealed);
            }
            {
                GameCore::Reporting::Event::Type kHistoryType(0xe869c8ff,
                    static_cast<uint>(kEvent.m_eRandomEvent));
                const GameCore::PlotCoord kLocation = pkMap->GetPlot(iPlotIndex)->GetLocation();
                GameCore::Reporting::Value kHistoryPlot(0x8c468e3c, kLocation);
                GameCore::Reporting::Value kSeverity(0x5a38d38c, pkEvent->GetSeverity());
                GameCore::Reporting::Event::Send(kHistoryType, kHistoryPlot, kSeverity);
            }
        }
        return;
    }

    if (eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::DROUGHT) {
        int iPlotIndex = kEvent.m_iLocationPlotIndex;
        if (pkPlot == nullptr || !IsValidDroughtTile(kEvent.m_eRandomEvent, pkPlot)) {
            iPlotIndex = ChooseDroughtStartPlot(kEvent);
        }
        if (iPlotIndex < 0) {
            return;
        }

        GameCore::Game::Climate::Drought kDrought;
        kDrought.m_eDroughtType = kEvent.m_eRandomEvent;
        kDrought.m_eSeverity = kEvent.m_eSeverity;
        kDrought.m_bActive = true;
        kDrought.m_iStartTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        kDrought.m_iEndTurn = GameCore::Rules::Economic::Get().AdjustForGameSpeed(pkEvent->GetDuration()) +
                              kDrought.m_iStartTurn;
        kDrought.m_iStartPlot = iPlotIndex;
        kDrought.m_iCurrentPlot = iPlotIndex;
        kDrought.m_szName = GetDroughtName(iPlotIndex);
        kDrought.m_aTurnEndPlots = ComputeDroughtPlots(kDrought);

        const uint uiDroughtID = static_cast<uint>(GetValues().m_aDroughts.get().size());
        EditValues().m_aDroughts.edit().push_back(kDrought);
        EditValues().m_aActiveDroughts.push_back(GameCore::DroughtID(uiDroughtID));
        int iTilesDamaged = 0;
        int iPopLost = 0;
        int iFertilityAdded = 0;
        int iUnitsLost = 0;
        ApplyDroughtEffects(kDrought, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
        SendNotification(kDrought, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);

        kThisTurnEvent.m_iStartPlot = iPlotIndex;
        kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
        kThisTurnEvent.m_eCurrentDirection = static_cast<GameCore::DirectionTypes>(-1);
        kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
        kThisTurnEvent.m_iPopLost += iPopLost;
        kThisTurnEvent.m_iUnitsLost += iUnitsLost;
        kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
        kThisTurnEvent.m_szName = kDrought.m_szName;

        if (!GameCore::Context::Globals::IsGenerating()) {
            {
                GameCore::Reporting::Event::Type kEventType(0x07f2abd3);
                GameCore::Reporting::Value kID(0x57c6ed, uiDroughtID);
                const GameCore::PlotCoord kLocation = GameCore::Map::GetInstance().GetPlotXY(iPlotIndex);
                GameCore::Reporting::Value kPlot(0x8c468e3c, kLocation);
                const GameCore::Map::Player::Visibility::Instance & kPlayerVisibility =
                    pkMap->GetPlayerVisibility().GetVisibility(GameCore::Context::Globals::GetLocalObserver());
                GameCore::Reporting::Value kRevealed(0xd6fcf3e4,
                    static_cast<int>(kPlayerVisibility.GetRevealedState(iPlotIndex)));
                GameCore::Reporting::Event::Send(kEventType, kID, kPlot, kRevealed);
            }
            {
                GameCore::Reporting::Event::Type kHistoryType(0xe869c8ff,
                    static_cast<uint>(kEvent.m_eRandomEvent));
                const GameCore::PlotCoord kLocation = pkMap->GetPlot(iPlotIndex)->GetLocation();
                GameCore::Reporting::Value kHistoryPlot(0x8c468e3c, kLocation);
                GameCore::Reporting::Value kSeverity(0x5a38d38c, pkEvent->GetSeverity());
                GameCore::Reporting::Event::Send(kHistoryType, kHistoryPlot, kSeverity);
            }
        }
        return;
    }

    const bool bOneOff =
        eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::ONE_OFF ||
        eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FIRE ||
        eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::METEOR_SHOWER ||
        eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::COMET_STRIKE ||
        eOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::SOLAR_FLARE;
    if (!bOneOff) {
        return;
    }

    int iPlotIndex = kEvent.m_iLocationPlotIndex;
    if (pkPlot == nullptr || !IsValidOneOffTile(kEvent.m_eRandomEvent, pkPlot)) {
        iPlotIndex = ChooseOneOffStartPlot(kEvent);
    }
    if (iPlotIndex < 0 && !pkEvent->IsGlobal()) {
        return;
    }

    GameCore::Game::Climate::OneOff kOneOff;
    kOneOff.m_eEventType = kEvent.m_eRandomEvent;
    kOneOff.m_eSeverity = kEvent.m_eSeverity;
    kOneOff.m_iStartTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    kOneOff.m_iStartPlot = iPlotIndex;
    kOneOff.m_vPlots = ComputeOneOffPlots(kOneOff, iPlotIndex);
    kOneOff.m_szName = GetOneOffName(iPlotIndex);
    EditValues().m_aOneOffs.edit().push_back(kOneOff);
    const uint uiEventID = static_cast<uint>(GetValues().m_aOneOffs.get().size() - 1);
    if (!GameCore::Context::Globals::IsGenerating()) {
        const GameCore::PlotCoord kLocation = pkMap->GetPlot(iPlotIndex)->GetLocation();
        {
            GameCore::Reporting::Event::Type kEventType(0xec289c5b,
                static_cast<uint>(kEvent.m_eRandomEvent));
            GameCore::Reporting::Value kID(0x57c6ed, static_cast<int>(uiEventID));
            GameCore::Reporting::Value kPlot(0x8c468e3c, kLocation);
            GameCore::Reporting::Value kSeverity(0x5a38d38c, pkEvent->GetSeverity());
            GameCore::Reporting::Event::Send(kEventType, kID, kPlot, kSeverity);
        }
        {
            GameCore::Reporting::Event::Type kHistoryType(0xd109a8fc,
                static_cast<uint>(kEvent.m_eRandomEvent));
            GameCore::Reporting::Value kHistoryPlot(0x8c468e3c, kLocation);
            GameCore::Reporting::Value kHistorySeverity(0x5a38d38c, pkEvent->GetSeverity());
            GameCore::Reporting::Value kHistoryID(0x57c6ed, static_cast<int>(uiEventID));
            GameCore::Reporting::Event::Send(kHistoryType, kHistoryPlot, kHistorySeverity, kHistoryID);
        }
    }

    int iTilesDamaged = 0;
    int iPopLost = 0;
    int iFertilityAdded = 0;
    int iUnitsLost = 0;
    ApplyOneOffEffects(kOneOff, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
    if (pkEvent->GetDuration() >= 2) {
        EditValues().m_aActiveOneOffs.push_back(GameCore::OneOffID(uiEventID));
    }
    SendNotification(kOneOff, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);

    kThisTurnEvent.m_iStartPlot = iPlotIndex;
    kThisTurnEvent.m_iCurrentPlot = iPlotIndex;
    kThisTurnEvent.m_eCurrentDirection = static_cast<GameCore::DirectionTypes>(-1);
    kThisTurnEvent.m_iTilesDamaged += iTilesDamaged;
    kThisTurnEvent.m_iPopLost += iPopLost;
    kThisTurnEvent.m_iUnitsLost += iUnitsLost;
    kThisTurnEvent.m_iFertilityAdded += iFertilityAdded;
    kThisTurnEvent.m_szName = kOneOff.GetName();
    if (!GameCore::Context::Globals::IsGenerating()) {
        const GameCore::PlotCoord kLocation = pkMap->GetPlot(iPlotIndex)->GetLocation();
        {
            GameCore::Reporting::Event::Type kEventType(0xd548fc58,
                static_cast<uint>(kEvent.m_eRandomEvent));
            GameCore::Reporting::Value kID(0x57c6ed, static_cast<int>(uiEventID));
            GameCore::Reporting::Value kPlot(0x8c468e3c, kLocation);
            GameCore::Reporting::Value kSeverity(0x5a38d38c, pkEvent->GetSeverity());
            GameCore::Reporting::Event::Send(kEventType, kID, kPlot, kSeverity);
        }
        {
            GameCore::Reporting::Event::Type kHistoryType(0xe869c8ff,
                static_cast<uint>(kEvent.m_eRandomEvent));
            GameCore::Reporting::Value kHistoryPlot(0x8c468e3c, kLocation);
            GameCore::Reporting::Value kHistorySeverity(0x5a38d38c, pkEvent->GetSeverity());
            GameCore::Reporting::Value kHistoryID(0x57c6ed, static_cast<int>(uiEventID));
            GameCore::Reporting::Event::Send(kHistoryType, kHistoryPlot, kHistorySeverity, kHistoryID);
        }
    }
}

// Linux XP2 RVA 0x296e330
void Manager::SendNotification(const GameCore::Game::Climate::Storm & kStorm, int iTilesDamaged,
                               int iPopLost, int iUnitsLost, int iFertilityAdded) {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & pRandomEvents =
        GameCore::Definitions::GetRandomEventDefinitions();
    const GameCore::Definition::RandomEvent * const pEvent =
        pRandomEvents.Find(static_cast<uint>(kStorm.m_eStormType));
    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    const int iCurrentLocation = kStorm.GetTurnEndPlot();
    if (iCurrentLocation < 0) {
        return;
    }
    const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iCurrentLocation);
    const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
    const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (pEvent == nullptr) {
        return;
    }

    const GameCore::Game::Climate::StormModel & kStorms = GetStormModel();
    Localization::String szMessage;
    Localization::String szSummary;
    const int iDuration = pEvent->GetDuration();
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const ::String::Basic szDirectionString = GetDirectionString(kStorm.m_eCurrentDirection);
    int iElapsedTurns;
    if (iCurrentTurn == kStorm.m_iStartTurn) {
        const Localization::String kMessage = Localization::Lookup("LOC_NOTIFICATION_STORM_ARRIVED_MESSAGE");
        szMessage = kMessage;
        if (iFertilityAdded < 0) {
            const Localization::String kSummary =
                Localization::Lookup("LOC_NOTIFICATION_STORM_ARRIVED_LOSSES_SUMMARY");
            szSummary = kSummary;
        } else {
            const Localization::String kSummary = Localization::Lookup("LOC_NOTIFICATION_STORM_ARRIVED_SUMMARY");
            szSummary = kSummary;
        }
        szSummary << pEvent->GetName();
        szSummary << kStorm.m_szName.c_str();
        szSummary << szDirectionString.c_str();
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        if (iFertilityAdded < 0) {
            szSummary << -iFertilityAdded;
        } else {
            szSummary << iFertilityAdded;
        }
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            const GameCore::PlayerTypes ePlayer = kPlayer->GetID();
            if (kStorms.IsStormRevealed(kStorm, ePlayer)) {
                GameCore::Reporting::Notification::Type kType(0xe90d955a);
                GameCore::Reporting::Notification::Send(ePlayer, kType, kLocation, szMessage, szSummary);
            }
        }
    } else if ((iElapsedTurns = iCurrentTurn + 1 - kStorm.m_iStartTurn) < iDuration) {
        const Localization::String kMessage = Localization::Lookup("LOC_NOTIFICATION_STORM_MOVED_MESSAGE");
        szMessage = kMessage;
        if (iFertilityAdded < 0) {
            const Localization::String kSummary =
                Localization::Lookup("LOC_NOTIFICATION_STORM_MOVED_LOSSES_SUMMARY");
            szSummary = kSummary;
        } else {
            const Localization::String kSummary = Localization::Lookup("LOC_NOTIFICATION_STORM_MOVED_SUMMARY");
            szSummary = kSummary;
        }
        szSummary << pEvent->GetName();
        szSummary << kStorm.m_szName.c_str();
        szSummary << szDirectionString.c_str();
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        if (iFertilityAdded < 0) {
            szSummary << -iFertilityAdded;
        } else {
            szSummary << iFertilityAdded;
        }
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            const GameCore::PlayerTypes ePlayer = kPlayer->GetID();
            if (kStorms.IsStormRevealed(kStorm, ePlayer)) {
                GameCore::Reporting::Notification::Type kType(0x64ef5109);
                GameCore::Reporting::Notification::Send(ePlayer, kType, kLocation, szMessage, szSummary);
            }
        }
    } else {
        const Localization::String kMessage = Localization::Lookup("LOC_NOTIFICATION_STORM_DISSIPATED_MESSAGE");
        szMessage = kMessage;
        if (iFertilityAdded < 0) {
            const Localization::String kSummary =
                Localization::Lookup("LOC_NOTIFICATION_STORM_DISSIPATED_LOSSES_SUMMARY");
            szSummary = kSummary;
        } else {
            const Localization::String kSummary = Localization::Lookup("LOC_NOTIFICATION_STORM_DISSIPATED_SUMMARY");
            szSummary = kSummary;
        }
        szSummary << pEvent->GetName();
        szSummary << kStorm.m_szName.c_str();
        szSummary << iTilesDamaged;
        szSummary << iPopLost;
        szSummary << iUnitsLost;
        if (iFertilityAdded < 0) {
            szSummary << -iFertilityAdded;
        } else {
            szSummary << iFertilityAdded;
        }
        for (GameCore::Player::Instance * const & kPlayer :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            const GameCore::PlayerTypes ePlayer = kPlayer->GetID();
            if (kStorms.IsStormRevealed(kStorm, ePlayer)) {
                GameCore::Reporting::Notification::Type kType(0x2e409db0);
                GameCore::Reporting::Notification::Send(ePlayer, kType, kLocation, szMessage, szSummary);
            }
        }
    }

    Localization::String szStormTypeName = Localization::Lookup(pEvent->GetName());
    GameCore::Interfaces::ILogFile1 * const log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (log != nullptr) {
        ::String::Basic logMessage;
        logMessage.Reserve(0x80);
        logMessage.Format(
            "%d, STORM, Severity = %d, %s, Center at: (%d - %d), Tiles Damaged = %d, Pop Lost = %d, Units Killed = %d, Fertility Added = %d",
            gameTurn, static_cast<int>(pEvent->GetSeverity()), szStormTypeName.toUTF8(),
            kLocation.x, kLocation.y, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
        log->Message(logMessage.c_str());
    }
}

// Linux XP2 RVA 0x296f3c0
void Manager::SendNotification(const GameCore::Game::Climate::Drought & kDrought, int iTilesDamaged,
                               int iPopLost, int iUnitsLost, int iFertilityAdded) {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> & pRandomEvents =
        GameCore::Definitions::GetRandomEventDefinitions();
    const GameCore::Definition::RandomEvent * const pEvent =
        pRandomEvents.Find(static_cast<uint>(kDrought.m_eDroughtType));
    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    const int iCurrentLocation = kDrought.GetTurnEndPlot();
    if (iCurrentLocation < 0) {
        return;
    }
    const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iCurrentLocation);
    const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
    const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const int iDuration = kDrought.GetEndTurn();
    if (pEvent == nullptr) {
        return;
    }

    const GameCore::Game::Climate::DroughtModel & kDroughts = GetDroughtModel();
    Localization::String szMessage;
    Localization::String szSummary;
    const Localization::String kMessage = Localization::Lookup("LOC_NOTIFICATION_DROUGHT_ARRIVED_MESSAGE");
    szMessage = kMessage;
    const int iTurnsRemaining = iDuration - gameTurn;
    if (iFertilityAdded < 0) {
        const Localization::String kSummary =
            Localization::Lookup("LOC_NOTIFICATION_DROUGHT_ARRIVED_LOSSES_SUMMARY");
        szSummary = kSummary;
    } else {
        const Localization::String kSummary = Localization::Lookup("LOC_NOTIFICATION_DROUGHT_ARRIVED_SUMMARY");
        szSummary = kSummary;
    }
    szSummary << pEvent->GetName();
    szSummary << kDrought.m_szName.c_str();
    szSummary << iTurnsRemaining;
    szSummary << iTilesDamaged;
    if (iFertilityAdded < 0) {
        szSummary << -iFertilityAdded;
    }

    for (GameCore::Player::Instance * const & kPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        const GameCore::PlayerTypes ePlayer = kPlayer->GetID();
        if (kDroughts.IsDroughtRevealed(kDrought, ePlayer)) {
            GameCore::Reporting::Notification::Type kType(0xaaebfd2a);
            GameCore::Reporting::Notification::Send(ePlayer, kType, kLocation, szMessage, szSummary);
        }
    }

    Localization::String szStormTypeName = Localization::Lookup(pEvent->GetName());
    GameCore::Interfaces::ILogFile1 * const log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (log != nullptr) {
        ::String::Basic logMessage;
        logMessage.Reserve(0x80);
        logMessage.Format("%d, DROUGHT, Severity = %d, %s, Center at: (%d - %d), Tiles Damaged = %d",
            gameTurn, static_cast<int>(pEvent->GetSeverity()), szStormTypeName.toUTF8(),
            kLocation.x, kLocation.y, iTilesDamaged);
        log->Message(logMessage.c_str());
    }
}

// Linux XP2 RVA 0x2970410
void Manager::SendNotification(const GameCore::Game::Climate::OneOff & kOneOff, int iTilesDamaged,
                               int iPopLost, int iUnitsLost, int iFertilityAdded) {
    const GameCore::Definition::RandomEvent * const pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kOneOff.m_eEventType));
    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    if (kOneOff.GetPlots().size() == 0) {
        return;
    }
    const int iPlotIndex = kOneOff.GetPlots()[0];
    if (pkEvent == nullptr || iPlotIndex < 0) {
        return;
    }
    const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iPlotIndex);

    for (GameCore::Definition::RandomEvent_Notification * const pkNotification :
         GameCore::Definitions::GetRandomEvent_NotificationDefinitions()) {
        if (pkNotification->GetRandomEventTypeHash() != pkEvent->GetTypeHash()) {
            continue;
        }
        const int iElapsedTurns = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() - kOneOff.m_iStartTurn;
        GameCore::Optional<int> kMinTurn = pkNotification->GetMinTurn();
        if (kMinTurn.IsValid() && iElapsedTurns < kMinTurn.Get()) {
            continue;
        }
        GameCore::Optional<int> kMaxTurn = pkNotification->GetMaxTurn();
        if (kMaxTurn.IsValid() && iElapsedTurns > kMaxTurn.Get()) {
            continue;
        }

        const uint uiNotificationIndex = pkNotification->GetCollectionIndex();
        GameCore::Game::Climate::NotificationData * pkPending = nullptr;
        for (GameCore::Game::Climate::NotificationData & kExisting :
             m_kValues.EditValues().m_aTemporaryNotifications) {
            if (kExisting.iNotificationCollectionID != uiNotificationIndex) {
                continue;
            }
            const GameCore::Map::Plot::Instance * const pkExistingPlot = pkMap->GetPlot(kExisting.iPlotLocation);
            if (pkPlot == nullptr || pkExistingPlot == nullptr) {
                continue;
            }
            const int iDistance = pkMap->GetPlotDistance(pkPlot->GetLocation(), pkExistingPlot->GetLocation());
            GameCore::Optional<int> kRadius = pkNotification->GetCompilationRadius();
            const int iRadius = kRadius.IsValid() ? kRadius.Get() : 0;
            if (iDistance <= iRadius) {
                pkPending = &kExisting;
            }
        }
        if (pkPending == nullptr) {
            GameCore::Game::Climate::NotificationData kNewNotification;
            kNewNotification.iPlotLocation = iPlotIndex;
            kNewNotification.iNotificationCollectionID = uiNotificationIndex;
            m_kValues.EditValues().m_aTemporaryNotifications.push_back(kNewNotification);
            pkPending = &m_kValues.EditValues().m_aTemporaryNotifications.back();
        }
        pkPending->iTilesDamaged += iTilesDamaged;
        pkPending->iPopLost += iPopLost;
        pkPending->iUnitsLost += iUnitsLost;
        pkPending->iFertilityAdded += iFertilityAdded;
    }

    Localization::String szStormTypeName = Localization::Lookup(pkEvent->GetName());
    GameCore::Interfaces::ILogFile1 * const pkLog =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (pkPlot != nullptr && pkLog != nullptr) {
        const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        ::String::Basic szLogMessage;
        szLogMessage.Reserve(0x80);
        szLogMessage.Format("%d, ONEOFF, Severity = %d, %s, Center at: (%d - %d), Tiles Damaged = %d",
            iCurrentTurn, static_cast<int>(pkEvent->GetSeverity()), szStormTypeName.toUTF8(),
            pkPlot->GetLocation().x, pkPlot->GetLocation().y, iTilesDamaged);
        pkLog->Message(szLogMessage.c_str());
    }
}

// Linux XP2 RVA 0x29724d0
void Manager::SendNotifications() {
    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    for (const GameCore::Game::Climate::NotificationData & kNotification :
         m_kValues.EditValues().m_aTemporaryNotifications) {
        const GameCore::Definition::RandomEvent_Notification * const pkNotificationDef =
            GameCore::Definitions::GetRandomEvent_NotificationDefinitions().At(
                kNotification.iNotificationCollectionID);
        const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(kNotification.iPlotLocation);
        if (pkNotificationDef == nullptr) {
            continue;
        }

        Localization::String szMessage = Localization::Lookup(pkNotificationDef->GetTitle());
        Localization::String szSummary = Localization::Lookup(pkNotificationDef->GetSummary());
        szMessage << GetOneOffName(kNotification.iPlotLocation).c_str();
        szMessage.NameArgument(szMessage.GetArgumentCount(), "Name");
        szSummary << GetOneOffName(kNotification.iPlotLocation).c_str();
        szSummary.NameArgument(szSummary.GetArgumentCount(), "Name");

        szMessage << kNotification.iFertilityAdded;
        szMessage.NameArgument(szMessage.GetArgumentCount(), "FertilityAdded");
        szSummary << kNotification.iFertilityAdded;
        szSummary.NameArgument(szSummary.GetArgumentCount(), "FertilityAdded");
        szMessage << kNotification.iPopLost;
        szMessage.NameArgument(szMessage.GetArgumentCount(), "PopLost");
        szSummary << kNotification.iPopLost;
        szSummary.NameArgument(szSummary.GetArgumentCount(), "PopLost");
        szMessage << kNotification.iTilesDamaged;
        szMessage.NameArgument(szMessage.GetArgumentCount(), "TilesDamaged");
        szSummary << kNotification.iTilesDamaged;
        szSummary.NameArgument(szSummary.GetArgumentCount(), "TilesDamaged");
        szMessage << kNotification.iUnitsLost;
        szMessage.NameArgument(szMessage.GetArgumentCount(), "UnitsLost");
        szSummary << kNotification.iUnitsLost;
        szSummary.NameArgument(szSummary.GetArgumentCount(), "UnitsLost");

        const GameCore::Definition::RandomEvent * const pkEvent =
            GameCore::Definitions::GetRandomEventDefinitions().Find(
                pkNotificationDef->GetRandomEventTypeHash());
        if (pkEvent != nullptr && pkEvent->IsGlobal()) {
            for (GameCore::Player::Instance * const & pkPlayer :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                GameCore::Reporting::Notification::Type kType(pkNotificationDef->GetNotificationTypeHash());
                GameCore::Reporting::Value kValue(0, false);
                GameCore::Reporting::Notification::Send(pkPlayer->GetID(), kType, szMessage, szSummary, kValue);
            }
        } else {
            for (GameCore::Player::Instance * const & pkPlayer :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (pkPlot == nullptr || !pkPlayer->GetVisibility().IsRevealed(kNotification.iPlotLocation)) {
                    continue;
                }
                GameCore::Reporting::Notification::Type kType(pkNotificationDef->GetNotificationTypeHash());
                const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
                GameCore::Reporting::Notification::Send(pkPlayer->GetID(), kType, kLocation,
                                                        szMessage, szSummary);
            }
        }
    }
    m_kValues.EditValues().m_aTemporaryNotifications.clear();
}

// Linux XP2 RVA 0x296b470
void Manager::DoTurn() {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> & kFeatures =
        GameCore::Definitions::GetFeatureDefinitions();
    m_kValues.EditValues().m_iLastTurnWorstCO2Footprint = 0;
    int iThisTurnTotalCO2Footprint = 0;
    for (const GameCore::PlayerTypes & kPlayerID :
         GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        const int iLastCO2 = m_kValues.GetValues().m_aThisTurnCO2Footprint.get()[static_cast<uint>(kPlayerID)];
        m_kValues.EditValues().m_aLastTurnCO2Footprint.edit()[static_cast<uint>(kPlayerID)] = iLastCO2;
        const int iThisCO2 = GetPlayerCO2Footprint(kPlayerID, false);
        m_kValues.EditValues().m_aThisTurnCO2Footprint.edit()[static_cast<uint>(kPlayerID)] = iThisCO2;
        const int iDelta = iThisCO2 - iLastCO2;
        if (iDelta > m_kValues.GetValues().m_iLastTurnWorstCO2Footprint.get()) {
            m_kValues.EditValues().m_iLastTurnWorstCO2Footprint = iDelta;
        }
        iThisTurnTotalCO2Footprint += iDelta;
    }
    const int iAliveMajorCount = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
    m_kValues.EditValues().m_iLastTurnAverageCO2Footprint =
        iThisTurnTotalCO2Footprint / (iAliveMajorCount > 0 ? iAliveMajorCount : 1);

    if (m_kValues.GetValues().GetTotalForestedTiles() == -1) {
        int iCount = 0;
        const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
        const int iGridWidth = pkMap->GetGridWidth();
        for (int iX = 0; iX < iGridWidth; ++iX) {
            const int iGridHeight = pkMap->GetGridHeight();
            for (int iY = 0; iY < iGridHeight; ++iY) {
                const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iX, iY);
                if (pkPlot == nullptr) {
                    continue;
                }
                const GameCore::Definition::Feature * const pkFeature =
                    kFeatures.Find(static_cast<uint>(pkPlot->GetFeatureType()));
                if (pkFeature != nullptr && pkFeature->IsRemovable()) {
                    ++iCount;
                }
            }
        }
        m_kValues.EditValues().m_iTotalForestedTiles = iCount;
    }

    const int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (GetClimateModel().GetTurnFirstResourceConsumed() == -1 &&
        !GetValues().m_aResourcesExpended.get().empty()) {
        m_kValues.EditValues().m_iTurnFirstResourceConsumed = iTurn - 1;
    }
    if (GetClimateModel().GetTurnFirstResourceConsumed() < 0) {
        return;
    }

    m_kValues.EditValues().m_iCumulativeDeforestationPoints =
        GetCurrentTurnDeforestationPoints() + m_kValues.GetValues().m_iCumulativeDeforestationPoints.get();
    if (iTurn > m_kValues.GetValues().m_iTurnFirstResourceConsumed.get()) {
        const float fAveragePoints =
            static_cast<float>(m_kValues.GetValues().m_iCumulativeDeforestationPoints.get()) /
            static_cast<float>(iTurn - m_kValues.GetValues().m_iTurnFirstResourceConsumed.get());
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DeforestationEffect> &
            kDeforestEffects = GameCore::Definitions::GetDeforestationEffectDefinitions();
        for (GameCore::Definition::DeforestationEffect * const & pDeforestEffect : kDeforestEffects) {
            if (fAveragePoints < pDeforestEffect->GetMaxAverageDeforestation()) {
                m_kValues.EditValues().m_iCO2FootprintModifier = pDeforestEffect->GetCO2PercentModifier();
                break;
            }
        }
    }

    const int iAdjustedCO2 = iThisTurnTotalCO2Footprint * (100 + GetCO2FootprintModifier());
    if (iAdjustedCO2 < 100) {
        return;
    }

    int iClimatePointsNextIceLoss = -1;
    int iClimatePointsNextSeaLevelRise = -1;
    int iPreviousIceLoss = -1;
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent> &
        pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    for (GameCore::Definition::RandomEvent * pkEvent : pRandomEvents) {
        if (pkEvent->GetEffectOperatorTypeHash() != 0x876c673a) {
            continue;
        }
        const int iClimatePoints = pkEvent->GetClimateChangePoints();
        if (iClimatePoints == GetClimateChangeForLastSeaLevelEvent()) {
            iPreviousIceLoss = pkEvent->GetIceLoss();
        }
        if (iClimatePoints <= GetClimateChangeForLastSeaLevelEvent() ||
            iClimatePoints <= GetClimateChangeLevel()) {
            continue;
        }
        if (iClimatePointsNextIceLoss == -1 && pkEvent->GetIceLoss() > 0 &&
            pkEvent->GetIceLoss() != iPreviousIceLoss) {
            iClimatePointsNextIceLoss = iClimatePoints;
        }
        if (iClimatePointsNextSeaLevelRise == -1) {
            for (const GameCore::Definition::CoastalLowland * pLowland :
                 GameCore::Definitions::GetCoastalLowlandDefinitions()) {
                if (pkEvent->GetTypeHash() == pLowland->GetFloodedEventHash() ||
                    pkEvent->GetTypeHash() == pLowland->GetSubmergedEventHash()) {
                    iClimatePointsNextSeaLevelRise = iClimatePoints;
                    break;
                }
            }
        }
        if (iClimatePointsNextIceLoss != -1 && iClimatePointsNextSeaLevelRise != -1) {
            break;
        }
    }

    const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Definition::Map * const pkMapSize =
        GameCore::Definitions::GetMapDefinitions().At(static_cast<uint>(pkMap->GetMapSize()));
    if (pkMapSize == nullptr) {
        return;
    }
    const GameCore::Definition::Map_XP2 * const pkMapSizeXP2 =
        GameCore::Definitions::GetMap_XP2Definitions().Find(pkMapSize->GetMapSizeTypeHash());
    if (pkMapSizeXP2 == nullptr) {
        return;
    }
    const int iCO2ForTempRise = pkMapSizeXP2->GetCO2For1DegreeTempRise() / 1000;
    const int iAverageCO2 = iAdjustedCO2 / 100;
    if (iClimatePointsNextIceLoss != -1) {
        const int iClimateChange = iClimatePointsNextIceLoss - GetClimateChangeFromRealism();
        const float fNeededTempChange = static_cast<float>(iClimateChange) * 0.5f - GetTemperatureChange();
        const int iCO2Needed = static_cast<int>(static_cast<float>(iCO2ForTempRise) * fNeededTempChange);
        m_kValues.EditValues().m_iNextIceLossTurns = iCO2Needed / iAverageCO2 + 1;
    }
    if (iClimatePointsNextSeaLevelRise != -1) {
        const int iClimateChange = iClimatePointsNextSeaLevelRise - GetClimateChangeFromRealism();
        const float fNeededTempChange = static_cast<float>(iClimateChange) * 0.5f - GetTemperatureChange();
        const int iCO2Needed = static_cast<int>(static_cast<float>(iCO2ForTempRise) * fNeededTempChange);
        m_kValues.EditValues().m_iNextSeaLevelRiseTurns = iCO2Needed / iAverageCO2 + 1;
    }
}

// Linux XP2 RVA 0x296db70
void Manager::ApplyStormEffects(GameCore::Game::Climate::Storm & kStorm, int iTurnStrength,
                                int & iTilesDamaged, int & iPopLost, int & iUnitsLost,
                                int & iFertilityAdded) {
    GameCore::Game::RandomEvents & kRandomEvents = GameCore::Game::RandomEvents::Edit();
    GameCore::Map::Feature::Manager & kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    const GameCore::Definition::RandomEvent * const pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kStorm.m_eStormType));
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (pkEvent == nullptr) {
        return;
    }

    GameCore::Game::Climate::PlotIndexVector aEnhancedTiles;
    GameCore::Game::Climate::PlotIndexVector aPlots;
    GetStormModel().GetStormPlots(kStorm, aPlots);
    GameCore::Game::PlayerRandomDamageArray allDamageDealt;
    for (int iPlotIndex : aPlots) {
        if (eastl::find(kStorm.m_aPlotsAffected.begin(), kStorm.m_aPlotsAffected.end(), iPlotIndex) !=
            kStorm.m_aPlotsAffected.end()) {
            continue;
        }
        for (const GameCore::Definition::RandomEvent_Damage * const pkDamage : pkEvent->GetDamageCollection()) {
            if (pkDamage->GetMinTurn().IsValid()) {
                if (iCurrentTurn - kStorm.m_iStartTurn < pkDamage->GetMinTurn().Get()) {
                    continue;
                }
            }
            if (pkDamage->GetMaxTurn().IsValid()) {
                if (iCurrentTurn - kStorm.m_iStartTurn > pkDamage->GetMaxTurn().Get()) {
                    continue;
                }
            }
            int iPercentChance = pkDamage->GetPercentage();
            if (pkDamage->GetCoastalLowlandPercentage().IsValid()) {
                if (GameCore::Map::Terrain::Manager::Get().GetCoastalLowlandType(iPlotIndex) !=
                    static_cast<GameCore::CoastalLowlandTypes>(-1)) {
                    iPercentChance = pkDamage->GetCoastalLowlandPercentage().Get();
                }
            }
            iPercentChance = iPercentChance * iTurnStrength / 100;
            if (iPercentChance > GameCore::Context::Globals::GetGame()->GetRandNum(100, "Pillage Improvement Chance")) {
                kRandomEvents.DealEventDamage(pkDamage->GetCollectionIndex(), iPlotIndex, allDamageDealt);
            }
        }

        if (HaltStormFertility()) {
            if (GetFertilityRemovalChance() > 0) {
                const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
                if (!pkMap->GetPlot(iPlotIndex)->IsWater() &&
                    !pkMap->GetPlot(iPlotIndex)->IsImpassable()) {
                    iFertilityAdded -= kFeatureManager.DropAllYields(iPlotIndex, GetFertilityRemovalChance());
                }
            }
        } else {
            const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
            if (!pkMap->GetPlot(iPlotIndex)->IsWater() &&
                !pkMap->GetPlot(iPlotIndex)->IsImpassable()) {
                for (const GameCore::Definition::RandomEvent_Yield * const pkYield : pkEvent->GetYieldCollection()) {
                    const int iPercentChance = pkYield->GetPercentage();
                    const GameCore::Definition::Yield * const pkYieldInfo =
                        GameCore::Definitions::GetYieldDefinitions().Find(pkYield->GetYieldTypeHash());
                    if (pkYieldInfo == nullptr) {
                        continue;
                    }
                    if (iPercentChance * iTurnStrength / 100 <=
                        GameCore::Context::Globals::GetGame()->GetRandNum(100, "Boosted Yield Chance")) {
                        continue;
                    }
                    kFeatureManager.AddPlotYield(iPlotIndex,
                        static_cast<GameCore::YieldTypes>(pkYieldInfo->GetCollectionIndex()), pkYield->GetAmount());
                    ++iFertilityAdded;
                    GameCore::Map::Plot::Instance * const pkPlot =
                        GameCore::Context::Globals::EditMap()->EditPlot(iPlotIndex);
                    allDamageDealt.AdjustFertility(pkPlot->GetOwner(), 1);
                    if (eastl::find(aEnhancedTiles.begin(), aEnhancedTiles.end(), iPlotIndex) == aEnhancedTiles.end()) {
                        aEnhancedTiles.push_back(iPlotIndex);
                    }
                }
            }
        }
        kStorm.m_aPlotsAffected.push_back(iPlotIndex);
    }

    allDamageDealt.SendSignal(kStorm.m_eStormType);
    for (GameCore::PlayerTypes ePlayer : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayer);
        iPopLost += allDamageDealt.GetKilledPopCount(ePlayer);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayer);
    }

    if (aEnhancedTiles.size() != 0) {
        GameCore::Interfaces::ILogFile1 * const pkLog =
            GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
        if (pkLog != nullptr) {
            ::String::Basic szLogMessage;
            szLogMessage.Reserve(0x80);
            szLogMessage.Format("%d, ENHANCED TILES, At plot: %d, ", iCurrentTurn, kStorm.m_iCurrentPlot);
            ::String::Basic szPlot;
            szPlot.Reserve(6);
            for (const int iPlotIndex : aEnhancedTiles) {
                szPlot.Format("%d,", iPlotIndex);
                szLogMessage += szPlot;
            }
            pkLog->Message(szLogMessage.c_str());
        }
    }
}

// Linux XP2 RVA 0x296f0e0
void Manager::ApplyDroughtEffects(GameCore::Game::Climate::Drought & kDrought, int & iTilesDamaged,
                                  int & iPopLost, int & iUnitsLost, int & iFertilityAdded) {
    GameCore::Game::RandomEvents & kRandomEvents = GameCore::Game::RandomEvents::Edit();
    GameCore::Map::Feature::Manager & kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    const GameCore::Definition::RandomEvent * const pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kDrought.m_eDroughtType));
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (pkEvent == nullptr) {
        return;
    }

    GameCore::Game::PlayerRandomDamageArray allDamageDealt;
    for (int iPlotIndex : kDrought.m_aTurnEndPlots) {
        for (const GameCore::Definition::RandomEvent_Damage * const pkDamage : pkEvent->GetDamageCollection()) {
            if (pkDamage->GetMinTurn().IsValid()) {
                if (iCurrentTurn - kDrought.m_iStartTurn < pkDamage->GetMinTurn().Get()) {
                    continue;
                }
            }
            if (pkDamage->GetMaxTurn().IsValid()) {
                if (iCurrentTurn - kDrought.m_iStartTurn > pkDamage->GetMaxTurn().Get()) {
                    continue;
                }
            }
            if (pkDamage->GetPercentage() >
                GameCore::Context::Globals::GetGame()->GetRandNum(100, "Pillage Improvement Chance")) {
                kRandomEvents.DealEventDamage(pkDamage->GetCollectionIndex(), iPlotIndex, allDamageDealt);
            }
        }
        if (GetFertilityRemovalChance() > 0) {
            iFertilityAdded -= kFeatureManager.DropAllYields(iPlotIndex, GetFertilityRemovalChance());
        }
    }

    allDamageDealt.SendSignal(kDrought.m_eDroughtType);
    for (GameCore::PlayerTypes ePlayer : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayer);
        iPopLost += allDamageDealt.GetKilledPopCount(ePlayer);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayer);
    }
}

// Linux XP2 RVA 0x296faf0
void Manager::ApplyOneOffEffects(const GameCore::Game::Climate::OneOff & kOneOff,
                                 int & iTilesDamaged, int & iPopLost, int & iUnitsLost,
                                 int & iFertilityAdded) {
    GameCore::Game::RandomEvents & kRandomEvents = GameCore::Game::RandomEvents::Edit();
    GameCore::Map::Feature::Manager & kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    const GameCore::Definition::RandomEvent * const pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kOneOff.GetType()));
    const int iCurrentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (pkEvent == nullptr || kOneOff.GetPlots().size() == 0) {
        return;
    }

    GameCore::Game::Climate::PlotIndexVector aEnhancedTiles;
    GameCore::Game::PlayerRandomDamageArray allDamageDealt;
    for (int iPlotIndex : kOneOff.GetPlots()) {
        const auto & kPlacementDefinitions =
            GameCore::Definitions::GetRandomEvent_ImprovementPlacementDefinitions();
        if (!GameCore::Context::Globals::EditMap()->EditPlot(iPlotIndex)->IsWater() &&
            !GameCore::Context::Globals::EditMap()->EditPlot(iPlotIndex)->IsImpassable()) {
            for (const GameCore::Definition::RandomEvent_Yield * const pkYield : pkEvent->GetYieldCollection()) {
                if (pkYield->GetTurn().IsValid()) {
                    if (pkYield->GetTurn().Get() != iCurrentTurn - kOneOff.m_iStartTurn) {
                        continue;
                    }
                }
                const int iPercentChance = pkYield->GetPercentage();
                const GameCore::Definition::Yield * const pkYieldInfo =
                    GameCore::Definitions::GetYieldDefinitions().Find(pkYield->GetYieldTypeHash());
                if (pkYieldInfo == nullptr || iPercentChance <
                    GameCore::Context::Globals::GetGame()->GetRandNum(100, "Boosted Yield Chance")) {
                    continue;
                }

                GameCore::Map::Plot::Instance * const pkPlot =
                    GameCore::Context::Globals::EditMap()->EditPlot(iPlotIndex);
                if (pkYield->IsReplaceFeature()) {
                    const GameCore::Definition::Feature * const pkFeature =
                        GameCore::Definitions::GetFeatureDefinitions().Find(pkYield->GetFeatureTypeHash());
                    if (pkFeature == nullptr) {
                        continue;
                    }
                    const GameCore::FeatureTypes eFeature =
                        static_cast<GameCore::FeatureTypes>(pkFeature->GetCollectionIndex());
                    const GameCore::FeatureTypes eExistingFeature = pkPlot->GetFeatureType();
                    if (eExistingFeature != static_cast<GameCore::FeatureTypes>(-1)) {
                        const GameCore::Definition::Feature * const pkExistingFeature =
                            GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(eExistingFeature));
                        if (pkExistingFeature == nullptr) {
                            continue;
                        }
                        const GameCore::Definition::Feature_XP2 * const pkExistingFeatureXP2 =
                            GameCore::Definitions::GetFeature_XP2Definitions().Find(pkExistingFeature->GetTypeHash());
                        if (pkExistingFeatureXP2 != nullptr && !pkExistingFeatureXP2->IsValidForReplacement()) {
                            continue;
                        }
                        GameCore::Map::Terrain::Builder & kTerrainBuilder =
                            GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
                        GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::EditMap();
                        GameCore::Map::Plot::Instance * const pkFeaturePlot =
                            pkMap->EditPlot(pkPlot->GetLocation());
                        kTerrainBuilder.SetFeatureType(pkFeaturePlot, eFeature,
                            static_cast<GameCore::DirectionTypes>(-1));
                    } else {
                        GameCore::Map::Terrain::Builder & kTerrainBuilder =
                            GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
                        GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::EditMap();
                        GameCore::Map::Plot::Instance * const pkFeaturePlot =
                            pkMap->EditPlot(pkPlot->GetLocation());
                        kTerrainBuilder.SetFeatureType(pkFeaturePlot, eFeature,
                            static_cast<GameCore::DirectionTypes>(-1));
                    }
                    kFeatureManager.AddPlotYield(iPlotIndex,
                        static_cast<GameCore::YieldTypes>(pkYieldInfo->GetCollectionIndex()), pkYield->GetAmount());
                } else {
                    kFeatureManager.AddPlotYield(iPlotIndex,
                        static_cast<GameCore::YieldTypes>(pkYieldInfo->GetCollectionIndex()), pkYield->GetAmount());
                }

                ++iFertilityAdded;
                if (eastl::find(aEnhancedTiles.begin(), aEnhancedTiles.end(), iPlotIndex) == aEnhancedTiles.end()) {
                    aEnhancedTiles.push_back(iPlotIndex);
                }
            }
        }

        for (const GameCore::Definition::RandomEvent_Damage * const pkDamage : pkEvent->GetDamageCollection()) {
            if (pkDamage->GetMinTurn().IsValid()) {
                if (iCurrentTurn - kOneOff.m_iStartTurn < pkDamage->GetMinTurn().Get()) {
                    continue;
                }
            }
            if (pkDamage->GetMaxTurn().IsValid()) {
                if (iCurrentTurn - kOneOff.m_iStartTurn > pkDamage->GetMaxTurn().Get()) {
                    continue;
                }
            }
            int iPercentChance = pkDamage->GetPercentage();
            if (pkDamage->GetCoastalLowlandPercentage().IsValid()) {
                if (GameCore::Map::Terrain::Manager::Get().GetCoastalLowlandType(iPlotIndex) !=
                    static_cast<GameCore::CoastalLowlandTypes>(-1)) {
                    iPercentChance = pkDamage->GetCoastalLowlandPercentage().Get();
                }
            }
            if (iPercentChance > GameCore::Context::Globals::GetGame()->GetRandNum(100, "Pillage Improvement Chance")) {
                kRandomEvents.DealEventDamage(pkDamage->GetCollectionIndex(), iPlotIndex, allDamageDealt);
            }
        }

        for (const GameCore::Definition::RandomEvent_ImprovementPlacement * const pkPlacement :
             kPlacementDefinitions) {
            if (pkPlacement->GetRandomEventTypeHash() != pkEvent->GetRandomEventTypeHash()) {
                continue;
            }
            const GameCore::Definition::Improvement * const pkImprovement =
                GameCore::Definitions::GetImprovementDefinitions().Find(pkPlacement->GetImprovementTypeHash());
            if (pkImprovement == nullptr) {
                continue;
            }
            GameCore::Map::Improvement::Builder & kImprovementBuilder =
                GameCore::Context::Globals::EditMap()->GetImprovementBuilder();
            GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::EditMap();
            GameCore::Map::Plot::Instance * const pkPlot = pkMap->EditPlot(iPlotIndex);
            kImprovementBuilder.SetImprovementType(
                pkPlot, static_cast<GameCore::ImprovementTypes>(pkImprovement->GetCollectionIndex()),
                static_cast<GameCore::PlayerTypes>(-1), static_cast<GameCore::DirectionTypes>(-1), false);
            ++iFertilityAdded;
            break;
        }
    }

    allDamageDealt.SendSignal(kOneOff.GetType());
    for (GameCore::PlayerTypes ePlayer : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        iTilesDamaged += allDamageDealt.GetAffectedTilesCount(ePlayer);
        iPopLost += allDamageDealt.GetKilledPopCount(ePlayer);
        iUnitsLost += allDamageDealt.GetKilledUnitsCount(ePlayer);
    }

    if (aEnhancedTiles.size() != 0) {
        GameCore::Interfaces::ILogFile1 * const pkLog =
            GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
        if (pkLog != nullptr) {
            ::String::Basic szLogMessage;
            szLogMessage.Reserve(0x80);
            szLogMessage.Format("%d, ENHANCED TILES, At plot: %d, ", iCurrentTurn, kOneOff.GetPlots()[0]);
            ::String::Basic szPlot;
            szPlot.Reserve(6);
            for (const int iPlotIndex : aEnhancedTiles) {
                szPlot.Format("%d,", iPlotIndex);
                szLogMessage += szPlot;
            }
            pkLog->Message(szLogMessage.c_str());
        }
    }
}

// Linux XP2 RVA 0x2972150
void Manager::InitializeLists() {
    m_kValues.EditValues().InitializeLists();
}

// Linux XP2 RVA 0x2972300
void Manager::DoActiveOneOffs() {
    eastl::vector<GameCore::OneOffID, eastl::allocator> aActiveOneOffs(EditValues().m_aActiveOneOffs);
    int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    for (GameCore::OneOffID kEventID : aActiveOneOffs) {
        GameCore::Game::Climate::OneOff * pOneOff = m_kValues.EditOneOffByID(kEventID);
        if (pOneOff != nullptr) {
            GameCore::Game::Climate::OneOff kOneOff(*pOneOff);
            const GameCore::Definition::RandomEvent * pEventDef =
                GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kOneOff.GetType()));
            if (pEventDef != nullptr) {
                if (pEventDef->GetDuration() + kOneOff.m_iStartTurn > iTurn) {
                    int iTilesDamaged = 0;
                    int iPopLost = 0;
                    int iFertilityAdded = 0;
                    int iUnitsLost = 0;
                    ApplyOneOffEffects(kOneOff, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
                    SendNotification(kOneOff, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);
                } else {
                    m_kValues.SetOneOffInactive(kEventID);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x29722a0
void Manager::ContinueEvents() {
    if (Manager::Get().GetDroughtModel().HaveActiveDrought()) {
        Manager::Edit().CheckForEndingDroughts();
    }
    if (Manager::Get().GetStormModel().HaveActiveStorm()) {
        Manager::Edit().MoveActiveStorms();
    }
    DoActiveOneOffs();
}

// Linux XP2 RVA 0x2971c10
void Manager::CheckForEndingDroughts() {
    eastl::vector<GameCore::DroughtID, eastl::allocator> aActiveDroughts(EditValues().m_aActiveDroughts);
    const int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    for (GameCore::DroughtID kDroughtID : aActiveDroughts) {
        GameCore::Game::Climate::Drought * const pkDrought = m_kValues.EditDroughtByID(kDroughtID);
        if (pkDrought == nullptr || iTurn < pkDrought->m_iEndTurn) {
            continue;
        }

        const GameCore::Definition::RandomEvent * const pkEvent =
            GameCore::Definitions::GetRandomEventDefinitions().Find(
                static_cast<uint>(pkDrought->m_eDroughtType));
        const int iCurrentLocation = pkDrought->GetTurnEndPlot();
        if (pkEvent != nullptr && iCurrentLocation >= 0) {
            const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
            const GameCore::Map::Plot::Instance * const pkPlot = pkMap->GetPlot(iCurrentLocation);
            const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
            Localization::String szMessage;
            Localization::String szSummary;
            {
                const Localization::String kMessage =
                    Localization::Lookup("LOC_NOTIFICATION_DROUGHT_CLEARED_MESSAGE");
                szMessage = kMessage;
            }
            {
                const Localization::String kSummary =
                    Localization::Lookup("LOC_NOTIFICATION_DROUGHT_CLEARED_SUMMARY");
                szSummary = kSummary;
            }
            szSummary << pkEvent->GetName() << pkDrought->m_szName.c_str();

            for (GameCore::Player::Instance * const & pkPlayer :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                const GameCore::PlayerTypes ePlayer = pkPlayer->GetID();
                if (GetDroughtModel().IsDroughtRevealed(*pkDrought, ePlayer)) {
                    GameCore::Reporting::Notification::Type kType(0x14d54449);
                    GameCore::Reporting::Notification::Send(ePlayer, kType, kLocation,
                                                            szMessage, szSummary);
                }
            }
        }

        m_kValues.SetDroughtInactive(kDroughtID);
        if (!GameCore::Context::Globals::IsGenerating()) {
            GameCore::Reporting::Event::Type kEvent(0xa5168c8e);
            GameCore::Reporting::Value kDrought(0x57c6ed, kDroughtID.GetID());
            const GameCore::PlotCoord kLocation =
                GameCore::Map::GetInstance().GetPlotXY(pkDrought->GetTurnEndPlot());
            GameCore::Reporting::Value kPlot(0x8c468e3c, kLocation);
            const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
            const GameCore::Map::Player::Visibility::Instance & kPlayerVisibility =
                pkMap->GetPlayerVisibility().GetVisibility(GameCore::Context::Globals::GetLocalObserver());
            GameCore::Reporting::Value kVisibility(0xf36f4928,
                static_cast<int>(kPlayerVisibility.GetRevealedState(kLocation)));
            GameCore::Reporting::Event::Send(kEvent, kDrought, kPlot, kVisibility);
        }
    }
}

// Linux XP2 RVA 0x2970a50
void Manager::MoveActiveStorms() {
    GameCore::Game::Climate::PlotIndexVector aMovesMade;
    eastl::vector<GameCore::StormID, eastl::allocator> aActiveStorms(EditValues().m_aActiveStorms);
    for (GameCore::StormID kStormID : aActiveStorms) {
        aMovesMade.clear();
        GameCore::Game::Climate::Storm * const pkStorm = m_kValues.EditStormByID(kStormID);
        if (pkStorm == nullptr) {
            continue;
        }
        const GameCore::Definition::RandomEvent * const pkEvent =
            GameCore::Definitions::GetRandomEventDefinitions().Find(
                static_cast<uint>(pkStorm->m_eStormType));
        GameCore::Game::PossibleEvent kEvent;
        kEvent.m_eRandomEvent = pkStorm->m_eStormType;
        kEvent.m_eSeverity = pkStorm->m_eSeverity;
        if (pkEvent == nullptr) {
            continue;
        }

        int iTilesDamaged = 0;
        int iPopLost = 0;
        int iFertilityAdded = 0;
        int iUnitsLost = 0;
        int iMovementPoints = pkEvent->GetMovement();
        const int iDuration = pkEvent->GetDuration();
        const int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        const int iElapsedTurns = iTurn + 1 - pkStorm->m_iStartTurn;
        const int iTurnStrength = iElapsedTurns >= iDuration ? 50 : 100;
        int iMoveToPlot = GetNextStormPlot(kEvent, pkStorm->m_iCurrentPlot, iMovementPoints);
        while (iMoveToPlot != -1) {
            pkStorm->m_iCurrentPlot = iMoveToPlot;
            ApplyStormEffects(*pkStorm, iTurnStrength, iTilesDamaged, iPopLost,
                              iUnitsLost, iFertilityAdded);
            aMovesMade.push_back(iMoveToPlot);
            iMoveToPlot = GetNextStormPlot(kEvent, pkStorm->m_iCurrentPlot, iMovementPoints);
        }
        const int iNewStormPlot = pkStorm->m_iCurrentPlot;
        pkStorm->m_aTurnEndPlots.push_back(iNewStormPlot);
        pkStorm->m_eCurrentDirection = GetStormDirection(iNewStormPlot);
        SendNotification(*pkStorm, iTilesDamaged, iPopLost, iUnitsLost, iFertilityAdded);

        eastl::vector<GameCore::Game::HistoricalEvent *, eastl::allocator> pkEvents =
            GameCore::Game::RandomEvents::Edit().GetEventsForTurn(pkStorm->m_iStartTurn);
        for (GameCore::Game::HistoricalEvent * const pkHistoricalEvent : pkEvents) {
            if (pkHistoricalEvent->m_eRandomEvent == pkStorm->m_eStormType &&
                pkHistoricalEvent->m_iStartPlot == pkStorm->m_iStartPlot) {
                pkHistoricalEvent->m_iCurrentPlot = pkStorm->m_iCurrentPlot;
                pkHistoricalEvent->m_eCurrentDirection = pkStorm->m_eCurrentDirection;
                pkHistoricalEvent->m_iTilesDamaged += iTilesDamaged;
                pkHistoricalEvent->m_iPopLost += iPopLost;
                pkHistoricalEvent->m_iUnitsLost += iUnitsLost;
                pkHistoricalEvent->m_iFertilityAdded += iFertilityAdded;
                break;
            }
        }

        Data::TypedVariantVectorMap kParams;
        kParams.SetVariant(0xa1e5a149, 0);
        kParams.SetVariant(0x57c6ed, kStormID.GetID());
        const GameCore::Map::Instance * const pkMap = GameCore::Context::Globals::GetMap();
        const GameCore::Map::Player::Visibility::Instance & kPlayerVisibility =
            pkMap->GetPlayerVisibility().GetVisibility(GameCore::Context::Globals::GetLocalObserver());
        kParams.SetVariant(0xd6fcf3e4,
            static_cast<int>(kPlayerVisibility.GetRevealedState(pkStorm->m_iCurrentPlot)));
        kParams.SetVariant(0x0b9e7c29, aMovesMade.data(), static_cast<uint>(aMovesMade.size()));
        const GameCore::PlotCoord kLocation = GameCore::Map::GetInstance().GetPlotXY(pkStorm->m_iCurrentPlot);
        kParams.SetVariant(0x8c468e3c, kLocation,
                           Data::VariantValueType::dvt_Coord2DInt32, 0x01000000);
        GameCore::Reporting::Event::Send(0x21e62149, kParams);

        if (iElapsedTurns >= iDuration) {
            m_kValues.SetStormInactive(kStormID);
            GameCore::Reporting::Event::Type kEventType(0xfee911d7);
            GameCore::Reporting::Value kStorm(0x57c6ed, kStormID.GetID());
            GameCore::Reporting::Value kPlot(0x8c468e3c, kLocation);
            GameCore::Reporting::Event::Send(kEventType, kStorm, kPlot);
        }

        GameCore::Interfaces::ILogFile1 * const pkLog =
            GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
        if (pkLog != nullptr && pkLog->IsEnabled()) {
            ::String::Basic szLogMessage;
            szLogMessage.Reserve(0x80);
            szLogMessage.Format("%d, STORM MOVEMENT, ", iTurn);
            for (const int iIndex : aMovesMade) {
                ::String::Basic szPlot;
                szPlot.Reserve(6);
                szPlot.Format("%d,", iIndex);
                szLogMessage += szPlot;
            }
            pkLog->Message(szLogMessage.c_str());
        }
    }
}

// Linux XP2 RVA 0x29712d0
bool Manager::IsTerrainValid(GameCore::Game::PossibleEvent & kEvent, GameCore::TerrainTypes eTerrain) const {
    return IsTerrainValid(kEvent.m_eRandomEvent, eTerrain);
}

// Linux XP2 RVA 0x296d790
bool Manager::IsTerrainValid(GameCore::RandomEventTypes eEventType, GameCore::TerrainTypes eTerrain) const {
    const auto & randomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto & terrains = GameCore::Definitions::GetTerrainDefinitions();
    const GameCore::Definition::RandomEvent * pkEvent = randomEvents.Find(static_cast<uint>(eEventType));
    if (pkEvent == nullptr) {
        return false;
    }
    const auto & terrainCollection = pkEvent->GetTerrainCollection();
    for (const GameCore::Definition::RandomEvent_Terrain * pEventTerrain : terrainCollection) {
        const GameCore::Definition::Terrain * pkTerrain = terrains.Find(pEventTerrain->GetTerrainTypeHash());
        if (pkTerrain != nullptr && pkTerrain->GetCollectionIndex() == static_cast<uint>(eTerrain)) {
            return true;
        }
    }
    return terrainCollection.GetCount() == 0;
}

// Linux XP2 RVA 0x29718e0
bool Manager::IsFeatureValid(GameCore::Game::PossibleEvent & kEvent, GameCore::FeatureTypes eFeature) const {
    return IsFeatureValid(kEvent.m_eRandomEvent, eFeature);
}

// Linux XP2 RVA 0x29718f0
bool Manager::IsFeatureValid(GameCore::RandomEventTypes eEventType, GameCore::FeatureTypes eFeature) const {
    const auto & randomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto & features = GameCore::Definitions::GetFeatureDefinitions();
    const GameCore::Definition::RandomEvent * pkEvent = randomEvents.Find(static_cast<uint>(eEventType));
    if (pkEvent == nullptr) {
        return false;
    }
    bool foundany = false;
    for (const GameCore::Definition::RandomEvent_Feature * pEventFeature : GameCore::Definitions::GetRandomEvent_FeatureDefinitions()) {
        if (pEventFeature->GetRandomEventTypeHash() != pkEvent->GetTypeHash()) {
            continue;
        }
        foundany = true;
        const GameCore::Definition::Feature * pkFeature = features.Find(pEventFeature->GetFeatureTypeHash());
        if (pkFeature != nullptr && pkFeature->GetCollectionIndex() == static_cast<uint>(eFeature)) {
            return true;
        }
    }
    return !foundany;
}

// Linux XP2 RVA 0x296ece0
bool Manager::IsValidDroughtTile(GameCore::RandomEventTypes eEventType,
                                 const GameCore::Map::Plot::Instance * pkCandidatePlot) const {
    if (pkCandidatePlot->GetFeatureType() != static_cast<GameCore::FeatureTypes>(-1) ||
        pkCandidatePlot->IsRiver() || pkCandidatePlot->IsCoastalLand(-1) ||
        !IsTerrainValid(eEventType, pkCandidatePlot->GetTerrainType())) {
        return false;
    }
    return !GetStormModel().HasHexSufferedStorm(pkCandidatePlot->GetIndex());
}

// Linux XP2 RVA 0x296f7c0
bool Manager::IsValidOneOffTile(GameCore::RandomEventTypes eEventType,
                                const GameCore::Map::Plot::Instance * pkCandidatePlot) const {
    const GameCore::Definition::RandomEvent * pkEvent =
        GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(eEventType));
    if (pkEvent == nullptr) {
        return false;
    }
    if (pkEvent->IsAvoidTerritory() &&
        pkCandidatePlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        return false;
    }
    if (pkEvent->IsTargetCities() && !pkCandidatePlot->GetCityAttributes().IsCity()) {
        return false;
    }
    if (!IsTerrainValid(eEventType, pkCandidatePlot->GetTerrainType()) ||
        !IsFeatureValid(eEventType, pkCandidatePlot->GetFeatureType())) {
        return false;
    }
    return !pkCandidatePlot->IsImpassable();
}

// Linux XP2 RVA 0x296f010
GameCore::Game::Climate::PlotIndexVector Manager::ComputeDroughtPlots(
    GameCore::Game::Climate::Drought & kDrought) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    GameCore::Game::Climate::PlotIndexVector vThrowaway;
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(kDrought.GetCurrentPlot());
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const GameCore::Definition::RandomEvent * pkEvent =
        pRandomEvents.Find(static_cast<uint>(kDrought.m_eDroughtType));
    if (pkPlot != nullptr && pkEvent != nullptr) {
        int iHexes = pkEvent->GetHexes();
        FindRequiredTilesAroundPlot(pkPlot, static_cast<uint>(iHexes),
            [this, &kDrought](const GameCore::Map::Plot::Instance * pkCandidatePlot) {
                return IsValidDroughtTile(kDrought.m_eDroughtType, pkCandidatePlot);
            }, vThrowaway);
    }
    return vThrowaway;
}

// Linux XP2 RVA 0x296f9c0
GameCore::Game::Climate::PlotIndexVector Manager::ComputeOneOffPlots(
    const GameCore::Game::Climate::OneOff & kOneOff, int iPlotIndex) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    GameCore::Game::Climate::PlotIndexVector vThrowaway;
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const GameCore::Definition::RandomEvent * pkEvent =
        pRandomEvents.Find(static_cast<uint>(kOneOff.m_eEventType));
    if (pkEvent->IsGlobal()) {
        int iPlotCount = pkMap->GetPlotCount();
        for (int intPlotIndex = 0; intPlotIndex < iPlotCount; ++intPlotIndex) {
            vThrowaway.push_back(intPlotIndex);
        }
    } else if (pkPlot != nullptr && pkEvent != nullptr) {
        int iHexes = pkEvent->GetHexes();
        FindRequiredTilesAroundPlot(pkPlot, static_cast<uint>(iHexes),
            [this, &kOneOff](const GameCore::Map::Plot::Instance * pkCandidatePlot) {
                return IsValidOneOffTile(kOneOff.m_eEventType, pkCandidatePlot);
            }, vThrowaway);
    }
    return vThrowaway;
}

// Linux XP2 RVA 0x296d9a0
GameCore::DirectionTypes Manager::GetStormDirection(int iCurrentLocation) {
    GameCore::DirectionTypes eReturnValue;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iCurrentLocation);
    GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1> kPotentialMoveDirections;
    int iStormLatitude = pkMap->GetPlotLatitude(pkPlot->GetX(), pkPlot->GetY());
    const auto & pWinds = GameCore::Definitions::GetPrevailingWindDefinitions();
    for (const GameCore::Definition::PrevailingWind * const & kWind : pWinds) {
        GameCore::DirectionTypes eDirection = GameCore::Definition::Utility::NameToDirectionType(
            GameCore::Utilities::MakeHash(kWind->GetDirectionType()));
        if (kWind->GetMinimumLatitude() <= iStormLatitude && kWind->GetMaximumLatitude() >= iStormLatitude) {
            kPotentialMoveDirections.push_back(eDirection, kWind->GetWeight());
        }
    }
    if (kPotentialMoveDirections.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        eReturnValue = kPotentialMoveDirections.ChooseByWeight(&fcn, "Storm Direction Preview");
    } else {
        eReturnValue = static_cast<GameCore::DirectionTypes>(-1);
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x29712e0
int Manager::ScoreStormPlot(GameCore::Game::PossibleEvent & kEvent,
                            const GameCore::Map::Plot::Instance * pkCandidatePlot,
                            int iRequiredTiles, int iSpacing) const {
    GameCore::Game::Climate::PlotIndexVector vThrowaway;
    int iScore = FindRequiredTilesAroundPlot(pkCandidatePlot, static_cast<uint>(iRequiredTiles),
        [this, &kEvent](const GameCore::Map::Plot::Instance * pkPlot) {
            return IsTerrainValid(kEvent.m_eRandomEvent, pkPlot->GetTerrainType());
        }, vThrowaway) ? iSpacing + 1 : 0;
    if (iScore > 0) {
        int iDistance = GetStormModel().GetPreviousStormDistanceFromPlot(pkCandidatePlot->GetIndex());
        iScore += iDistance >= iSpacing ? 0 : iDistance - iSpacing;
    }
    return iScore;
}

// Linux XP2 RVA 0x2972030
int Manager::ScoreDroughtPlot(GameCore::Game::PossibleEvent & kEvent,
                              const GameCore::Map::Plot::Instance * pkCandidatePlot,
                              int iRequiredTiles, int iSpacing) const {
    GameCore::Game::Climate::PlotIndexVector vThrowaway;
    int iScore = FindRequiredTilesAroundPlot(pkCandidatePlot, static_cast<uint>(iRequiredTiles),
        [this, &kEvent](const GameCore::Map::Plot::Instance * pkPlot) {
            return IsValidDroughtTile(kEvent.m_eRandomEvent, pkPlot);
        }, vThrowaway) ? iSpacing + 1 : 0;
    if (iScore > 0) {
        int iDistance = GetDroughtModel().GetPreviousDroughtDistanceFromPlot(pkCandidatePlot->GetIndex());
        iScore += iDistance >= iSpacing ? 0 : iDistance - iSpacing;
    }
    return iScore;
}

// Linux XP2 RVA 0x2972170
int Manager::ScoreOneOffPlot(const GameCore::Game::PossibleEvent & kEvent,
                             const GameCore::Map::Plot::Instance * pkCandidatePlot,
                             int iRequiredTiles, int) const {
    GameCore::Game::Climate::PlotIndexVector vThrowaway;
    return FindRequiredTilesAroundPlot(pkCandidatePlot, static_cast<uint>(iRequiredTiles),
        [this, &kEvent](const GameCore::Map::Plot::Instance * pkPlot) {
            return IsValidOneOffTile(kEvent.m_eRandomEvent, pkPlot);
        }, vThrowaway);
}

// Linux XP2 RVA 0x296d840
int Manager::ChooseStormStartPlot(GameCore::Game::PossibleEvent & kEvent) {
    GameCore::Utilities::WeightedVector<int, 1> kPotentialStartPlots;
    const auto& pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto* pkEvent = pRandomEvents.Find(static_cast<uint>(kEvent.m_eRandomEvent));
    // XP2 reads iHexes at 0x296d876, then queries the event again for the radius.
    [[maybe_unused]] int iHexes = pkEvent->GetHexes();
    int iRequiredTiles = 2;
    if (pkEvent->GetHexes() <= 18) {
        iRequiredTiles = pkEvent->GetHexes() > 2;
    }
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    int iPlotCount = pkMap->GetPlotCount();
    for (int iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
        int iSpacing = pkEvent->GetSpacing();
        int iWeight = ScoreStormPlot(kEvent, pkPlot, iRequiredTiles, iSpacing);
        if (iWeight > 0) {
            kPotentialStartPlots.push_back(iPlotIndex, iWeight);
        }
    }
    if (kPotentialStartPlots.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        int iChosenPlot = kPotentialStartPlots.ChooseAtRandom(&fcn, "Pick Storm Start Plot");
        return iChosenPlot;
    }
    return -1;
}

// Linux XP2 RVA 0x296ed60
int Manager::ChooseDroughtStartPlot(GameCore::Game::PossibleEvent & kEvent) {
    GameCore::Utilities::WeightedVector<int, 1> kPotentialStartPlots;
    const auto& pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto* pkEvent = pRandomEvents.Find(static_cast<uint>(kEvent.m_eRandomEvent));
    int iRequiredTiles = pkEvent->GetHexes();
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    int iPlotCount = pkMap->GetPlotCount();
    for (int iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
        int iSpacing = pkEvent->GetSpacing();
        int iWeight = ScoreDroughtPlot(kEvent, pkPlot, iRequiredTiles, iSpacing);
        if (iWeight > 0) {
            kPotentialStartPlots.push_back(iPlotIndex, iWeight);
        }
    }
    if (kPotentialStartPlots.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        int iChosenPlot = kPotentialStartPlots.ChooseAtRandom(&fcn, "Pick Drought Start Plot");
        return iChosenPlot;
    }
    return -1;
}

// Linux XP2 RVA 0x296f860
int Manager::ChooseOneOffStartPlot(const GameCore::Game::PossibleEvent & kEvent) const {
    GameCore::Utilities::WeightedVector<int, 1> kPotentialStartPlots;
    const auto& pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const auto* pkEvent = pRandomEvents.Find(static_cast<uint>(kEvent.m_eRandomEvent));
    if (!pkEvent->IsGlobal()) {
        int iRequiredTiles = pkEvent->GetHexes();
        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        int iPlotCount = pkMap->GetPlotCount();
        for (int iPlotIndex = 0; iPlotIndex < iPlotCount; ++iPlotIndex) {
            const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
            int iSpacing = pkEvent->GetSpacing();
            int iWeight = ScoreOneOffPlot(kEvent, pkPlot, iRequiredTiles, iSpacing);
            if (iWeight > 0) {
                kPotentialStartPlots.push_back(iPlotIndex, iWeight);
            }
        }
        if (kPotentialStartPlots.size() > 0) {
            GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
                &GameCore::Game::Instance::GetRandNum);
            int iChosenPlot = kPotentialStartPlots.ChooseAtRandom(&fcn, "Pick One Off Start Plot");
            return iChosenPlot;
        }
        return -1;
    }
    return 0;
}

// Linux XP2 RVA 0x29713c0
bool Manager::FindRequiredTilesAroundPlot(
    const GameCore::Map::Plot::Instance * pkPlot, uint iRequiredTiles,
    std::function<bool (const GameCore::Map::Plot::Instance *)> f_ValidateSingleTile,
    GameCore::Game::Climate::PlotIndexVector & kFoundTiles) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    kFoundTiles.clear();
    kFoundTiles.reserve(iRequiredTiles);
    if (!f_ValidateSingleTile(pkPlot)) {
        kFoundTiles.clear();
        return false;
    }
    if (iRequiredTiles == 0) {
        kFoundTiles.clear();
        return false;
    }
    if (iRequiredTiles == 1) {
        kFoundTiles.push_back(pkPlot->GetIndex());
        return true;
    }
    float fRadius = std::sqrt(12.0f * static_cast<float>(iRequiredTiles) - 3.0f) / 6.0f + 0.5f;
    uint iRadius = static_cast<uint>(std::floor(fRadius));
    eastl::vector<bool, eastl::allocator> aEligibleTiles;
    auto fProcessInnerTile = [&aEligibleTiles, &kFoundTiles, &f_ValidateSingleTile](
        const GameCore::Map::Plot::Instance * pkCandidatePlot) {
        bool bEligible = f_ValidateSingleTile(pkCandidatePlot);
        aEligibleTiles.push_back(bEligible);
        if (bEligible) {
            kFoundTiles.push_back(pkCandidatePlot->GetIndex());
        }
    };
    pkMap->IterateNeighbors(pkPlot, iRadius - 1, fProcessInnerTile);
    uint iInnerTileCount = 3 * iRadius * (iRadius - 1) + 1;
    bool bAllInnerTilesEligible = true;
    if (aEligibleTiles.size() == iInnerTileCount) {
        for (bool bEligible : aEligibleTiles) {
            if (!bEligible) {
                bAllInnerTilesEligible = false;
                break;
            }
        }
    } else {
        bAllInnerTilesEligible = false;
    }
    if (!bAllInnerTilesEligible || kFoundTiles.size() != iInnerTileCount) {
        kFoundTiles.clear();
        return false;
    }
    if (iRequiredTiles == iInnerTileCount) {
        return true;
    }
    eastl::vector<bool, eastl::allocator> aOuterEligibility;
    eastl::vector<int, eastl::allocator> aRingTiles;
    auto fProcessOuterTile = [&aOuterEligibility, &aRingTiles, &f_ValidateSingleTile](
        const GameCore::Map::Plot::Instance * pkCandidatePlot) {
        const bool bEligible = f_ValidateSingleTile(pkCandidatePlot);
        aOuterEligibility.push_back(bEligible);
        aRingTiles.push_back(pkCandidatePlot->GetIndex());
    };
    pkMap->IterateRingClockwise(pkPlot, iRadius, fProcessOuterTile);
    if (aOuterEligibility.size() != 6 * iRadius) {
        kFoundTiles.clear();
        return false;
    }
    uint iNeededOuterTiles = iRequiredTiles - iInnerTileCount;
    GameCore::Game::Climate::PlotIndexVector aCurrentRun;
    GameCore::Game::Climate::PlotIndexVector aPrefix;
    for (uint i = 0; i < aOuterEligibility.size(); ++i) {
        if (!aOuterEligibility[i]) {
            aCurrentRun.clear();
        } else {
            if (aCurrentRun.size() == i) {
                aPrefix.push_back(aRingTiles[i]);
            }
            aCurrentRun.push_back(aRingTiles[i]);
            if (aCurrentRun.size() == iNeededOuterTiles) {
                break;
            }
        }
    }
    if (aCurrentRun.size() == iNeededOuterTiles) {
        kFoundTiles.insert(kFoundTiles.end(), aCurrentRun.begin(), aCurrentRun.end());
        return true;
    }
    if (aCurrentRun.size() + aPrefix.size() >= iNeededOuterTiles &&
        iInnerTileCount + aCurrentRun.size() < iRequiredTiles && !aPrefix.empty()) {
        kFoundTiles.insert(kFoundTiles.end(), aCurrentRun.begin(), aCurrentRun.end());
        kFoundTiles.push_back(aPrefix.front());
        return true;
    }
    kFoundTiles.clear();
    return false;
}

// Linux XP2 RVA 0x296c4c0
int Manager::GetFloodBarrierCostMultiplier(const GameCore::City::Instance * pkCity,
                                           int iMultiplierPerTile,
                                           int iMultiplierPerSeaLevel) const {
    int iReturnValue = 0;
    if (iMultiplierPerTile > 0) {
        int iNumLowlandTiles = 0;
        GameCore::Player::CityID kCityID = pkCity->GetComponentID();
        GameCore::Map::Terrain::CoastalLowlandDataHandler & kCoastalLowlands =
            GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
        auto countLowland = [kCityID, &iNumLowlandTiles](GameCore::PlotCoord kLocation) {
            const GameCore::Map::Plot::Instance * pkPlot =
                GameCore::Map::GetInstance().GetPlot(kLocation);
            if (pkPlot != nullptr && pkPlot->GetCityAttributes().GetOwningCity() == kCityID &&
                GameCore::Map::Terrain::Manager::Get().GetCoastalLowlandType(pkPlot->GetIndex()) !=
                    static_cast<GameCore::CoastalLowlandTypes>(-1)) {
                ++iNumLowlandTiles;
            }
        };
        kCoastalLowlands.EnumerateCityCoastalLowlands(kCityID, countLowland);
        iReturnValue = iMultiplierPerTile * iNumLowlandTiles;
    }
    int iSeaLevel = GetSeverityForLastSeaLevelEvent() + 1;
    iReturnValue = iSeaLevel * iReturnValue * iMultiplierPerSeaLevel;
    return iReturnValue;
}

// Linux XP2 RVA 0x29710f0
int Manager::GetNextStormPlot(GameCore::Game::PossibleEvent & kEvent,
                              int iCurrentLocation, int & iMovesRemaining) {
    int iMoveToLocation = -1;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iCurrentLocation);
    GameCore::Utilities::WeightedVector<int, 1> kPotentialMovePlots;
    int iStormLatitude = pkMap->GetPlotLatitude(pkPlot->GetX(), pkPlot->GetY());
    const auto & pWinds = GameCore::Definitions::GetPrevailingWindDefinitions();
    for (const GameCore::Definition::PrevailingWind * const & kWind : pWinds) {
        GameCore::DirectionTypes eDirection = GameCore::Definition::Utility::NameToDirectionType(
            GameCore::Utilities::MakeHash(kWind->GetDirectionType()));
        if (kWind->GetMinimumLatitude() <= iStormLatitude &&
            kWind->GetMaximumLatitude() >= iStormLatitude) {
            const GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
            const GameCore::Map::Plot::Instance * pkMoveTo =
                pkMap->GetAdjacentPlot(kPlotLocation, eDirection);
            if (pkMoveTo != nullptr) {
                int iPlotIndex = pkMoveTo->GetIndex();
                kPotentialMovePlots.push_back(iPlotIndex, kWind->GetWeight());
            }
        }
    }
    if (kPotentialMovePlots.size() > 0) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        iMoveToLocation = kPotentialMovePlots.ChooseByWeight(&fcn, "Storm Direction");
        const GameCore::Map::Plot::Instance * pkMoveTo = pkMap->GetPlot(iMoveToLocation);
        int iMoveCost = 2 - IsTerrainValid(kEvent, pkMoveTo->GetTerrainType());
        iMovesRemaining -= iMoveCost;
        if (iMovesRemaining < 0) {
            iMoveToLocation = -1;
        }
    }
    return iMoveToLocation;
}

// Linux XP2 RVA 0x2970890
int Manager::PopulatePossibleEvents(GameCore::RealismSettingTypes eRealism,
                                    GameCore::RandomEventTypes eEvent, float fOccurrences,
                                    GameCore::Game::PossibleEventList * pkEventList,
                                    GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList,
                                    int & iClimateIncreasedWeight) const {
    int iWeightAllocated = 0;
    int iGameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    const auto & pRandomEvents = GameCore::Definitions::GetRandomEventDefinitions();
    const GameCore::Definition::RandomEvent * pkEvent =
        pRandomEvents.Find(static_cast<uint>(eEvent));
    if (fOccurrences > 0.0f && pkEvent != nullptr) {
        GameCore::Game::PossibleEvent kNewEvent;
        kNewEvent.m_eRandomEvent = eEvent;
        kNewEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(pkEvent->GetSeverity());
        kNewEvent.m_eRiver = static_cast<GameCore::NamedRiverTypes>(-1);
        kNewEvent.m_eVolcano = static_cast<GameCore::NamedVolcanoTypes>(-1);
        kNewEvent.m_eNaturalWonderVolcano = static_cast<GameCore::FeatureTypes>(-1);
        pkEventList->push_back(kNewEvent);
        int iWeight = GetScaledWeightForMap(static_cast<int>(fOccurrences * 10.0f));
        fOccurrences = static_cast<float>(iWeight);
        int iThisClimateBoost = static_cast<int>(
            static_cast<float>(pkEvent->GetChanceIncreasePerDegree()) * fOccurrences *
            GetTemperatureChange());
        iThisClimateBoost /= 100;
        iWeightAllocated = iWeight + iThisClimateBoost;
        GameCore::Game::PossibleEvent * pkMostRecentEvent = &pkEventList->back();
        int iEventIndex = static_cast<int>(pkEventList->size()) - 1;
        pkWeightedList->push_back(iEventIndex, iWeightAllocated);
        iClimateIncreasedWeight += iThisClimateBoost;
    }
    return iWeightAllocated;
}

// Linux XP2 RVA 0x2971a50
GameCore::PlayerTypes Manager::GetStormNearestPlayer(int iPlotIndex) {
    GameCore::PlayerTypes eReturnValue;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
    if (pkPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) &&
        GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).IsMajor()) {
        return pkPlot->GetOwner();
    }
    int iBestDistance = 0x7fffffff;
    GameCore::City::Instance * pkBestCity = nullptr;
    for (GameCore::Player::Instance * const & majorCiv :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        GameCore::City::Instance * pkCity =
            majorCiv->GetCities().FindClosest(pkPlot, false, static_cast<GameCore::PlayerTypes>(-1));
        if (pkCity != nullptr) {
            const GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
            int iDistance = pkMap->GetPlotDistance(kPlotLocation, pkCity->GetLocation());
            if (iDistance < iBestDistance) {
                pkBestCity = pkCity;
                iBestDistance = iDistance;
            }
        }
    }
    if (pkBestCity != nullptr) {
        return pkBestCity->GetOwner();
    }
    GameCore::PlayerTypes eBestPlayer = static_cast<GameCore::PlayerTypes>(-1);
    for (GameCore::Player::Instance * const & majorCiv :
         GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        const GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
        int iDistance = pkMap->GetPlotDistance(
            kPlotLocation, majorCiv->GetStartingValues().GetLocation());
        if (iDistance < iBestDistance) {
            eBestPlayer = majorCiv->GetID();
            iBestDistance = iDistance;
        }
    }
    eReturnValue = eBestPlayer;
    return eReturnValue;
}

// Linux XP2 RVA 0x296fae0
::String::Basic Manager::GetOneOffName(int iPlotIndex) {
    return GetDroughtName(iPlotIndex);
}

// Linux XP2 RVA 0x296daf0
::String::Basic Manager::GetStormName(int iPlotIndex) {
    ::String::Basic szReturnValue;
    GameCore::PlayerTypes ePlayer = GetStormNearestPlayer(iPlotIndex);
    if (ePlayer != GameCore::PlayerTypes::NO_PLAYER) {
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            static_cast<GameCore::Game::Instance *>(GameCore::Context::Globals::GetGame()),
            &GameCore::Game::Instance::GetRandNum);
        GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::EditPlayer(ePlayer);
        szReturnValue = kPlayer.EditNameManager().GetNextCitizenName(
            &fcn, static_cast<GameCore::DiplomaticSourceTypes>(0));
    }
    return szReturnValue;
}

// Linux XP2 RVA 0x296eea0
::String::Basic Manager::GetDroughtName(int iPlotIndex) {
    ::String::Basic szReturnValue;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iPlotIndex);
    int iBestDistance = 0x7fffffff;
    GameCore::City::Instance * pkBestCity = nullptr;
    for (GameCore::Player::Instance * const & player : GameCore::Player::Manager::GetInstance().GetAlive()) {
        GameCore::City::Instance * pkCity =
            player->GetCities().FindClosest(pkPlot, false, static_cast<GameCore::PlayerTypes>(-1));
        if (pkCity != nullptr) {
            const GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
            int iDistance = pkMap->GetPlotDistance(kPlotLocation, pkCity->GetLocation());
            if (iDistance < iBestDistance) {
                pkBestCity = pkCity;
                iBestDistance = iDistance;
            }
        }
    }
    if (pkBestCity != nullptr) {
        szReturnValue = pkBestCity->GetName();
    } else if (pkPlot->GetContinentType() != static_cast<GameCore::ContinentTypes>(-1)) {
        const auto & pContinents = GameCore::Definitions::GetContinentDefinitions();
        const GameCore::Definition::Continent * pkContinent =
            pContinents.Find(static_cast<uint>(pkPlot->GetContinentType()));
        if (pkContinent != nullptr) {
            szReturnValue = pkContinent->GetDescription();
        }
    }
    return szReturnValue;
}

// Linux XP2 RVA 0x2730900
const GameCore::Game::Climate::ClimateDataModel & Manager::GetClimateModel() const { return m_kValues; }

// Linux XP2 RVA 0x29746f0
float Manager::GetTemperatureChange() const {
    return m_kValues.GetTemperatureChange();
}

// Linux XP2 RVA 0x2974ab0
bool Manager::HaltStormFertility() const {
    return m_kValues.HaltStormFertility();
}

// Linux XP2 RVA 0x2a13520
const GameCore::Game::Climate::ResourceModel & Manager::GetResourceModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87b40
const GameCore::Game::Climate::SeaLevelModel & Manager::GetSeaLevelModel() const { return m_kValues; }

// Linux XP2 RVA 0x2c87b90
const GameCore::Game::Climate::AtmosphereModel & Manager::GetAtmosphereModel() const { return m_kValues; }

// Linux XP2 RVA 0x296ae80
const GameCore::Game::Climate::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x296aea0
GameCore::Game::Climate::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x296aec0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x296b0e0
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_kValues.EditValues().Initialize();
}

// Linux XP2 RVA 0x296b110
void Manager::Reset() {
    Manager::Initialize(m_pkParent);
}

// Linux XP2 RVA 0x213d1c0
const GameCore::Game::Climate::StormModel & Manager::GetStormModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x21d5d20
const GameCore::Game::Climate::DroughtModel & Manager::GetDroughtModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x2430380
int Manager::GetClimateChangeLevel() const {
    return m_kValues.GetClimateChangeLevel();
}

// Linux XP2 RVA 0x2974490
int Manager::GetClimateChangeFromRealism() const {
    return m_kValues.GetClimateChangeFromRealism();
}

// Linux XP2 RVA 0x2974420
int Manager::GetClimateChangeForLastSeaLevelEvent() const {
    return m_kValues.GetClimateChangeForLastSeaLevelEvent();
}

// Linux XP2 RVA 0x2974580
void Manager::SetClimateChangeForLastSeaLevelEvent(int iLevel) {
    m_kValues.SetClimateChangeForLastSeaLevelEvent(iLevel);
}

// Linux XP2 RVA 0x2974520
int Manager::GetSeverityForLastSeaLevelEvent() const {
    return m_kValues.GetSeverityForLastSeaLevelEvent();
}

// Linux XP2 RVA 0x2974590
void Manager::SetSeverityForLastSeaLevelEvent(int iLevel) {
    m_kValues.SetSeverityForLastSeaLevelEvent(iLevel);
}

// Linux XP2 RVA 0x2a13500
int Manager::GetTotalCO2Footprint() const {
    return m_kValues.GetTotalCO2Footprint();
}

// Linux XP2 RVA 0x242d2e0
int Manager::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    return m_kValues.GetPlayerCO2Footprint(ePlayer, bLastTurn);
}

// Linux XP2 RVA 0x2939330
int Manager::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.GetPlayerThisTurnCO2(ePlayer);
}

// Linux XP2 RVA 0x2939350
int Manager::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.GetPlayerLastTurnCO2(ePlayer);
}

// Linux XP2 RVA 0x2939390
int Manager::GetLastTurnAverageCO2() const {
    return m_kValues.GetLastTurnAverageCO2();
}

// Linux XP2 RVA 0x2939370
int Manager::GetLastTurnWorstCO2() const {
    return m_kValues.GetLastTurnWorstCO2();
}

// Linux XP2 RVA 0x2df1f60
void Manager::ChangeTilesFlooded(int iDelta) {
    m_kValues.ChangeTilesFlooded(iDelta);
}

// Linux XP2 RVA 0x2df1f80
void Manager::ChangeTilesSubmerged(int iDelta) {
    m_kValues.ChangeTilesSubmerged(iDelta);
}

// Linux XP2 RVA 0x29743f0
int Manager::GetCO2FootprintModifier() const {
    return m_kValues.GetCO2FootprintModifier();
}

// Linux XP2 RVA 0x2974b30
int Manager::GetFertilityRemovalChance() const {
    return m_kValues.GetFertilityRemovalChance();
}

// Linux XP2 RVA 0x2967930
void Manager::PostUnserialize() {
    InitializeLists();
}

} // namespace GameCore::Game::Climate
