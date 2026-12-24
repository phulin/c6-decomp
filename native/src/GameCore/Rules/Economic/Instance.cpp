#include "GameCore/Game/BuyPlotRange.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Context/Instance.hpp"
#include "Types/VectorCapacity.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Manager.hpp"
#include "FixedPointT.inl"
#include <cmath>
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Civics/Functions.hpp"
#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "Platform/Memory.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"


namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2e60
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2be2de0
bool Instance::IsKindOf(uint type) const {
    if (type == 0xe2d56ff4) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2be2e00
bool Instance::IsFinalKindOf(uint type) const { return type == 0xe2d56ff4; }

// Linux XP2 RVA 0x2be52f0
int Instance::GetFavorForEmergency() {
    return GameCore::Context::Globals::GetParameters()->EMERGENCY_FAVOR();
}

// Linux XP2 RVA 0x2be5c90
uint Instance::GetID() const { return 0xe2d56ff4; }

} // namespace GameCore::Rules::Economic



namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be36f0
bool Instance::IsPopulationDistrict(GameCore::DistrictTypes eDistrict) {
    const auto* row = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(eDistrict));
    return row && (row->GetHousing() > 0 || row->IsAqueduct() || row->IsCityCenter());
}

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2e10
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Economic

// Linux XP2 RVA 0x2be2e40
void GameCore::Rules::Economic::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Economic {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2be2d80
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Economic.cpp",
            58, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be2dd0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be2e30
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be2e50
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2be2e70
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be31c0
int Instance::GetAmenitiesNeeded(int population) {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xc7762424)) return 0;
    const int perAmenity = std::max(1, Context::Globals::GetParameters()->CITY_POP_PER_AMENITY());
    const int needed = (population + perAmenity - 1) / perAmenity;
    return std::max(0, needed - Context::Globals::GetParameters()->CITY_AMENITIES_FOR_FREE());
}

// Linux XP2 RVA 0x2be3230
int Instance::GetGrowthThreshold(int population) {
    FixedPoint threshold(Context::Globals::GetParameters()->CITY_GROWTH_THRESHOLD());
    --population;
    threshold += FixedPoint(Context::Globals::GetParameters()->CITY_GROWTH_MULTIPLIER() * population);
    threshold += FixedPoint(std::pow(static_cast<float>(population),
                                    Context::Globals::GetParameters()->CITY_GROWTH_EXPONENT()));
    threshold = AdjustForGameSpeed(threshold);
    return threshold.AsInt();
}

// Linux XP2 RVA 0x2be3380
int Instance::GetFoodConsumption(int population) {
    return Context::Globals::GetParameters()->CITY_FOOD_CONSUMPTION_PER_POPULATION() * population;
}

// Linux XP2 RVA 0x2be33a0
FixedPoint Instance::GetHousingSurplusReduction(int surplus) {
    if (surplus < Context::Globals::GetParameters()->CITY_HOUSING_LEFT_ZERO_GROWTH()) return FixedPoint(0);
    if (surplus <= Context::Globals::GetParameters()->CITY_HOUSING_LEFT_25PCT_GROWTH()) return FixedPoint(0.25f);
    if (surplus == Context::Globals::GetParameters()->CITY_HOUSING_LEFT_50PCT_GROWTH()) return FixedPoint(0.5f);
    return FixedPoint(1);
}

// Linux XP2 RVA 0x2be3500
FixedPoint Instance::GetHappinessGrowthModifier(HappinessTypes type) {
    const FixedPoint zero(0);
    if (type == HappinessTypes::NO_HAPPINESS_LEVEL) return zero;
    const auto* row = Definitions::GetHappinessDefinitions().At(static_cast<uint>(type));
    if (!row || !row->GetGrowthModifier().IsValid()) return zero;
    return FixedPoint(row->GetGrowthModifier().Get());
}

// Linux XP2 RVA 0x2be3590
FixedPoint Instance::GetHappinessNonFoodYieldModifier(const City::Instance& city,
                                                     HappinessTypes type, YieldTypes yield) {
    const FixedPoint xBase(0);
    if (type != HappinessTypes::NO_HAPPINESS_LEVEL) {
        const auto* const row = Definitions::GetHappinessDefinitions().At(static_cast<uint>(type));
        if (row && row->GetNonFoodYieldModifier().IsValid()) {
            FixedPoint modifier(0);
            modifier = FixedPoint(row->GetNonFoodYieldModifier().Get())
                + city.GetCityHappinessYieldModifier(type, yield);
            return modifier;
        }
    }
    return xBase;
}

