#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyCounterspy.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Espionage_Shared.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"

namespace GameCore::Rules::Espionage {

static void AddCityName(Localization::String& summary, const City::Instance* city);

static void AddCityName(Localization::String& summary, const City::Instance* city);

static constexpr int iThreeDieSixProb[] = {
    0, 0, 0, 1, 3, 6, 10, 15, 21, 25, 27, 27, 25, 21, 15, 10, 6, 3, 1
};

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2be61f0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(XP2\Common\Rules_Espionage.cpp)", "XP2/Common/Rules_Espionage.cpp"),
            51, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be6270
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be6280
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0x34668093) return true;
    return false;
}

// Linux XP2 RVA 0x2be62a0
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0x34668093;
}

void Instance::DisplaceSpiesOnAlliance(const City::Instance* city, PlayerTypes ally) {
    if (city && ally != PlayerTypes::NO_PLAYER)
        DisplacePlayerSpiesFromCity(city, ally, EspionageCityDisplacementReasonTypes::DISPLACEMENT_REASON_ALLIANCE);
}

// Linux XP2 RVA 0x2be62b0
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2be62e0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be62f0
void Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2be6300
void Instance::Initialize() { m_uiLastReadVersion = 0; }

} // namespace GameCore::Rules::Espionage

// Linux XP2 RVA 0x2be6310
void GameCore::Rules::Espionage::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Espionage {

// Linux XP2 RVA 0x2be6320
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2be7fc0
static void AddCityName(Localization::String& summary, const City::Instance* city) {
    if (city) {
        summary << city->GetName();
    } else {
        Localization::String unknownCity;
        unknownCity = static_cast<const Localization::String&>(Localization::Lookup("LOC_UI_RELIGION_UNKNOWN_CITY"));
        summary << unknownCity.toUTF8();
    }
}

// Linux XP2 RVA 0x2be6350
GameCore::Rules::EspionageResultTypes Instance::GetEspionageResult(
    UnitOperationTypes operation, Unit::Instance* spy, Unit::Instance* counter) {
    Random::RandomNumberDelegate rndFcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    Utilities::WeightedVector<int, 1> weightedResults;
    ResultsArray results = GetResultsArray(operation, spy, counter, PlotCoord(spy->GetLocation()));
    for (int i = 0; i < 6; ++i) weightedResults.push_back(i, results[static_cast<uint>(i)]);
    return static_cast<Rules::EspionageResultTypes>(
        weightedResults.ChooseByWeight(&rndFcn, "Rolling Espionage Result"));
}

// Linux XP2 RVA 0x2be6620
FixedPoint Instance::GetResultProbability(EspionageResultTypes result, UnitOperationTypes operation,
                                          const Unit::Instance* spy, const Unit::Instance* counter,
                                          const PlotCoord& location) {
    using namespace Unit::Operations::Types;
    switch (Unit::Operations::Manager::Get().GetHandlerHash(operation)) {
    case SPY_GAIN_SOURCES:
    case SPY_LISTENING_POST:
        if (result == EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED) return FixedPoint(1);
        return FixedPoint(0);
    case SPY_ZOMBIFY:
    case SPY_FABRICATE_SCANDAL:
    case SPY_FOMENT_UNREST:
    case SPY_NEUTRALIZE_GOVERNOR:
    case SPY_DISRUPT_ROCKETRY:
    case SPY_RECRUIT_PARTISANS:
    case SPY_STEAL_TECH_BOOST:
    case SPY_BREACH_DAM:
    case SPY_SABOTAGE_PRODUCTION:
    case SPY_GREAT_WORK_HEIST:
    case SPY_SIPHON_FUNDS: {
        auto weights = GetResultsArray(operation, spy, counter, location);
        return FixedPoint(weights[static_cast<uint>(result)] / 216.0f);
    }
    default:
        return FixedPoint(1);
    }
}

// Linux XP2 RVA 0x2be6760
int Instance::GetTimeToComplete(UnitOperationTypes operation, const Unit::Instance* spy) {
    const Definition::UnitOperation* definition =
        Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(operation));
    if (definition) {
        int turns = definition->GetTurns();
        int timeReduction = spy->GetEspionage().GetEspionageTimeReduction(operation);
        const Player::Instance& player = Context::Globals::GetPlayer(spy->GetOwner());
        const PlayerTypes targetPlayer = spy->GetPlot()->GetCityAttributes().GetPlayer();
        if (player.GetCulture().IsDominantOver(targetPlayer))
            timeReduction += Context::Globals::GetParameters()->ESPIONAGE_MISSION_LENGTH_REDUCTION_CULTURAL_DOMINANCE();
        if (timeReduction > 0) turns = (turns * (100 - timeReduction)) / 100;
        return Rules::Economic::Get().AdjustForGameSpeed(turns);
    }
    return 0;
}

