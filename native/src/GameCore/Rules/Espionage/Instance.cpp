#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "FixedPointT.inl"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Instance.inl"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

namespace Localization {
String Lookup(const char* key);
}

template<class T>
Localization::String& operator<<(Localization::String&, T);

// Linux XP2 RVA 0x2be6310
void GameCore::Rules::Espionage::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Espionage {

// Linux XP2 RVA 0x2be6280
bool Instance::IsKindOf(uint type) const {
    if (type == 0x34668093) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2be62a0
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0x34668093;
}

// Linux XP2 RVA 0x2be62f0
void Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bea510
uint Instance::GetID() const { return 0x34668093; }

} // namespace GameCore::Rules::Espionage

namespace GameCore::Rules::Espionage {

// Linux XP2 RVA 0x2be62b0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Espionage

namespace GameCore::Rules::Espionage {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2be61f0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Espionage.cpp",
            51, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be6270
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be62e0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be6300
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2be6320
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

static constexpr int iThreeDieSixProb[] = {
    0, 0, 0, 1, 3, 6, 10, 15, 21, 25, 27, 27, 25, 21, 15, 10, 6, 3, 1
};

// Linux XP2 RVA 0x2be98f0
int Instance::GetNumRollsForResult(int low, int high) {
    int sum = 0;
    for (int roll = low; roll <= high; ++roll) sum += iThreeDieSixProb[roll];
    return sum;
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

// Linux XP2 RVA 0x2be6470
Instance::ResultsArray Instance::GetResultsArray(UnitOperationTypes operation, const Unit::Instance* spy,
                                                const Unit::Instance* counter, const PlotCoord& location) {
    ResultsArray weights;
    weights.resize(6, 0);
    const int roll = ComputeNeededDieRoll(operation, spy, counter, location);
    int first = roll;
    if (first > 18) first = 18;
    if (first < 8) first = 8;
    weights[5] = GetNumRollsForResult(first, 18);
    int next = roll - 2;
    if (next > 17) next = 17;
    if (next < 7) next = 7;
    weights[4] = GetNumRollsForResult(next, first - 1);
    first = next;
    next = roll - 3;
    if (next > 16) next = 16;
    if (next < 6) next = 6;
    weights[3] = GetNumRollsForResult(next, first - 1);
    first = next;
    next = roll - 5;
    if (next > 15) next = 15;
    if (next < 5) next = 5;
    weights[2] = GetNumRollsForResult(next, first - 1);
    first = next;
    next = roll - 7;
    if (next > 14) next = 14;
    if (next < 4) next = 4;
    weights[1] = GetNumRollsForResult(next, first - 1);
    weights[0] = GetNumRollsForResult(3, next - 1);
    return weights;
}

// Linux XP2 RVA 0x2be74c0
Instance::ResultsArray Instance::GetEscapeResultsArray(Unit::Instance* spy, Unit::Instance* counter, bool police) {
    ResultsArray weights;
    weights.resize(6, 0);
    const int roll = ComputeEscapeNeededDieRoll(spy, counter, police);
    weights[5] = 0;
    weights[4] = 0;
    weights[3] = 0;
    weights[2] = GetNumRollsForResult(roll, 18);
    weights[1] = GetNumRollsForResult(roll - 2, roll - 1);
    weights[0] = GetNumRollsForResult(3, roll - 3);
    return weights;
}

// Linux XP2 RVA 0x2be7bd0
bool Instance::IsCityCenterContaminated(const City::Instance* city) {
    if (city) {
        const auto* center = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(DistrictTypes::DISTRICT_CITY_CENTER));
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

// Linux XP2 RVA 0x2be9920
int Instance::ComputeEscapeNeededDieRoll(Unit::Instance* spy, Unit::Instance* counter, bool police) {
    Context::Globals::GetPlayer(spy->GetOwner());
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

// Linux XP2 RVA 0x2be9b90
void Instance::DisplaceSpiesOnAlliance(const City::Instance* city, PlayerTypes ally) {
    if (city && ally != PlayerTypes::NO_PLAYER)
        DisplacePlayerSpiesFromCity(city, ally, EspionageCityDisplacementReasonTypes::DISPLACEMENT_REASON_ALLIANCE);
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
        if (unitIterator->IsDelayedDeath()) continue;
        const auto definition = unitIterator->GetDefinition();
        if (!definition) continue;
        if (!unitIterator->GetDefinition()->IsSpy()) continue;
        if (!unitIterator->GetPlot()) continue;
        const auto owningCity = unitIterator->GetPlot()->GetCityAttributes().GetOwningCity();
        if (!(owningCity == city->GetComponentID())) continue;

        auto* spy = Unit::CManager::EditUnit(unitIterator->GetComponentID());
        Unit::Operations::Manager::Edit().Clear(spy);
        Unit::Operations::Manager::Edit().SetActivityType(spy, UnitActivityTypes::ACTIVITY_AWAKE);
        ResetSpyData(spy);

        if (auto* capital = owner.GetCities().GetCapitalCity()) {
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
            Reporting::Notification::Send(spy->GetOwner(), Reporting::Notification::Type(0xb89fc9ccu),
                                          spy->GetLocation(), message, summary);
        } else {
            Unit::Manager::Edit().Kill(spy, true, PlayerTypes::NO_PLAYER);
        }
    }
}

// Linux XP2 RVA 0x2be9f80
void Instance::DisplaceSpiesOnCityCapture(const City::Instance* city) {
    for (auto player : Player::Manager::GetInstance().GetAliveMajorIDs())
        DisplacePlayerSpiesFromCity(city, player, EspionageCityDisplacementReasonTypes::DISPLACEMENT_REASON_CITY_CAPTURED);
}

// Linux XP2 RVA 0x2be9530
int Instance::ComputeNeededDieRoll(UnitOperationTypes operation, const Unit::Instance* spy,
                                   const Unit::Instance* counter, const PlotCoord& location) {
    int result = 0;
    if (spy->GetPlot()) {
        const auto& player = Context::Globals::GetPlayer(spy->GetOwner());
        const auto* definition = Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(operation));
        if (definition) {
            const int base = definition->GetBaseProbability();
            int operationBonus = spy->GetExperience().GetLevel() - 1;
            operationBonus *= definition->GetLevelProbChange();
            operationBonus += spy->GetEspionage().GetEspionageBonus(operation, true);
            if (const auto* plot = Context::Globals::GetMap()->GetPlot(location)) {
                if (player.GetEspionage().IsCityWithSources(plot->GetCityAttributes().GetOwningCity()))
                    operationBonus += Context::Globals::GetParameters()->ESPIONAGE_BONUS_GAIN_SOURCES();
            }
            int bonus = player.GetEspionage().GetGlobalOffenseBonus();
            bonus += operationBonus;
            bonus += player.GetEspionage().GetPromotionGlobalOffenseBonus();
            if (counter) {
                int counterLevel = counter->GetExperience().GetLevel();
                const int adjacentBoost = counter->GetEspionage().GetCounterSpyAdjacentLevelBoost();
                if (adjacentBoost > 0 &&
                    Context::Globals::GetMap()->GetPlotDistance(location, counter->GetLocation()) < 2)
                    counterLevel += adjacentBoost;
                bonus -= definition->GetEnemyProbChange();
                bonus -= counter->GetEspionage().GetEspionageBonus(operation, false);
                --counterLevel;
                bonus -= counterLevel * definition->GetEnemyLevelProbChange();
            }
            const auto* defender = Player::Manager::Get().GetValidPlayer(spy->GetPlot()->GetOwner());
            if (defender) {
                bonus -= defender->GetEspionage().GetPromotionGlobalDefenseBonus();
                if (const auto* targetPlot = Context::Globals::GetMap()->GetPlot(location)) {
                    const auto targetOwner = targetPlot->GetOwner();
                    if (targetOwner != PlayerTypes::NO_PLAYER) {
                        bonus -= Context::Globals::GetPlayer(targetOwner).GetEspionage().GetGlobalDefenseBonus();
                        for (auto district = defender->GetDistricts().Begin();
                             district != defender->GetDistricts().End(); ++district) {
                            if (district.operator->()->IsComplete() && !district.operator->()->IsPillaged() &&
                                district.operator->()->GetWithinOneHexEspionageDefenseBonus() > 0) {
                                const auto& candidate = district.operator*();
                                if (Context::Globals::GetMap()->GetPlotDistance(location, candidate.GetLocation()) < 2)
                                    bonus -= candidate.GetWithinOneHexEspionageDefenseBonus();
                            }
                        }
                    }
                    const auto* city = City::CManager::GetCity(targetPlot->GetCityAttributes().GetOwningCity());
                    if (city) bonus -= city->GetEspionageDefenseBonus();
                }
                result = base - bonus;
            }
        }
    }
    return result;
}

} // namespace GameCore::Rules::Espionage
