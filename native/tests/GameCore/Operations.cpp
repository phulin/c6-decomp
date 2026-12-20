#include "GameCore/Unit/Operations/AirAttack.hpp"
#include "GameCore/Unit/Operations/Alert.hpp"
#include "GameCore/Unit/Operations/AutomateExplore.hpp"
#include "GameCore/Unit/Operations/BuildRoute.hpp"
#include "GameCore/Unit/Operations/ClearContamination.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/ConvertBarbarians.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/Unit/Operations/DesignatePark.hpp"
#include "GameCore/Unit/Operations/Disembark.hpp"
#include "GameCore/Unit/Operations/Embark.hpp"
#include "GameCore/Unit/Operations/EvangelizeBelief.hpp"
#include "GameCore/Unit/Operations/ExecuteScript.hpp"
#include "GameCore/Unit/Operations/ExtractArtifact.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Heal.hpp"
#include "GameCore/Unit/Operations/LaunchInquisition.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Unit/Operations/MoveToUnit.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/PillageRoute.hpp"
#include "GameCore/Unit/Operations/PlantForest.hpp"
#include "GameCore/Unit/Operations/RangeAttack.hpp"
#include "GameCore/Unit/Operations/ReBase.hpp"
#include "GameCore/Unit/Operations/ReligiousHeal.hpp"
#include "GameCore/Unit/Operations/RemoveFeature.hpp"
#include "GameCore/Unit/Operations/RemoveHeresy.hpp"
#include "GameCore/Unit/Operations/Repair.hpp"
#include "GameCore/Unit/Operations/RepairRoute.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/Retrain.hpp"
#include "GameCore/Unit/Operations/RouteTo.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/Sleep.hpp"
#include "GameCore/Unit/Operations/SpreadReligion.hpp"
#include "GameCore/Unit/Operations/SpyCounterspy.hpp"
#include "GameCore/Unit/Operations/SpyDisruptRocketry.hpp"
#include "GameCore/Unit/Operations/SpyGainSources.hpp"
#include "GameCore/Unit/Operations/SpyGreatWorkHeist.hpp"
#include "GameCore/Unit/Operations/SpyListeningPost.hpp"
#include "GameCore/Unit/Operations/SpyRecruitPartisans.hpp"
#include "GameCore/Unit/Operations/SpySabotageProduction.hpp"
#include "GameCore/Unit/Operations/SpySiphonFunds.hpp"
#include "GameCore/Unit/Operations/SpyStealTechBoost.hpp"
#include "GameCore/Unit/Operations/SpyTravelNewCity.hpp"
#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Operations/TeleportToCity.hpp"
#include "GameCore/Unit/Operations/Upgrade.hpp"
#include "GameCore/Unit/Operations/WaitFor.hpp"
#include "GameCore/Unit/Operations/XP1/SpyCounterspy.hpp"
#include "GameCore/Unit/Operations/XP1/SpyDisruptRocketry.hpp"
#include "GameCore/Unit/Operations/XP1/SpyFabricateScandal.hpp"
#include "GameCore/Unit/Operations/XP1/SpyFomentUnrest.hpp"
#include "GameCore/Unit/Operations/XP1/SpyGainSources.hpp"
#include "GameCore/Unit/Operations/XP1/SpyGreatWorkHeist.hpp"
#include "GameCore/Unit/Operations/XP1/SpyListeningPost.hpp"
#include "GameCore/Unit/Operations/XP1/SpyNeutralizeGovernor.hpp"
#include "GameCore/Unit/Operations/XP1/SpyRecruitPartisans.hpp"
#include "GameCore/Unit/Operations/XP1/SpySabotageProduction.hpp"
#include "GameCore/Unit/Operations/XP1/SpySiphonFunds.hpp"
#include "GameCore/Unit/Operations/XP1/SpyStealTechBoost.hpp"
#include "GameCore/Unit/Operations/XP1/SpyTravelNewCity.hpp"
#include "GameCore/Unit/Operations/XP1/TeleportToCity.hpp"
#include "GameCore/Unit/Operations/XP2/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/XP2/BuildImprovementAdjacent.hpp"
#include "GameCore/Unit/Operations/XP2/BuildRoute.hpp"
#include "GameCore/Unit/Operations/XP2/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/XP2/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/Unit/Operations/XP2/RemoveFeature.hpp"
#include "GameCore/Unit/Operations/XP2/RemoveImprovement.hpp"
#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Unit/Operations/XP2/SpreadReligion.hpp"
#include "GameCore/Unit/Operations/XP2/SpyBreachDam.hpp"
#include "GameCore/Unit/Operations/XP2/TourismBomb.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include <cassert>