// Linux XP2 RVA 0x2be6850
Unit::Instance* Instance::GetCounterSpy(PlotCoord location) {
    PlayerTypes ePlotOwner = PlayerTypes::NO_PLAYER;
    const Map::Plot::Instance * pkPlot = Context::Globals::GetMap()->GetPlot(location);
    if (!pkPlot) {
        return nullptr;
    }
    ePlotOwner = pkPlot->GetOwner();

    if (ePlotOwner != PlayerTypes::NO_PLAYER) {
        const auto & units = Definitions::GetUnitDefinitions();
        Player::Instance & kPlayer = Context::Globals::EditPlayer(ePlotOwner);
        Player::Units & kPlayerUnits = kPlayer.EditUnits();
        for (auto it = kPlayerUnits.Begin(); it != kPlayerUnits.End(); ++it) {
            if (!it->IsDelayedDeath() && units.At(static_cast<uint>(it->GetType()))->IsSpy() && it->GetPlot()) {
                if (it->HasPendingOperations() && it->GetOperationQueue().Front()->eOperation == Unit::Operations::SpyCounterspy::GetOperationType()) {
                    if (Context::Globals::GetMap()->GetPlotDistance(location, it->GetLocation()) <= 1) {
                        return &*it;
                    }
                    if (it->GetEspionage().IsCounterspyEntireCity() && it->GetPlot()->GetCityAttributes().GetOwningCity() == pkPlot->GetCityAttributes().GetOwningCity()) {
                        return &*it;
                    }
                }
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2be6a80
Localization::String Instance::BuildOperationConfirmationText(UnitOperationTypes eOperation,
    Unit::Instance* pkSpy, Localization::String szRewardText) {
    const auto& kOperations = Definitions::GetUnitOperationDefinitions();
    Localization::String szReturnValue;
    const auto* rOperationDef = kOperations.Find(static_cast<uint>(eOperation));
    if (rOperationDef) {
        Localization::String szMissionHeader;
        Localization::String szYield;
        Localization::String szChancesHeader;
        Localization::String szSuccess;
        Localization::String szSuccessEscape;
        Localization::String szFailure;
        Localization::String szFailureEscape;
        Localization::String szCaptured;
        Localization::String szKilled;
        int iPercent;

        const int iTurns = GetTimeToComplete(eOperation, pkSpy);
        ResultsArray aResults = GetResultsArray(eOperation, pkSpy, nullptr, PlotCoord(pkSpy->GetLocation()));

        szMissionHeader = Localization::Lookup("LOC_ESPIONAGE_MISSION_HEADER");
        szMissionHeader << Localization::Lookup(rOperationDef->GetDescription());
        szMissionHeader << iTurns;
        szYield = Localization::Lookup("LOC_ESPIONAGE_OPERATION_YIELD");
        szYield << szRewardText;
        szChancesHeader = Localization::Lookup("LOC_ESPIONAGE_OPERATION_CHANCES");

        // Round each result's share of the 216 possible rolls to a whole percent.
        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED)] * 100 + 108) / 216;
        szSuccess = Localization::Lookup("LOC_ESPIONAGE_SUCCESS");
        szSuccess << iPercent;

        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE)] * 100 + 108) / 216;
        szSuccessEscape = Localization::Lookup("LOC_ESPIONAGE_SUCCESS_ESCAPE");
        szSuccessEscape << iPercent;

        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_FAIL_UNDETECTED)] * 100 + 108) / 216;
        szFailure = Localization::Lookup("LOC_ESPIONAGE_FAILURE");
        szFailure << iPercent;

        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_FAIL_MUST_ESCAPE)] * 100 + 108) / 216;
        szFailureEscape = Localization::Lookup("LOC_ESPIONAGE_FAILURE_ESCAPE");
        szFailureEscape << iPercent;

        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_CAPTURED)] * 100 + 108) / 216;
        szCaptured = Localization::Lookup("LOC_ESPIONAGE_CAPTURED");
        szCaptured << iPercent;

        iPercent = (aResults[static_cast<uint>(EspionageResultTypes::ESPIONAGE_KILLED)] * 100 + 108) / 216;
        szKilled = Localization::Lookup("LOC_ESPIONAGE_KILLED");
        szKilled << iPercent;

        szReturnValue = Localization::Lookup("LOC_ESPIONAGE_CONFIRMATION");
        szReturnValue << szMissionHeader << szYield << szChancesHeader
                      << szSuccess << szSuccessEscape << szFailure << szFailureEscape
                      << szCaptured << szKilled;
    }
    return szReturnValue;
}

// Linux XP2 RVA 0x2be73c0
Rules::EspionageResultTypes Instance::GetEscapeResult(
    Unit::Instance* spy, Unit::Instance* counter, bool police) {
    Random::RandomNumberDelegate rndFcn = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    Utilities::WeightedVector<int, 1> aWeightedResults;
    ResultsArray aResults = GetEscapeResultsArray(spy, counter, police);
    for (int iI = 0; iI < 6; ++iI) {
        aWeightedResults.push_back(iI, aResults[iI]);
    }
    return static_cast<Rules::EspionageResultTypes>(aWeightedResults.ChooseByWeight(&rndFcn, "Rolling Espionage Result"));
}

// Linux XP2 RVA 0x2be75c0
void Instance::JumpToCityCenter(Unit::Instance* spy, UnitOperationTypes operation) {
    if (!spy->GetPlot()) return;
    if (const City::Instance* city = City::CManager::GetCity(
            spy->GetPlot()->GetCityAttributes().GetOwningCity())) {
        const PlotCoord targetLocation = city->GetLocation();
        Unit::Placement::Set(spy, targetLocation, 0, 0);
    } else {
        KillSpy(operation, spy, nullptr);
    }
}