// Linux XP2 RVA 0x2be3680
int Instance::GetHappinessIdentityPerTurnChange(HappinessTypes type) {
    if (type == HappinessTypes::NO_HAPPINESS_LEVEL) return 0;
    const auto hash = Types::GetHash(type);
    const auto* row = Definitions::GetHappiness_XP1Definitions().Find(hash);
    return row ? row->GetIdentityPerTurnChange() : 0;
}

// Linux XP2 RVA 0x2be36b0
FixedPoint Instance::GetPowerYieldModifier(YieldTypes, const City::Instance&) { return FixedPoint(0); }

// Linux XP2 RVA 0x2be36c0
bool Instance::IsSpecialtyDistrict(DistrictTypes type) {
    const auto* row = Definitions::GetDistrictDefinitions().At(static_cast<uint>(type));
    return row && row->IsRequiresPopulation();
}

// Linux XP2 RVA 0x2be38f0
int Instance::GetDiplomaticActionCost(uint actionHash) {
    const int cost = AdjustForGameSpeed(Definitions::GetDiplomaticActionDefinitions().Find(actionHash)->GetCost());
    return cost - cost % Context::Globals::GetParameters()->PURCHASE_DIVISOR();
}

// Linux XP2 RVA 0x2be5250
int Instance::GetFavorCostOfVotes(int votes) {
    const uint count = votes < 0 ? 0u - static_cast<uint>(votes) : static_cast<uint>(votes);
    const uint previousCount = count - 1;
    return static_cast<int>(static_cast<uint>(AdjustForGameSpeed(5)) * count * previousCount);
}

// Linux XP2 RVA 0x2be5280
int Instance::GetMaxVoteswithFavor(int favor) {
    if (favor <= 0) return 1;
    const float scaled = 4.0f * favor / AdjustForGameSpeed(5);
    return static_cast<int>((std::sqrt(scaled + 1.0f) + 1.0f) * 0.5f);
}

// Linux XP2 RVA 0x2be5300
int Instance::GetPlayerFavorForMemberSucceedEmergency(PlayerTypes player) {
    const int favor = GetFavorForEmergency();
    if (!Player::Manager::HasInstance()) return favor;
    const int modifier = Player::Congress::Get(player).GetEmergencyMemberFavorModifier();
    return static_cast<int>(static_cast<uint>(favor) * (100u + modifier)) / 100;
}

// Linux XP2 RVA 0x2be5350
int Instance::GetPlayerFavorForTargetSucceedEmergency(PlayerTypes player) {
    if (player == PlayerTypes::NO_PLAYER) return 0;
    const int favor = GetFavorForEmergency();
    if (!Player::Manager::HasInstance()) return favor;
    const int modifier = Player::Congress::Get(player).GetEmergencyTargetFavorModifier();
    return static_cast<int>(static_cast<uint>(favor) * (100u + modifier)) / 100;
}

// Linux XP2 RVA 0x2be3300
FixedPoint Instance::AdjustForGameSpeed(FixedPoint value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const auto& speeds = Definitions::GetGameSpeedDefinitions();
    const int multiplier = speed == GameSpeedTypes::NO_GAMESPEED
        ? 100 : speeds.At(static_cast<uint>(speed))->GetCostMultiplier();
    return value.ScaleByPercentageClamped(FixedPoint(multiplier), nullptr);
}

// Linux XP2 RVA 0x2be38b0
int Instance::AdjustForGameSpeed(int value) {
    return AdjustForGameSpeed(FixedPoint(value)).AsInt();
}

// Linux XP2 RVA 0x2be3930
int Instance::AdjustForGameSpeedInverted(int value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const int multiplier = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed))->GetCostMultiplier();
    return multiplier > 0 ? Utilities::ScaleByPercentageInvertedClamped(value, multiplier) : value;
}