int main() {
    using namespace GameCore;
    assert(!Unit::Operations::MoveTo::ChangeSelectionCycle(nullptr));
    Unit::Operations::Pillage::SetAsRequestImprovementType({}, static_cast<ImprovementTypes>(1));
    assert(Unit::Operations::Pillage::GetRequestImprovementType({}) == ImprovementTypes::NO_IMPROVEMENT);
    City::Operations::Operation city;
    assert(city.eOperation == CityOperationTypes::NO_CITY_OPERATION);
    assert(city.eDirective == ~0u && !city.pkParameters && city.iFlags == 0);
    assert(Unit::Operations::AirAttack::GetOperationHash() == Unit::Operations::Types::AIR_ATTACK);
    assert(Unit::Operations::Alert::GetOperationHash() == Unit::Operations::Types::ALERT);
    assert(Unit::Operations::AutomateExplore::GetOperationHash() == Unit::Operations::Types::AUTOMATE_EXPLORE);
    assert(Unit::Operations::BuildRoute::GetOperationHash() == Unit::Operations::Types::BUILD_ROUTE);
    assert(Unit::Operations::ClearContamination::GetOperationHash() == Unit::Operations::Types::CLEAR_CONTAMINATION);
    assert(Unit::Operations::CoastalRaid::GetOperationHash() == Unit::Operations::Types::COASTAL_RAID);
    assert(Unit::Operations::ConvertBarbarians::GetOperationHash() == Unit::Operations::Types::CONVERT_BARBARIANS);
    assert(Unit::Operations::Deploy::GetOperationHash() == Unit::Operations::Types::DEPLOY);
    assert(Unit::Operations::DesignatePark::GetOperationHash() == Unit::Operations::Types::DESIGNATE_PARK);
    assert(Unit::Operations::Disembark::GetOperationHash() == Unit::Operations::Types::DISEMBARK);
    assert(Unit::Operations::Embark::GetOperationHash() == Unit::Operations::Types::EMBARK);
    assert(Unit::Operations::EvangelizeBelief::GetOperationHash() == Unit::Operations::Types::EVANGELIZE_BELIEF);
    assert(Unit::Operations::ExecuteScript::GetOperationHash() == Unit::Operations::Types::EXECUTE_SCRIPT);
    assert(Unit::Operations::ExtractArtifact::GetOperationHash() == Unit::Operations::Types::EXCAVATE);
    assert(Unit::Operations::Fortify::GetOperationHash() == Unit::Operations::Types::FORTIFY);
    assert(Unit::Operations::FoundCity::GetOperationHash() == Unit::Operations::Types::FOUND_CITY);
    assert(Unit::Operations::FoundReligion::GetOperationHash() == Unit::Operations::Types::FOUND_RELIGION);
    assert(Unit::Operations::HarvestResource::GetOperationHash() == Unit::Operations::Types::HARVEST_RESOURCE);
    assert(Unit::Operations::Heal::GetOperationHash() == Unit::Operations::Types::HEAL);
    assert(Unit::Operations::LaunchInquisition::GetOperationHash() == Unit::Operations::Types::LAUNCH_INQUISITION);
    assert(Unit::Operations::MakeTradeRoute::GetOperationHash() == Unit::Operations::Types::MAKE_TRADE_ROUTE);
    assert(Unit::Operations::MoveTo::GetOperationHash() == Unit::Operations::Types::MOVE_TO);
    assert(Unit::Operations::MoveToUnit::GetOperationHash() == Unit::Operations::Types::MOVE_TO_UNIT);
    assert(Unit::Operations::Pillage::GetOperationHash() == Unit::Operations::Types::PILLAGE);
    assert(Unit::Operations::PillageRoute::GetOperationHash() == Unit::Operations::Types::PILLAGE_ROUTE);
    assert(Unit::Operations::PlantForest::GetOperationHash() == Unit::Operations::Types::PLANT_FOREST);
    assert(Unit::Operations::RangeAttack::GetOperationHash() == Unit::Operations::Types::RANGE_ATTACK);
    assert(Unit::Operations::ReBase::GetOperationHash() == Unit::Operations::Types::REBASE);
    assert(Unit::Operations::ReligiousHeal::GetOperationHash() == Unit::Operations::Types::RELIGIOUS_HEAL);
    assert(Unit::Operations::RemoveFeature::GetOperationHash() == Unit::Operations::Types::REMOVE_FEATURE);
    assert(Unit::Operations::RemoveHeresy::GetOperationHash() == Unit::Operations::Types::REMOVE_HERESY);
    assert(Unit::Operations::Repair::GetOperationHash() == Unit::Operations::Types::REPAIR);
    assert(Unit::Operations::RepairRoute::GetOperationHash() == Unit::Operations::Types::REPAIR_ROUTE);
    assert(Unit::Operations::RestRepair::GetOperationHash() == Unit::Operations::Types::REST_REPAIR);
    assert(Unit::Operations::Retrain::GetOperationHash() == Unit::Operations::Types::RETRAIN);
    assert(Unit::Operations::RouteTo::GetOperationHash() == Unit::Operations::Types::ROUTE_TO);
    assert(Unit::Operations::SkipTurn::GetOperationHash() == Unit::Operations::Types::SKIP_TURN);
    assert(Unit::Operations::Sleep::GetOperationHash() == Unit::Operations::Types::SLEEP);
    assert(Unit::Operations::SpreadReligion::GetOperationHash() == Unit::Operations::Types::SPREAD_RELIGION);
    assert(Unit::Operations::SpyCounterspy::GetOperationHash() == Unit::Operations::Types::SPY_COUNTERSPY);
    assert(Unit::Operations::SpyDisruptRocketry::GetOperationHash() == Unit::Operations::Types::SPY_DISRUPT_ROCKETRY);
    assert(Unit::Operations::SpyGainSources::GetOperationHash() == Unit::Operations::Types::SPY_GAIN_SOURCES);
    assert(Unit::Operations::SpyGreatWorkHeist::GetOperationHash() == Unit::Operations::Types::SPY_GREAT_WORK_HEIST);
    assert(Unit::Operations::SpyListeningPost::GetOperationHash() == Unit::Operations::Types::SPY_LISTENING_POST);
    assert(Unit::Operations::SpyRecruitPartisans::GetOperationHash() == Unit::Operations::Types::SPY_RECRUIT_PARTISANS);
    assert(Unit::Operations::SpySabotageProduction::GetOperationHash() == Unit::Operations::Types::SPY_SABOTAGE_PRODUCTION);
    assert(Unit::Operations::SpySiphonFunds::GetOperationHash() == Unit::Operations::Types::SPY_SIPHON_FUNDS);
    assert(Unit::Operations::SpyStealTechBoost::GetOperationHash() == Unit::Operations::Types::SPY_STEAL_TECH_BOOST);
    assert(Unit::Operations::SpyTravelNewCity::GetOperationHash() == Unit::Operations::Types::SPY_TRAVEL_NEW_CITY);
    assert(Unit::Operations::SwapUnits::GetOperationHash() == Unit::Operations::Types::SWAP_UNITS);
    assert(Unit::Operations::TeleportTo::GetOperationHash() == Unit::Operations::Types::TELEPORT_TO);
    assert(Unit::Operations::TeleportToCity::GetOperationHash() == Unit::Operations::Types::TELEPORT_TO_CITY);
    assert(Unit::Operations::Upgrade::GetOperationHash() == Unit::Operations::Types::UPGRADE);
    assert(Unit::Operations::WaitFor::GetOperationHash() == Unit::Operations::Types::WAIT_FOR);
    assert(Unit::Operations::XP1::SpyCounterspy::GetOperationHash() == Unit::Operations::Types::SPY_COUNTERSPY);
    assert(Unit::Operations::XP1::SpyDisruptRocketry::GetOperationHash() == Unit::Operations::Types::SPY_DISRUPT_ROCKETRY);
    assert(Unit::Operations::XP1::SpyFabricateScandal::GetOperationHash() == Unit::Operations::Types::SPY_FABRICATE_SCANDAL);
    assert(Unit::Operations::XP1::SpyFomentUnrest::GetOperationHash() == Unit::Operations::Types::SPY_FOMENT_UNREST);
    assert(Unit::Operations::XP1::SpyGainSources::GetOperationHash() == Unit::Operations::Types::SPY_GAIN_SOURCES);
    assert(Unit::Operations::XP1::SpyGreatWorkHeist::GetOperationHash() == Unit::Operations::Types::SPY_GREAT_WORK_HEIST);
    assert(Unit::Operations::XP1::SpyListeningPost::GetOperationHash() == Unit::Operations::Types::SPY_LISTENING_POST);
    assert(Unit::Operations::XP1::SpyNeutralizeGovernor::GetOperationHash() == Unit::Operations::Types::SPY_NEUTRALIZE_GOVERNOR);
    assert(Unit::Operations::XP1::SpyRecruitPartisans::GetOperationHash() == Unit::Operations::Types::SPY_RECRUIT_PARTISANS);
    assert(Unit::Operations::XP1::SpySabotageProduction::GetOperationHash() == Unit::Operations::Types::SPY_SABOTAGE_PRODUCTION);
    assert(Unit::Operations::XP1::SpySiphonFunds::GetOperationHash() == Unit::Operations::Types::SPY_SIPHON_FUNDS);
    assert(Unit::Operations::XP1::SpyStealTechBoost::GetOperationHash() == Unit::Operations::Types::SPY_STEAL_TECH_BOOST);
    assert(Unit::Operations::XP1::SpyTravelNewCity::GetOperationHash() == Unit::Operations::Types::SPY_TRAVEL_NEW_CITY);
    assert(Unit::Operations::XP1::TeleportToCity::GetOperationHash() == Unit::Operations::Types::TELEPORT_TO_CITY);
    assert(Unit::Operations::XP2::BuildImprovement::GetOperationHash() == Unit::Operations::Types::BUILD_IMPROVEMENT);
    assert(Unit::Operations::XP2::BuildImprovementAdjacent::GetOperationHash() == Unit::Operations::Types::BUILD_IMPROVEMENT_ADJACENT);
    assert(Unit::Operations::XP2::BuildRoute::GetOperationHash() == Unit::Operations::Types::BUILD_ROUTE);
    assert(Unit::Operations::XP2::CoastalRaid::GetOperationHash() == Unit::Operations::Types::COASTAL_RAID);
    assert(Unit::Operations::XP2::MakeTradeRoute::GetOperationHash() == Unit::Operations::Types::MAKE_TRADE_ROUTE);
    assert(Unit::Operations::XP2::Pillage::GetOperationHash() == Unit::Operations::Types::PILLAGE);
    assert(Unit::Operations::XP2::RemoveFeature::GetOperationHash() == Unit::Operations::Types::REMOVE_FEATURE);
    assert(Unit::Operations::XP2::RemoveImprovement::GetOperationHash() == Unit::Operations::Types::REMOVE_IMPROVEMENT);
    assert(Unit::Operations::XP2::Repair::GetOperationHash() == Unit::Operations::Types::REPAIR);
    assert(Unit::Operations::XP2::SpreadReligion::GetOperationHash() == Unit::Operations::Types::SPREAD_RELIGION);
    assert(Unit::Operations::XP2::SpyBreachDam::GetOperationHash() == Unit::Operations::Types::SPY_BREACH_DAM);
    assert(Unit::Operations::XP2::TourismBomb::GetOperationHash() == Unit::Operations::Types::TOURISM_BOMB);
    return 0;
}