// Linux XP2 RVA 0x2be7b20
void Instance::JumpToDistrict(Unit::Instance* spy, DistrictTypes districtType) {
    if (!spy->GetPlot()) return;
    const City::Instance* city = City::CManager::GetCity(
        spy->GetPlot()->GetCityAttributes().GetOwningCity());
    const District::Instance* district = city ? city->GetDistricts().GetDistrict(districtType, true) : nullptr;
    if (district) {
        const PlotCoord targetLocation = district->GetLocation();
        Unit::Placement::Set(spy, targetLocation, 0, 0);
    } else {
        KillSpy(static_cast<UnitOperationTypes>(-1), spy, nullptr);
    }
}

// Linux XP2 RVA 0x2be7bd0
bool Instance::IsCityCenterContaminated(const City::Instance* city) {
    if (city) {
        const auto& definitions = Definitions::GetDistrictDefinitions();
        const auto* center = definitions.Find(static_cast<uint>(DistrictTypes::DISTRICT_CITY_CENTER));
        if (center && city->GetDistricts().IsContaminated(static_cast<DistrictTypes>(center->GetCollectionIndex())))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2be7c30
bool Instance::IsRequiredDistrictContaminated(const City::Instance* city, DistrictTypes district) {
    if (city) {
        const auto& owner = Context::Globals::GetPlayer(city->GetOwner());
        const auto type = owner.GetDistricts().GetBuildDistrict(district);
        if (city->GetDistricts().IsContaminated(type)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2be7c90
void Instance::AbortMission(UnitOperationTypes operation, Unit::Instance* spy) {
    if (!spy->GetPlot()) return;
    const auto& operationDefinitions = Definitions::GetUnitOperationDefinitions();
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    JumpToCityCenter(spy, static_cast<UnitOperationTypes>(-1));
    Unit::Operations::Manager::Edit().SetActivityType(spy, UnitActivityTypes::ACTIVITY_AWAKE);
    ResetSpyData(spy);
    Reporting::Event::Send(Reporting::Event::Type(0xfa75d2aau, 0u), spy->GetComponentID());
    Reporting::Event::Send(Reporting::Event::Type(0x3b38bbc1u, 0xeed2453fu), spy->GetComponentID());

    Localization::String summary;
    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_ABORTED_SUMMARY");
    summary << spy->GetName();
    const Definition::UnitOperation* definition =
        operationDefinitions.Find(static_cast<uint>(operation));
    if (definition) summary << definition->GetDescription();
    else summary << "";
    Rules::Espionage::AddCityName(summary, city);
    Localization::String message;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_ABORTED_MESSAGE");
    Reporting::Notification::Send(spy->GetOwner(), 0xc50ce99bu,
                                  spy->GetComponentID(), message, summary);
}

// Linux XP2 RVA 0x2be8070
void Instance::ResetFailedSpy(UnitOperationTypes operation, Unit::Instance* spy) {
    if (!spy->GetPlot()) return;
    const auto& operationDefinitions = Definitions::GetUnitOperationDefinitions();
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    JumpToCityCenter(spy, static_cast<UnitOperationTypes>(-1));
    Unit::Operations::Manager::Edit().SetActivityType(spy, UnitActivityTypes::ACTIVITY_AWAKE);
    ResetSpyData(spy);
    Reporting::Event::Send(Reporting::Event::Type(0xfa75d2aau, 0u), spy->GetComponentID());

    Localization::String summary;
    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_FAILED_SUMMARY");
    summary << spy->GetName();
    const Definition::UnitOperation* definition =
        operationDefinitions.Find(static_cast<uint>(operation));
    if (definition) summary << definition->GetDescription();
    else summary << "";
    Rules::Espionage::AddCityName(summary, city);
    Localization::String message;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_MISSION_FAILED_MESSAGE");
    Reporting::Notification::Send(spy->GetOwner(), 0xfb7aadb4u,
                                  spy->GetComponentID(), message, summary);
}

// Linux XP2 RVA 0x2be82d0
void Instance::CaptureSpy(UnitOperationTypes operation, Unit::Instance* spy, Unit::Instance* counter) {
    const auto& operationDefinitions = Definitions::GetUnitOperationDefinitions();
    if (!spy->GetPlot()) return;
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!city) return;
    Player::Instance& capturingPlayer = Context::Globals::GetPlayer(city->GetOwner());
    Player::Instance& spyingPlayer = Context::Globals::GetPlayer(spy->GetOwner());
    const PlotCoord spyLocation = spy->GetLocation();
    capturingPlayer.EditEspionage().AddCapturedSpy(spy);
    spyingPlayer.EditEspionage().MoveSpyOffMap(spy, -1, PlotCoord(-9999, -9999));
    Reporting::Event::Send(Reporting::Event::Type(0x8282be20u, 0x71fac12eu), static_cast<int>(spyingPlayer.GetID()),
                           static_cast<int>(capturingPlayer.GetID()),
                           spyingPlayer.GetEspionage().GetNumSpiesOffMap() - 1);

    Localization::String summary;
    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_CAPTURED_SUMMARY");
    summary << spy->GetName();
    const Definition::UnitOperation* definition = operationDefinitions.Find(static_cast<uint>(operation));
    if (!definition) summary << "";
    else summary << definition->GetDescription();
    summary << city->GetName();
    Localization::String message;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_CAPTURED_MESSAGE");
    Reporting::Notification::Send(spy->GetOwner(), 0xfbfbde2bu,
                                  spyLocation, message, summary);

    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_CAPTURED_SUMMARY");
    summary << Context::Globals::GetPlayer(spy->GetOwner()).GetCivilizationDescription();
    if (!definition) summary << "";
    else summary << definition->GetDescription();
    summary << city->GetName();
    Localization::String counterSpyAddendum("");
    if (counter) {
        Localization::String counterSpyAddendum = Localization::Lookup("LOC_NOTIFICATION_SPY_COUNTERSPY_ASSIST");
        counterSpyAddendum << counter->GetName();
    }
    summary << counterSpyAddendum;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_CAPTURED_MESSAGE");
    Reporting::Notification::Send(city->GetOwner(), 0xfc87bcf9u,
                                  spyLocation, message, summary);
    Context::Globals::GetGame()->GetSignals().OnSpyCaptured.Dispatch(spy->GetOwner(), city, true);
    Context::Globals::EditPlayer(city->GetOwner()).EditDiplomacy().AddEspionageIncursion(spy->GetOwner());
}

// Linux XP2 RVA 0x2be7650
void Instance::KillSpy(UnitOperationTypes operation, Unit::Instance* spy, Unit::Instance* counter) {
    const auto& operationDefinitions = Definitions::GetUnitOperationDefinitions();
    if (!spy->GetPlot()) return;
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    PlayerTypes cityOwner = city ? city->GetOwner() : spy->GetOwner();

    Reporting::Event::Send(0xc1300ee7u, spy->GetComponentID(), 0);
    const PlotCoord spyLocation = spy->GetLocation();
    const PlayerTypes owner = spy->GetOwner();
    Context::Globals::EditPlayer(owner).EditUnits().DelayedDestroy(spy);
    Reporting::Event::Send(Reporting::Event::Type(0x8282be20u, 0x2abc3323u), static_cast<int>(owner),
                            static_cast<int>(counter ? counter->GetOwner() : PlayerTypes::NO_PLAYER));

    Localization::String summary;
    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_KILLED_SUMMARY");
    summary << spy->GetName();
    const Definition::UnitOperation* operationDefinition =
        operationDefinitions.Find(static_cast<uint>(operation));
    if (!operationDefinition) summary << "";
    else summary << operationDefinition->GetDescription();
    Rules::Espionage::AddCityName(summary, city);

    Localization::String message;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_KILLED_MESSAGE");
    Reporting::Notification::Send(spy->GetOwner(), 0x97fde83au,
                                  spyLocation, message, summary);

    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_KILLED_SUMMARY");
    summary << Context::Globals::GetPlayer(spy->GetOwner()).GetCivilizationDescription();
    if (!operationDefinition) summary << "";
    else summary << operationDefinition->GetDescription();
    Rules::Espionage::AddCityName(summary, city);
    Localization::String counterSpyAddendum("");
    if (counter) {
        Localization::String counterSpyAddendum = Localization::Lookup("LOC_NOTIFICATION_SPY_COUNTERSPY_ASSIST");
        counterSpyAddendum << counter->GetName();
    }
    summary << counterSpyAddendum;
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_KILLED_MESSAGE");
    Reporting::Notification::Send(cityOwner, 0x303db0e1u,
                                  spyLocation, message, summary);

    if (city && Player::Manager::Get().IsValid(city->GetOwner()))
        Context::Globals::EditPlayer(city->GetOwner()).EditDiplomacy().AddEspionageIncursion(spy->GetOwner());
}

// Linux XP2 RVA 0x2be8800
void Instance::RewardCounterSpy(UnitOperationTypes operation, Rules::EspionageResultTypes,
                                Unit::Instance* counter) {
    if (!counter->GetPlot()) return;
    const int plotIndex = counter->GetPlot()->GetIndex();
    const auto& operationDefinitions = Definitions::GetUnitOperationDefinitions();
    City::Instance* city = City::CManager::EditCity(counter->GetPlot()->GetCityAttributes().GetOwningCity());
    JumpToCityCenter(counter, static_cast<UnitOperationTypes>(-1));
    LevelUpSpy(counter);
    Unit::Operations::Manager::Edit().GetQueue(counter).PopFront();
    ResetSpyData(counter);
    Unit::Operations::Manager::Edit().SetActivityType(counter, UnitActivityTypes::ACTIVITY_AWAKE);

    Player::Instance& player = Context::Globals::GetPlayer(counter->GetOwner());
    const int nameIndex = player.GetNameManager().GetIndexFromCitizenName(counter->GetName());
    const int level = counter->GetExperience().GetLevel();
    Context::Globals::EditPlayer(counter->GetOwner()).EditEspionage().AddSpyMission(nameIndex, Unit::Operations::SpyCounterspy::GetOperationType(),
        city->GetOwner(), plotIndex, city->GetID(), static_cast<Rules::EspionageResultTypes>(5), level, -1);
    Reporting::Event::Send(Reporting::Event::Type(0xfa75d2aau, 0u), counter->GetComponentID());

    Localization::String message;
    Localization::String summary;
    summary = Localization::Lookup("LOC_NOTIFICATION_SPY_COUNTERSPY_PROMOTED_SUMMARY");
    const Definition::UnitOperation* definition = operationDefinitions.Find(static_cast<uint>(operation));
    if (!definition) summary << "";
    else summary << definition->GetDescription();
    Rules::Espionage::AddCityName(summary, city);
    summary << counter->GetName();
    message = Localization::Lookup("LOC_NOTIFICATION_SPY_COUNTERSPY_PROMOTED_MESSAGE");
    Reporting::Notification::Send(counter->GetOwner(), 0xdd8850e6u,
                                  counter->GetLocation(), message, summary);
}

// Linux XP2 RVA 0x2be8ba0
void Instance::ResolveEscape(Unit::Instance* spy) {
    if (!spy->GetPlot()) return;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    Player::Instance& spyPlayer = Context::Globals::GetPlayer(spy->GetOwner());
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    spy->EditEspionage().SetIsEscaping(false);
    const bool police = ArePoliceInPosition(spy);
    Unit::Instance* counterSpy = nullptr;
    Rules::EspionageResultTypes result = GetEscapeResult(spy, counterSpy, police);
    if (spy->GetPlot()->IsCity() && Context::Globals::GetPlayer(spy->GetPlot()->GetOwner()).IsMinor() &&
        result == Rules::EspionageResultTypes::ESPIONAGE_CAPTURED)
        result = Rules::EspionageResultTypes::ESPIONAGE_KILLED;

    switch (result) {
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_MUST_ESCAPE: {
        AwardLoot(spy);
        const int travelTime = districtDefinitions.At(static_cast<uint>(spy->GetEspionage().GetEscapeRoute()))->GetTravelTime();
        Localization::String message;
        Localization::String summary;
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_SPY_ESCAPED_CAPTURE_SUMMARY"));
        summary << spy->GetName();
        summary << travelTime;
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_SPY_ESCAPED_CAPTURE_MESSAGE"));
        Reporting::Notification::Send(spy->GetOwner(), 0x18051474u,
                                      spy->GetLocation(), message, summary);
        summary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_ESCAPED_CAPTURE_SUMMARY"));
        summary << city->GetName();
        message = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_ESCAPED_CAPTURE_MESSAGE"));
        Reporting::Notification::Send(city->GetOwner(), 0x18051474u,
                                      city->GetLocation(), message, summary);
        const int returnTurn = Context::Globals::GetGame()->GetCurrentGameTurn() + travelTime;
        if (City::Instance * const capitalCity = spyPlayer.GetCities().GetCapitalCity()) {
            spyPlayer.EditEspionage().MoveSpyOffMap(spy, returnTurn, capitalCity->GetLocation());
        } else {
            Unit::Manager::Edit().Kill(spy, true, PlayerTypes::NO_PLAYER);
        }
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_CAPTURED:
        Shared::Instance::AwardCounterYield(spy, city->GetOwner());
        CaptureSpy(spy->GetEspionage().GetOperation(), spy, counterSpy);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_KILLED:
        Shared::Instance::AwardCounterYield(spy, city->GetOwner());
        KillSpy(spy->GetEspionage().GetOperation(), spy, counterSpy);
        break;
    default:
        JumpToCityCenter(spy, static_cast<UnitOperationTypes>(-1));
        break;
    }
    Unit::Operations::Manager::Edit().SetActivityType(spy, UnitActivityTypes::ACTIVITY_AWAKE);
    if (city) {
        const int nameIndex = Context::Globals::GetPlayer(spy->GetOwner()).GetNameManager().GetIndexFromCitizenName(spy->GetName());
        const int newLevel = spy->GetExperience().GetLevel() + spy->GetExperience().CanPromote();
        Context::Globals::EditPlayer(spy->GetOwner()).EditEspionage().UpdateWithEscapeResult(
            nameIndex, spy->GetEspionage().GetOperation(), city->GetOwner(), city->GetID(), result, newLevel);
    }
    spy->EditEspionage().SetOperation(static_cast<UnitOperationTypes>(-1));
}

// Linux XP2 RVA 0x2be92d0
void Instance::AwardLoot(Unit::Instance* spy) {
    if (!spy->GetPlot()) return;
    const Unit::Espionage& espionage = spy->GetEspionage();
    if (espionage.GetSiphonedGold() > 0) {
        City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
        if (!city) return;
        Context::Globals::EditPlayer(spy->GetOwner()).EditTreasury().ChangeGoldBalance(
            FixedPoint(espionage.GetSiphonedGold()));
        city->EditGold().ChangeSiphonedGold(espionage.GetSiphonedGold());
        Context::Globals::GetGame()->GetSignals().OnSpySiphonFunds.Dispatch(spy->GetOwner(), city, true);
        LevelUpSpy(spy);
        return;
    }
    if (espionage.GetStolenBoost() != -1) {
        City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
        if (!city) return;
        Context::Globals::EditPlayer(spy->GetOwner()).EditTechs().TriggerBoost(static_cast<TechTypes>(espionage.GetStolenBoost()),
                                                                                static_cast<BoostSource>(4));
        Context::Globals::GetGame()->GetSignals().OnSpyStealTechBoost.Dispatch(spy->GetOwner(), city, true);
        LevelUpSpy(spy);
        return;
    }
    if (espionage.GetStolenGreatWork() != static_cast<GreatWorkListIndex>(-1)) {
        City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
        if (!city) return;
        city->EditBuildings().RemoveGreatWork(espionage.GetStolenGreatWork());
        Context::Globals::EditPlayer(spy->GetOwner()).EditCities().AddGreatWork(espionage.GetStolenGreatWork());
        Context::Globals::GetGame()->GetSignals().OnSpyGreatWorkHeist.Dispatch(spy->GetOwner(), city, true);
        LevelUpSpy(spy);
    }
}

// Linux XP2 RVA 0x2be7f20
void Instance::ResetSpyData(Unit::Instance* spy) {
    auto& espionage = spy->EditEspionage();
    espionage.ChangeSiphonedGold(-espionage.GetSiphonedGold());
    espionage.SetStolenBoost(static_cast<TechTypes>(-1));
    espionage.SetStolenGreatWork(static_cast<GreatWorkListIndex>(-1));
    espionage.SetOperation(static_cast<UnitOperationTypes>(-1));
    espionage.SetOperationEndTurn(0);
    espionage.SetOperationEndDestination(PlotCoord(-9999, -9999));
    espionage.SetIsEscaping(false);
    espionage.SetEscapeRoute(static_cast<DistrictTypes>(-1));
}

// Linux XP2 RVA 0x2be8b40
void Instance::LevelUpSpy(Unit::Instance* spy) {
    if (spy->GetExperience().GetLevel() < Context::Globals::GetParameters()->ESPIONAGE_MAX_LEVEL()) {
        const int experience = spy->GetExperience().GetExperienceForNextLevel();
        spy->EditExperience().ChangeExperience(experience);
    }
}

// Linux XP2 RVA 0x2be6470
Instance::ResultsArray Instance::GetResultsArray(UnitOperationTypes operation, const Unit::Instance* spy,
                                                const Unit::Instance* counter, const PlotCoord& location) {
    ResultsArray aReturnValue;
    aReturnValue.resize(6, 0);
    int iNeededDieRoll = ComputeNeededDieRoll(operation, spy, counter, location);

    int iSuccessUndetected = iNeededDieRoll;
    iSuccessUndetected = std::min(iSuccessUndetected, 18);
    iSuccessUndetected = std::max(iSuccessUndetected, 8);
    aReturnValue[5] = GetNumRollsForResult(iSuccessUndetected, 18);

    int iSuccessMustEscape = iNeededDieRoll - 2;
    iSuccessMustEscape = std::min(iSuccessMustEscape, 17);
    iSuccessMustEscape = std::max(iSuccessMustEscape, 7);
    aReturnValue[4] = GetNumRollsForResult(iSuccessMustEscape, iSuccessUndetected - 1);

    int iFailUndetected = iNeededDieRoll - 3;
    iFailUndetected = std::min(iFailUndetected, 16);
    iFailUndetected = std::max(iFailUndetected, 6);
    aReturnValue[3] = GetNumRollsForResult(iFailUndetected, iSuccessMustEscape - 1);

    int iFailMustEscape = iNeededDieRoll - 5;
    iFailMustEscape = std::min(iFailMustEscape, 15);
    iFailMustEscape = std::max(iFailMustEscape, 5);
    aReturnValue[2] = GetNumRollsForResult(iFailMustEscape, iFailUndetected - 1);

    int iCaptured = iNeededDieRoll - 7;
    iCaptured = std::min(iCaptured, 14);
    iCaptured = std::max(iCaptured, 4);
    aReturnValue[1] = GetNumRollsForResult(iCaptured, iFailMustEscape - 1);

    aReturnValue[0] = GetNumRollsForResult(3, iCaptured - 1);
    return aReturnValue;
}

// Linux XP2 RVA 0x2be9530
int Instance::ComputeNeededDieRoll(UnitOperationTypes operation, const Unit::Instance* spy,
                                   const Unit::Instance* counter, const PlotCoord& location) {
    if (spy->GetPlot() == nullptr) {
        return 0;
    }

    const Player::Instance& kSpyPlayer = Context::Globals::GetPlayer(spy->GetOwner());
    const auto& kOperations = Definitions::GetUnitOperationDefinitions();
    const auto* rOperationDef = kOperations.Find(static_cast<uint>(operation));
    if (rOperationDef) {
        const int iBaseChance = rOperationDef->GetBaseProbability();
        int iDieRollModifiers = 0;
        const int iSpyLevel = spy->GetExperience().GetLevel();
        iDieRollModifiers += (iSpyLevel - 1) * rOperationDef->GetLevelProbChange();
        iDieRollModifiers += spy->GetEspionage().GetEspionageBonus(operation, true);
        const auto* pkTargetPlot = Context::Globals::GetMap()->GetPlot(location);
        if (pkTargetPlot && kSpyPlayer.GetEspionage().IsCityWithSources(pkTargetPlot->GetCityAttributes().GetOwningCity())) {
            iDieRollModifiers += Context::Globals::GetParameters()->ESPIONAGE_BONUS_GAIN_SOURCES();
        }
        iDieRollModifiers += kSpyPlayer.GetEspionage().GetGlobalOffenseBonus();
        iDieRollModifiers += kSpyPlayer.GetEspionage().GetPromotionGlobalOffenseBonus();

        if (counter) {
            int iCounterSpyLevel = counter->GetExperience().GetLevel();
            const int iPossibleLevelBoost = counter->GetEspionage().GetCounterSpyAdjacentLevelBoost();
            if (iPossibleLevelBoost > 0) {
                if (Context::Globals::GetMap()->GetPlotDistance(location, counter->GetLocation()) <= 1) {
                    iCounterSpyLevel += iPossibleLevelBoost;
                }
            }
            const int iCounterSpySubtraction = rOperationDef->GetEnemyProbChange();
            iDieRollModifiers -= iCounterSpySubtraction;
            iDieRollModifiers -= counter->GetEspionage().GetEspionageBonus(operation, false);
            iDieRollModifiers -= (iCounterSpyLevel - 1) * rOperationDef->GetEnemyLevelProbChange();
        }

        const Player::Instance* pkTargetPlayer = Player::Manager::Get().GetValidPlayer(spy->GetPlot()->GetOwner());
        if (pkTargetPlayer) {
            iDieRollModifiers -= pkTargetPlayer->GetEspionage().GetPromotionGlobalDefenseBonus();
            const auto* pkPlot = Context::Globals::GetMap()->GetPlot(location);
            if (pkPlot) {
                const PlayerTypes eTargetPlotOwner = pkPlot->GetOwner();
                if (eTargetPlotOwner != PlayerTypes::NO_PLAYER) {
                    iDieRollModifiers -= Context::Globals::GetPlayer(eTargetPlotOwner).GetEspionage().GetGlobalDefenseBonus();
                    for (auto it = pkTargetPlayer->GetDistricts().Begin(); it != pkTargetPlayer->GetDistricts().End(); ++it) {
                        if (it->IsComplete() && !it->IsPillaged() && it->GetWithinOneHexEspionageDefenseBonus() > 0) {
                            const District::Instance& kDistrict = *it;
                            if (Context::Globals::GetMap()->GetPlotDistance(location, kDistrict.GetLocation()) <= 1) {
                                iDieRollModifiers -= kDistrict.GetWithinOneHexEspionageDefenseBonus();
                            }
                        }
                    }
                }
                const City::Instance* pkCity = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
                if (pkCity) {
                    iDieRollModifiers -= pkCity->GetEspionageDefenseBonus();
                }
            }
            return iBaseChance - iDieRollModifiers;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2be98f0
int Instance::GetNumRollsForResult(int low, int high) {
    int sum = 0;
    for (int roll = low; roll <= high; ++roll) sum += iThreeDieSixProb[roll];
    return sum;
}

// Linux XP2 RVA 0x2be74c0
Instance::ResultsArray Instance::GetEscapeResultsArray(Unit::Instance* spy, Unit::Instance* counter, bool police) {
    ResultsArray aReturnValue;
    aReturnValue.resize(6, 0);
    const int iNeededDieRoll = ComputeEscapeNeededDieRoll(spy, counter, police);
    aReturnValue[5] = 0;
    aReturnValue[4] = 0;
    aReturnValue[3] = 0;
    const int iFailMustEscape = GetNumRollsForResult(iNeededDieRoll, 18);
    aReturnValue[2] = iFailMustEscape;
    const int iCaptured = GetNumRollsForResult(iNeededDieRoll - 2, iNeededDieRoll - 1);
    aReturnValue[1] = iCaptured;
    aReturnValue[0] = GetNumRollsForResult(3, iNeededDieRoll - 3);
    return aReturnValue;
}

// Linux XP2 RVA 0x2be9920
int Instance::ComputeEscapeNeededDieRoll(Unit::Instance* spy, Unit::Instance* counter, bool police) {
#ifndef _MSC_VER
    Context::Globals::GetPlayer(spy->GetOwner());
#endif
    const int base = Context::Globals::GetParameters()->ESPIONAGE_ESCAPE_BASE_CHANCE();
    const int level = spy->GetExperience().GetLevel() - 1;
    int boost = level * Context::Globals::GetParameters()->ESPIONAGE_ESCAPE_LEVEL_BOOST();
    boost += spy->GetEspionage().GetEscapeBoost();
    if (counter) {
        const int counterLevel = counter->GetExperience().GetLevel() - 1;
        boost += counterLevel * Context::Globals::GetParameters()->ESPIONAGE_ESCAPE_COUNTERSPY_LEVEL_MODIFIER();
    }
    if (police) boost += Context::Globals::GetParameters()->ESPIONAGE_ESCAPE_POLICE_CORRECT_MODIFIER();
    return base - boost;
}

// Linux XP2 RVA 0x2be99f0
int Instance::GetTravelTime(const Unit::Instance*, const City::Instance* city) {
    int returnValue = 100;
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    if (city) {
        for (auto* district : districtDefinitions) {
            if (city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(district->GetCollectionIndex()), true, true)) {
                const int travelTime = district->GetTravelTime();
                if (travelTime >= 0 && travelTime < returnValue)
                    returnValue = travelTime;
            }
        }
    }
    return Rules::Economic::Get().AdjustForGameSpeed(returnValue);
}

// Linux XP2 RVA 0x2be9ab0
int Instance::GetEstablishInCityTime(const Unit::Instance* spy, const City::Instance* city) {
    if (city && spy && spy->GetOwner() != city->GetOwner()) {
        const auto & kOperations = Definitions::GetUnitOperationDefinitions();
        const auto * rOperationDef = kOperations.Find(0xb2cca377u);
        if (rOperationDef) {
            int iTurns = rOperationDef->GetTurns();
            int iTimeReduction = spy->GetEspionage().GetEstablishInCityTimeReduction();
            iTimeReduction = eastl::min(100, iTimeReduction);
            if (iTimeReduction > 0) {
                iTurns = iTurns * (100 - iTimeReduction) / 100;
            }
            return Rules::Economic::Get().AdjustForGameSpeed(iTurns);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2be9f80
void Instance::DisplaceSpiesOnCityCapture(const City::Instance* city) {
    for (auto player : Player::Manager::GetInstance().GetAliveMajorIDs())
        DisplacePlayerSpiesFromCity(city, player, EspionageCityDisplacementReasonTypes::DISPLACEMENT_REASON_CITY_CAPTURED);
}

// Linux XP2 RVA 0x2be9fe0
void Instance::DisplaceSpiesOnCityDestroy(const City::Instance* city) {
    DisplaceSpiesOnCityCapture(city);
}

// Linux XP2 RVA 0x2be9bb0
void Instance::DisplacePlayerSpiesFromCity(const City::Instance* city, PlayerTypes player,
                                           EspionageCityDisplacementReasonTypes reason) {
    if (!city || player == PlayerTypes::NO_PLAYER) return;
    auto& owner = Context::Globals::EditPlayer(player);
    auto& units = owner.EditUnits();
    for (auto unitIterator = units.Begin(); unitIterator != units.End(); ++unitIterator) {
        if (!unitIterator->IsDelayedDeath() && unitIterator->GetDefinition() &&
            unitIterator->GetDefinition()->IsSpy() && unitIterator->GetPlot()) {
            if (unitIterator->GetPlot()->GetCityAttributes().GetOwningCity() == city->GetComponentID()) {
                auto* spy = Unit::CManager::EditUnit(unitIterator->GetComponentID());
                Unit::Operations::Manager::Edit().Clear(spy);
                Unit::Operations::Manager::Edit().SetActivityType(spy, UnitActivityTypes::ACTIVITY_AWAKE);
                ResetSpyData(spy);

                auto* const capital = owner.GetCities().GetCapitalCity();
                if (!capital) {
                    Unit::Manager::Edit().Kill(spy, true, PlayerTypes::NO_PLAYER);
                } else {
                    const PlotCoord location = capital->GetLocation();
                    Unit::Placement::Set(spy, location, 0, 0);
                    Localization::String summary;
                    Localization::String message;
                    if (reason == EspionageCityDisplacementReasonTypes::DISPLACEMENT_REASON_ALLIANCE) {
                        summary = static_cast<const Localization::String&>(
                            Localization::Lookup("LOC_NOTIFICATION_SPY_FLED_CITY_ALLIANCE_SUMMARY"));
                        message = static_cast<const Localization::String&>(
                            Localization::Lookup("LOC_NOTIFICATION_SPY_FLED_CITY_ALLIANCE_MESSAGE"));
                    } else {
                        summary = static_cast<const Localization::String&>(
                            Localization::Lookup("LOC_NOTIFICATION_SPY_FLED_CITY_SUMMARY"));
                        message = static_cast<const Localization::String&>(
                            Localization::Lookup("LOC_NOTIFICATION_SPY_FLED_CITY_MESSAGE"));
                    }
                    summary << spy->GetName();
                    summary << city->GetName();
                    Reporting::Notification::Send(spy->GetOwner(), 0xb89fc9ccu,
                                                  spy->GetLocation(), message, summary);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2be90e0
bool Instance::ArePoliceInPosition(Unit::Instance* spy) {
    if (!spy->GetPlot()) return false;
    City::Instance* city = City::CManager::EditCity(spy->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!city) return false;
    const DistrictTypes spyChoice = spy->GetEspionage().GetEscapeRoute();
    const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
    int maxTravelTime = 0;
    for (auto* district : districtDefinitions) {
        if (district->GetTravelTime() > maxTravelTime) maxTravelTime = district->GetTravelTime();
    }
    if (maxTravelTime == 0) return false;
    Utilities::WeightedVector<DistrictTypes, 1> escapeRouteCovered;
    for (auto* district : districtDefinitions) {
        if (city->GetDistricts().HasDistrict(static_cast<DistrictTypes>(district->GetCollectionIndex()), true, true) &&
            district->GetTravelTime() > 0) {
            const DistrictTypes type = static_cast<DistrictTypes>(district->GetCollectionIndex());
            escapeRouteCovered.push_back(type, maxTravelTime - district->GetTravelTime() + 1);
        }
    }
    Random::RandomNumberDelegate rndFcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    DistrictTypes ePoliceChoice = escapeRouteCovered.ChooseByWeight(&rndFcn, "Police Exit Covered");
    return spyChoice == ePoliceChoice;
}

// Linux XP2 RVA 0x2be9ff0
bool Instance::DoesPlayerHaveMissionUnderwayAt(PlayerTypes playerType, UnitOperationTypes operation,
                                               PlotCoord location) {
    Player::Instance& player = Context::Globals::GetPlayer(playerType);
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    Player::Units& units = player.EditUnits();
    for (auto iterator = units.Begin(); iterator != units.End(); ++iterator) {
        if (iterator->IsDelayedDeath()) continue;
        if (!unitDefinitions.At(static_cast<uint>(iterator->GetType()))->IsSpy()) continue;
        if (!iterator->GetPlot()) continue;
        if (iterator->GetPlot()->GetLocation() == location) {
            if (iterator->GetEspionage().GetOperation() == operation) return true;
        }
    }
    return false;
}

} // namespace GameCore::Rules::Espionage