// Linux XP2 RVA 0x2be3980
int GameSpeedScalingMultiplier(int turns, GameSpeedTypes speed, GameSpeed_ScalingTypes type) {
    const auto* row = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed));
    const auto& scalings = row->GetGameSpeedScalingCollection();
    auto scaling = scalings.begin();
    const auto scalingEnd = scalings.end();
    for (; scaling != scalingEnd; ++scaling) {
        if ((*scaling)->GetScalingTypeHash() != static_cast<uint>(type)) continue;
        const auto& durations = (*scaling)->GetGameSpeedDurationCollection();
        auto duration = durations.begin();
        const auto durationEnd = durations.end();
        for (; duration != durationEnd; ++duration) {
            if ((*duration)->GetNumberOfTurnsOnStandard() == turns)
                return (*duration)->GetNumberOfTurnsScaled();
        }
        return Utilities::ScaleByPercentageClamped(turns, (*scaling)->GetDefaultCostMultiplier());
    }
    return 0;
}

// Linux XP2 RVA 0x2be3a70
int Instance::AdjustForGameSpeed(int value, GameSpeed_ScalingTypes type) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const auto& speeds = Definitions::GetGameSpeedDefinitions();
    int multiplier = 100;
    if (speed != GameSpeedTypes::NO_GAMESPEED) {
        if (int scaled = GameSpeedScalingMultiplier(value, speed, type)) return scaled;
        multiplier = speeds.At(static_cast<uint>(speed))->GetCostMultiplier();
    }
    return Utilities::ScaleByPercentageClamped(value, multiplier);
}

// Linux XP2 RVA 0x2be3af0
FixedPoint Instance::AdjustForGameSpeedInverted(FixedPoint value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const int multiplier = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed))->GetCostMultiplier();
    if (multiplier > 0) return value.ScaleByPercentageInvertedClamped(FixedPoint(multiplier), nullptr);
    return value;
}

} // namespace GameCore::Rules::Economic
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Rules/Functions.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Types/BufferVector.inl"
#include "Types/Vector.inl"
#include "GameCore/Game/Signals.hpp"
namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2ea0
int Instance::ComputeCostEscalation(GameCore::CostProgressionModels eModel, int iBaseCost,
                                    int iParam1, int iData1,
                                    const GameCore::Player::Instance* pkPlayer) {
    int iReturnValue = iBaseCost;
    switch (eModel) {
    case GameCore::CostProgressionModels::COST_PROGRESSION_PREVIOUS_COPIES:
    case GameCore::CostProgressionModels::COST_PROGRESSION_CURRENT_COPIES:
    case GameCore::CostProgressionModels::COST_PROGRESSION_PREVIOUS_GROUP_COPIES:
        return iBaseCost + iParam1 * iData1;
    case GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS: {
        const int target = iParam1 * iBaseCost / 100;
        return iBaseCost + (target - iBaseCost) * iData1 / 100;
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_EXP_COPIES_PLUS_TECH: {
        const double dGrowthRate = iParam1 / 100.0;
        iReturnValue = static_cast<int>(iBaseCost * std::exp(iData1 * dGrowthRate));
        if (iData1 <= 0) return iReturnValue;
        const int iPercentResearched = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                                                pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        return ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            iReturnValue, Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iPercentResearched, pkPlayer);
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_NUM_OVER_AVG_PLUS_TECH: {
        const double dGrowthRate = iParam1 / 100.0;
        iReturnValue = static_cast<int>(iBaseCost * std::exp((iData1 / 100.0f) * dGrowthRate));
        if (iData1 <= 0) return iReturnValue;
        const int iPercentResearched = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                                                pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        return ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            iReturnValue, Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iPercentResearched, pkPlayer);
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_NUM_UNDER_AVG_PLUS_TECH: {
        if (iData1 != 0) iReturnValue = (100 - iParam1) * iBaseCost / 100;
        const int iPercentResearched = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                                                pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        return ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            iReturnValue, Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iPercentResearched, pkPlayer);
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_NUM_CITIES_PLUS_TECH: {
        const double dGrowthRate = iParam1 / 100.0;
        iReturnValue = static_cast<int>(iBaseCost * std::exp(iData1 * dGrowthRate));
        if (iData1 <= 0) return iReturnValue;
        const int iPercentResearched = std::max(pkPlayer->GetTechs().GetPercentCompleteAllTechs(),
                                                pkPlayer->GetCulture().GetPercentCompleteAllCivics());
        return ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            iReturnValue, Context::Globals::GetParameters()->GAME_COST_ESCALATION(), iPercentResearched, pkPlayer);
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_ERA_FLAT: {
        GameCore::EraTypes eCurrentEra = Game::Eras::Get().GetCurrentEra();
        const GameCore::Definition::Era *const pkEraInfo =
            Definitions::GetEraDefinitions().At(static_cast<uint>(eCurrentEra));
        if (!pkEraInfo) return iReturnValue;
        const int chronology = pkEraInfo->GetChronologyIndex();
        if (chronology < 2) return iReturnValue;
        return iReturnValue + (chronology - 1) * iParam1;
    }
    default:
        return iReturnValue;
    }
}

// Linux XP2 RVA 0x2be30c0
int Instance::GetHappinessInEra(GameCore::ResourceTypes resource, GameCore::EraTypes era) {
    const auto& resources = Definitions::GetResourceDefinitions();
    const auto& eras = Definitions::GetEraDefinitions();
    const auto* resourceInfo = resources.At(static_cast<uint>(resource));
    const int maxHappiness = resourceInfo->GetHappiness();
    if (maxHappiness <= 0) return 0;
    const auto* currentEra = eras.At(static_cast<uint>(era));
    if (era == GameCore::EraTypes::NO_ERA || !currentEra) return maxHappiness;
    const auto* peakEra = eras.Find(Utilities::MakeHash(resources.At(static_cast<uint>(resource))->GetPeakEra()));
    if (!peakEra || peakEra->GetCollectionIndex() == 0xffffffff) return maxHappiness;
    const int currentChronology = currentEra->GetChronologyIndex();
    const int peakChronology = peakEra->GetChronologyIndex();
    const int minimum = Context::Globals::GetParameters()->LUXURY_HAPPINESS_MINIMUM();
    const int lossPerEra = Context::Globals::GetParameters()->LUXURY_HAPPINESS_LOSS_PER_ERA();
    int happiness = maxHappiness - std::abs(currentChronology - peakChronology) * lossPerEra;
    return std::max(minimum, happiness);
}

// Linux XP2 RVA 0x2be3420
GameCore::HappinessTypes Instance::GetHappinessFromSurplusAmenities(int surplus) {
    const auto& happiness = Definitions::GetHappinessDefinitions();
    auto current = happiness.begin();
    const auto end = happiness.end();
    for (; current != end; ++current) {
        const auto* row = *current;
        if (!row) continue;
        if (row->GetMinimumAmenityScore().IsValid() && row->GetMinimumAmenityScore().Get() > surplus) continue;
        if (row->GetMaximumAmenityScore().IsValid() && row->GetMaximumAmenityScore().Get() < surplus) continue;
        return static_cast<GameCore::HappinessTypes>(row->GetCollectionIndex());
    }
    return GameCore::HappinessTypes::NO_HAPPINESS_LEVEL;
}

// Linux XP2 RVA 0x2be3740
int Instance::CalculatePurchaseCostFromProductionCost(int productionCost, GameCore::YieldTypes purchaseYield) {
    int cost = Context::Globals::GetParameters()->GOLD_PURCHASE_MULTIPLIER() * productionCost;
    if (purchaseYield == GameCore::YIELD_GOLD)
        cost *= Context::Globals::GetParameters()->GOLD_EQUIVALENT_OTHER_YIELDS();
    return cost;
}

// Linux XP2 RVA 0x2be3780
int Instance::CalculateHarvestYield(int iBaseAmount, const GameCore::Player::Instance* pkPlayer,
                                    const GameCore::Map::Plot::Instance* pkPlot) {
    int iPercentResearched = pkPlayer->GetTechs().GetPercentCompleteAllTechs();
    const int iPercentCivics = pkPlayer->GetCulture().GetPercentCompleteAllCivics();
    if (iPercentResearched < iPercentCivics) iPercentResearched = iPercentCivics;
    const int iGameCostEscalation = Context::Globals::GetParameters()->GAME_COST_ESCALATION();
    int iAmount = ComputeCostEscalation(GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
                                        iBaseAmount, iGameCostEscalation, iPercentResearched, pkPlayer);
    if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
        int iDegradation = Context::Globals::GetParameters()->HARVEST_IMPROVED_DEGRADATION();
        if (pkPlot->IsImprovementPillaged())
            iDegradation += Context::Globals::GetParameters()->HARVEST_PILLAGED_DEGRADATION();
        iAmount = (100 - iDegradation) * iAmount / 100;
    }
    iAmount = AdjustForGameSpeed(iAmount);
    const GameCore::Player::CityID kOwningCityID = pkPlot->GetCityAttributes().GetOwningCity();
    const auto* pkOwningCity = GameCore::City::CManager::GetCity(kOwningCityID);
    if (pkOwningCity) {
        int iBonusModifier = pkOwningCity->GetResources().GetHarvestBonusModifier();
        iAmount = (100 + iBonusModifier) * iAmount / 100;
    }
    return iAmount;
}

// Linux XP2 RVA 0x2be3b70
GameCore::FixedPoint Instance::CalculateTradeRouteOriginYield(
    GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity,
    GameCore::YieldTypes yield, GameCore::ResourceTypes resource, bool ignorePath) {
    if (originCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return GameCore::FixedPoint(0);
    GameCore::Trade::Manager& rTradeManager = GameCore::Trade::Manager::Edit();
    GameCore::FixedPoint originAmount = rTradeManager.CalculateOriginYieldFromPotentialRoute(
        originCity, destinationCity, yield);
    originAmount += rTradeManager.CalculateOriginYieldFromAttachingResource(
        originCity, destinationCity, yield, resource);
    if (!ignorePath)
        originAmount += rTradeManager.CalculateOriginYieldFromPath(originCity, destinationCity, yield);
    originAmount += rTradeManager.CalculateOriginYieldFromModifiers(
        originCity, destinationCity, yield, resource, !ignorePath);
    originAmount = originAmount *
        Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade().GetOriginYieldModifier(yield);
    if (originCity.GetOwner() != destinationCity.GetOwner())
        originAmount = originAmount *
            Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade().GetInternationalYieldModifier(yield);
    return originAmount;
}

// Linux XP2 RVA 0x2be3de0
void Instance::CalculateTradeRouteOriginYields(
    GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity,
    GameCore::FixedPointBufferVector* outYields, GameCore::ResourceTypes resource, bool ignorePath) {
    if (originCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER)
        outYields->assign(outYields->capacity(), GameCore::FixedPoint(0));
    GameCore::Trade::Manager& rTradeManager = GameCore::Trade::Manager::Edit();
    rTradeManager.CalculateOriginYieldsFromPotentialRoute(originCity, destinationCity, outYields);
    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<GameCore::FixedPoint*>(__builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount));
    GameCore::FixedPointBufferVector aYields(storage, uiYieldCount);
    rTradeManager.CalculateOriginYieldsFromAttachingResource(originCity, destinationCity, &aYields, resource);
    GameCore::Rules::Add(outYields, aYields);
    if (!ignorePath) {
        rTradeManager.CalculateOriginYieldsFromPath(originCity, destinationCity, &aYields);
        GameCore::Rules::Add(outYields, aYields);
    }
    rTradeManager.CalculateOriginYieldsFromModifiers(originCity, destinationCity, &aYields, resource, !ignorePath,
        static_cast<GameCore::YieldTypes>(-1));
    GameCore::Rules::Add(outYields, aYields);
    const auto& kOriginCityTrade = Context::Globals::GetPlayer(originCity.GetOwner()).GetTrade();
    for (uint yieldType = 0; yieldType < uiYieldCount; ++yieldType) {
        const auto type = static_cast<GameCore::YieldTypes>(yieldType);
        if (originCity.GetOwner() == destinationCity.GetOwner()) {
            (*outYields)[yieldType] = (*outYields)[yieldType] *
                kOriginCityTrade.GetOriginYieldModifier(type);
        } else {
            (*outYields)[yieldType] = (*outYields)[yieldType] *
                kOriginCityTrade.GetOriginYieldModifier(type) *
                kOriginCityTrade.GetInternationalYieldModifier(type);
        }
    }
}

// Linux XP2 RVA 0x2be4120
GameCore::FixedPoint Instance::CalculateTradeRouteDestinationYield(
    GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity,
    GameCore::YieldTypes yield, GameCore::ResourceTypes resource, bool ignorePath) {
    if (originCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return GameCore::FixedPoint(0);
    GameCore::Trade::Manager& rTradeManager = GameCore::Trade::Manager::Edit();
    GameCore::FixedPoint destinationAmount = rTradeManager.CalculateDestinationYieldFromPotentialRoute(
        originCity, destinationCity, yield);
    destinationAmount += rTradeManager.CalculateDestinationYieldFromAttachingResource(
        originCity, destinationCity, yield, resource);
    if (!ignorePath)
        destinationAmount += rTradeManager.CalculateDestinationYieldFromPath(originCity, destinationCity, yield);
    destinationAmount += rTradeManager.CalculateDestinationYieldFromModifiers(
        originCity, destinationCity, yield, resource, !ignorePath);
    if (originCity != destinationCity) {
        const auto& kDestinationCityTrade = Context::Globals::GetPlayer(destinationCity.GetOwner()).GetTrade();
        destinationAmount = destinationAmount * kDestinationCityTrade.GetInternationalYieldModifier(yield);
    }
    const auto& kDestinationCityTrade = Context::Globals::GetPlayer(destinationCity.GetOwner()).GetTrade();
    destinationAmount = destinationAmount * kDestinationCityTrade.GetDestinationYieldModifier(yield);
    return destinationAmount;
}

// Linux XP2 RVA 0x2be4380
void Instance::CalculateTradeRouteDestinationYields(
    GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity,
    GameCore::FixedPointBufferVector* outYields, GameCore::ResourceTypes resource, bool ignorePath) {
    if (originCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER ||
        destinationCity.GetOwner() == GameCore::PlayerTypes::NO_PLAYER)
        outYields->assign(outYields->capacity(), GameCore::FixedPoint(0));
    GameCore::Trade::Manager& rTradeManager = GameCore::Trade::Manager::Edit();
    rTradeManager.CalculateDestinationYieldsFromPotentialRoute(originCity, destinationCity, outYields);
    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<GameCore::FixedPoint*>(__builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount));
    GameCore::FixedPointBufferVector aYields(storage, uiYieldCount);
    rTradeManager.CalculateDestinationYieldsFromAttachingResource(originCity, destinationCity, &aYields, resource);
    GameCore::Rules::Add(outYields, aYields);
    if (!ignorePath) {
        rTradeManager.CalculateDestinationYieldsFromPath(originCity, destinationCity, &aYields);
        GameCore::Rules::Add(outYields, aYields);
    }
    rTradeManager.CalculateDestinationYieldsFromModifiers(originCity, destinationCity, &aYields, resource, !ignorePath,
        static_cast<GameCore::YieldTypes>(-1));
    GameCore::Rules::Add(outYields, aYields);
    const auto& kDestinationCityTrade = Context::Globals::GetPlayer(destinationCity.GetOwner()).GetTrade();
    for (uint yieldType = 0; yieldType < uiYieldCount; ++yieldType) {
        const auto type = static_cast<GameCore::YieldTypes>(yieldType);
        if (originCity.GetOwner() == destinationCity.GetOwner()) {
            (*outYields)[yieldType] = (*outYields)[yieldType] *
                kDestinationCityTrade.GetDestinationYieldModifier(type);
        } else {
            (*outYields)[yieldType] = (*outYields)[yieldType] *
                kDestinationCityTrade.GetDestinationYieldModifier(type) *
                kDestinationCityTrade.GetInternationalYieldModifier(type);
        }
    }
}

// Linux XP2 RVA 0x2be46c0
void Instance::DoCultureBombAt(GameCore::PlotCoord location, bool captureOwnedTerritory) {
    // Linux XP2 RVA 0x2be4a30
    // Linux XP2 RVA 0x2be5410
    struct CultureBombRecord {
        GameCore::PlayerTypes previousOwner;
        GameCore::PlotCoord location;
    };

    eastl::vector<CultureBombRecord, eastl::allocator> aTilesAffected;
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(location);
    if (pkPlot) {
        auto* pkCity = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (pkCity) {
            const auto eBombingPlayer = pkCity->GetOwner();
            for (int iI = 0; iI < 6; ++iI) {
                const auto* neighbor = Context::Globals::GetMap()->GetAdjacentPlot(
                    location, static_cast<GameCore::DirectionTypes>(iI));
                if (!neighbor) continue;
                if (neighbor->GetOwner() == eBombingPlayer) continue;
                if (!captureOwnedTerritory && neighbor->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) continue;
                if (Context::Globals::GetMap()->GetPlotDistance(pkCity->GetLocation(), neighbor->GetLocation()) >
                    Context::Globals::GetParameters()->CITY_MAX_BUY_PLOT_RANGE()) continue;
                CultureBombRecord kRecord;
                kRecord.location = location;
                kRecord.previousOwner = neighbor->GetOwner();
                auto iter = eastl::find_if(aTilesAffected.begin(), aTilesAffected.end(),
                    // Linux XP2 RVA 0x2be5400
                    [&kRecord](const CultureBombRecord& other) {
                        return other.previousOwner == kRecord.previousOwner;
                    });
                const bool bTileAcquired = AcquireCultureBombTile(pkCity, neighbor->GetLocation(), location);
                if (bTileAcquired && iter == aTilesAffected.end()) aTilesAffected.push_back(kRecord);
            }

            Localization::String szMessage;
            {
                const auto message = Localization::Lookup("LOC_NOTIFICATION_TILE_LOST_CULTURE_BOMB_MESSAGE");
                szMessage = message;
            }
            Localization::String szSummary;
            for (CultureBombRecord& kTileRecord : aTilesAffected) {
                {
                    const auto summary = Localization::Lookup("LOC_NOTIFICATION_TILE_LOST_CULTURE_BOMB_SUMMARY");
                    szSummary = summary;
                }
                szSummary << Context::Globals::GetPlayer(eBombingPlayer).GetCivilizationDescription();
                GameCore::Reporting::Notification::Send(kTileRecord.previousOwner,
                    GameCore::Reporting::Notification::Type(0x67fc6cfc), kTileRecord.location, szMessage, szSummary);
            }
        }
    }
}

// Linux XP2 RVA 0x2be4ab0
bool Instance::AcquireCultureBombTile(GameCore::City::Instance* acquiringCity,
                                      GameCore::PlotCoord location, GameCore::PlotCoord stealerLocation) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(location);
    if (!pkPlot) return false;

    GameCore::PlayerTypes eOwningPlayer = pkPlot->GetOwner();
    bool bIsNationalPark = GameCore::Game::NationalParks::Get().IsNationalPark(location);
    GameCore::BuildingTypes eRemovedWonder = static_cast<GameCore::BuildingTypes>(-1);
    GameCore::ImprovementTypes eImprovementStolen = GameCore::ImprovementTypes::NO_IMPROVEMENT;
    GameCore::ReligionTypes eNewReligion = GameCore::ReligionTypes::NO_RELIGION;

    if (eOwningPlayer == GameCore::PlayerTypes::NO_PLAYER) {
        acquiringCity->EditCulture().AnnexPlot(location);
        return true;
    }

    GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(acquiringCity->GetOwner());
    auto* pkLosingCity = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
    eNewReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
    bool bConvert = kPlayer.GetCulture().DoesCultureBombConvertsCity() &&
        kPlayer.GetReligion().HasCreatedReligion() &&
        pkLosingCity->GetReligion().GetMajorityReligion() != eNewReligion;

    if (pkPlot->GetCityAttributes().GetDistrictType() == GameCore::DistrictTypes::NO_DISTRICT &&
        pkPlot->GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT && !bIsNationalPark) {
        acquiringCity->EditCulture().AnnexPlot(location);
        if (bConvert) {
            GameCore::FixedPoint xReligiousPressure =
                pkLosingCity->GetReligion().PressureNeededForMajority(eNewReligion) *
                GameCore::FixedPoint(2);
            pkLosingCity->EditReligion().AddReligiousPressure(
                static_cast<GameCore::City::ReligiousFollowerChangeReason>(9), eNewReligion,
                xReligiousPressure, GameCore::PlayerTypes::NO_PLAYER);
        }
    } else if (pkPlot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes::NO_DISTRICT ||
               bIsNationalPark) {
        if (pkPlot->GetCityAttributes().GetWonderType() != GameCore::BuildingTypes::NO_BUILDING) {
            if (pkPlot->GetCityAttributes().IsWonderComplete()) return false;
            GameCore::BuildingTypes eWonder = pkPlot->GetCityAttributes().GetWonderType();
            eRemovedWonder = eWonder;
            pkLosingCity->EditBuildQueue().RemoveBuilding(eWonder);
            acquiringCity->EditCulture().AnnexPlot(location);
            if (bConvert) {
                GameCore::FixedPoint xReligiousPressure =
                    pkLosingCity->GetReligion().PressureNeededForMajority(eNewReligion) *
                    GameCore::FixedPoint(2);
                pkLosingCity->EditReligion().AddReligiousPressure(
                    static_cast<GameCore::City::ReligiousFollowerChangeReason>(9), eNewReligion,
                    xReligiousPressure, GameCore::PlayerTypes::NO_PLAYER);
            }
        } else {
            if (pkPlot->GetCityAttributes().GetDistrictType() == GameCore::DistrictTypes::NO_DISTRICT ||
                pkPlot->GetCityAttributes().IsDistrictComplete()) return false;
            GameCore::DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
            pkLosingCity->EditDistricts().RemoveDistrict(eDistrict);
            pkLosingCity->EditBuildQueue().RemoveDistrict(eDistrict);
            acquiringCity->EditCulture().AnnexPlot(location);
            if (bConvert) {
                GameCore::FixedPoint xReligiousPressure =
                    pkLosingCity->GetReligion().PressureNeededForMajority(eNewReligion) *
                    GameCore::FixedPoint(2);
                pkLosingCity->EditReligion().AddReligiousPressure(
                    static_cast<GameCore::City::ReligiousFollowerChangeReason>(9), eNewReligion,
                    xReligiousPressure, GameCore::PlayerTypes::NO_PLAYER);
            }
        }
    } else {
        eImprovementStolen = pkPlot->GetImprovementType();
        bool bPillaged = pkPlot->IsImprovementPillaged();
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            pkPlot, GameCore::ImprovementTypes::NO_IMPROVEMENT,
            GameCore::PlayerTypes::NO_PLAYER, GameCore::DirectionTypes::NO_DIRECTION, false);
        acquiringCity->EditCulture().AnnexPlot(location);
        if (Context::Globals::EditMap()->GetImprovementBuilder().CanBuildImprovement(
                eImprovementStolen, acquiringCity->GetOwner(),
                GameCore::UnitTypes::NO_UNIT, false)) {
            Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
                pkPlot, eImprovementStolen, acquiringCity->GetOwner(),
                GameCore::DirectionTypes::NO_DIRECTION, false);
            if (bPillaged) Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(
                pkPlot, true, GameCore::PlayerTypes::NO_PLAYER);
            acquiringCity->EditCitizens().ReallocateCitizens();
        }
        if (bConvert) {
            GameCore::FixedPoint xReligiousPressure =
                pkLosingCity->GetReligion().PressureNeededForMajority(eNewReligion) *
                GameCore::FixedPoint(2);
            pkLosingCity->EditReligion().AddReligiousPressure(
                static_cast<GameCore::City::ReligiousFollowerChangeReason>(9), eNewReligion,
                xReligiousPressure, GameCore::PlayerTypes::NO_PLAYER);
        }
    }

    kPlayer.EditDiplomacy().ChangeNumTilesCultureBombed(eOwningPlayer, 1);
    GameCore::Game::Instance* const pGame = Context::Globals::GetGame();
    if (pGame)
        pGame->GetSignals().OnPlotAcquiredFromCultureBomb.Dispatch(acquiringCity->GetOwner(), location,
            stealerLocation, eRemovedWonder, eImprovementStolen, eOwningPlayer);
    return true;
}

// Linux XP2 RVA 0x2be51e0
GameCore::FixedPoint Instance::GetGoldPerPlayerForEmergency() {
    const auto& eras = Definitions::GetEraDefinitions();
    const auto currentEra = Game::Eras::Get().GetCurrentEra();
    const auto* era = eras.At(static_cast<uint>(currentEra));
    if (currentEra == GameCore::EraTypes::NO_ERA || !era) return GameCore::FixedPoint(0);
    const int gold = era->GetChronologyIndex() * Context::Globals::GetParameters()->EMERGENCY_GOLD_PER_MEMBER_PER_ERA();
    return GameCore::FixedPoint(gold);
}

} // namespace GameCore::Rules::Economic
