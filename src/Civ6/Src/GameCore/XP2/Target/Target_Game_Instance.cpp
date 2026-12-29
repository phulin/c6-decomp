#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitCommands/XP2_Unit_Commands_Upgrade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_ManageCitizen.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_NameCity.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_CityFocus.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_SwapTileOwner.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_WMDStrike.h"
#include "Civ6/Src/GameCore/Shared/XP1/CityCommands/XP1_City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Shared/XP2/CItyCommands/XP2_City_Commands_Purchase.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/CityOperations/XP2_City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Appeal/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Buildings/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Civics/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Civilizations/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Diplomacy/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Governments/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Religions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Techs/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Yields/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AirAttack.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Alert.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AutomateExplore.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ClearContamination.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ConvertBarbarians.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Deploy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_DesignatePark.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Disembark.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Embark.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_EvangelizeBelief.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExecuteScript.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExtractArtifact.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Heal.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_LaunchInquisition.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveToUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_PillageRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_PlantForest.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RangeAttack.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReBase.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReligiousHeal.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveFeature.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveHeresy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RepairRoute.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Retrain.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RouteTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Sleep.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyZombify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportToCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Upgrade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WaitFor.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WMDStrike.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyCounterspy.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyDisruptRocketry.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyFabricateScandal.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyFomentUnrest.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyGainSources.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyGreatWorkHeist.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyListeningPost.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyNeutralizeGovernor.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyRecruitPartisans.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpySabotageProduction.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpySiphonFunds.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyStealTechBoost.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyTravelNewCity.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovement.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildImprovementAdjacent.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_BuildRoute.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_RemoveFeature.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_RemoveImprovement.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Repair.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_SpyBreachDam.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_CauseDisaster.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.h"
#include "au/GameCore/XP2/Game/Instance.cpp.h"

namespace GameCore::XP2::Game {

// Linux XP2 RVA 0x2d76b70
Instance::Instance(GameCore::Context::Instance * pkParent)
    : GameCore::Game::Instance(pkParent) {}

// Linux XP2 RVA 0x2d76b90
GameCore::Player::Manager * Instance::CreatePlayerManager() {
    auto * manager = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_TARGET("Target_Game_Instance.cpp"), 192, 51, 0)
        GameCore::Player::Manager();
    GameCore::Player::Manager::SetInstance(manager);
    GameCore::Player::Bonuses::Register("Bonuses", GameCore::Player::Bonuses::Create);
    GameCore::Player::Governors::Register("Governors", GameCore::Player::Governors::Create);
    GameCore::Player::Congress::Register("Congress", GameCore::Player::Congress::Create);
    GameCore::AI::Governors::Register("AIGovernors", GameCore::AI::Governors::Create);
    return manager;
}

// Linux XP2 RVA 0x2d76d20
void Instance::RegisterComponents() {
    GameCore::Game::Instance::RegisterComponents();
    GameCore::Unit::Manager::RegisterComponent("UnitManager", GameCore::Unit::Manager::CreateComponent);
    GameCore::Reporting::Notification::Manager::RegisterComponent("Notifications", GameCore::XP2::Reporting::Notification::Manager::CreateComponent);
    GameCore::ObjectPairing::Manager::RegisterComponent("ObjectPairing", GameCore::ObjectPairing::Manager::CreateComponent);
    GameCore::Unit::Commands::Manager::RegisterComponent("UnitCommands", GameCore::XP2::Unit::Commands::Manager::CreateComponent);
    GameCore::Unit::Operations::Manager::RegisterComponent("UnitOperations", GameCore::Unit::Operations::Manager::CreateComponent);
    GameCore::Unit::Upgrade::Manager::RegisterComponent("UnitUpgrade", GameCore::Unit::Upgrade::Manager::CreateComponent);
    GameCore::City::Commands::Manager::RegisterComponent("CityCommands", GameCore::City::Commands::Manager::CreateComponent);
    GameCore::City::Operations::Manager::RegisterComponent("CityOperations", GameCore::City::Operations::Manager::CreateComponent);
    GameCore::Game::Fallout::Manager::RegisterComponent("FalloutManager", GameCore::Game::Fallout::Manager::CreateComponent);
    GameCore::Game::Culture::RegisterComponent("Culture", GameCore::Game::Culture::CreateComponent);
    GameCore::Game::Religion::RegisterComponent("GameReligion", GameCore::Game::Religion::CreateComponent);
    GameCore::Game::NationalParks::RegisterComponent("GameNationalParks", GameCore::Game::NationalParks::CreateComponent);
    GameCore::Game::Archaeology::RegisterComponent("GameArchaeology", GameCore::Game::Archaeology::CreateComponent);
    GameCore::Barbarian::Manager::RegisterComponent("BarbarianManager", GameCore::Barbarian::Manager::CreateComponent);
    GameCore::Game::DiplomaticRelations::RegisterComponent("DiplomaticRelations", GameCore::Game::DiplomaticRelations::CreateComponent);
    GameCore::Game::Gossip::Manager::RegisterComponent("GossipManager", GameCore::Game::Gossip::Manager::CreateComponent);
    GameCore::Trade::Manager::RegisterComponent("TradeManager", GameCore::Trade::Manager::CreateComponent);
    GameCore::Game::NameManager::RegisterComponent("NameManager", GameCore::Game::NameManager::CreateComponent);
    GameCore::Game::GreatPeople::RegisterComponent("GreatPeople", GameCore::Game::GreatPeople::CreateComponent);
    GameCore::FreeCities::Manager::RegisterComponent("FreeCitiesManager", GameCore::FreeCities::Manager::CreateComponent);
    GameCore::Emergency::Manager::RegisterComponent("EmergencyManager", GameCore::Emergency::Manager::CreateComponent);
    GameCore::Game::Eras::RegisterComponent("GameEras", GameCore::Game::Eras::CreateComponent);
    GameCore::Game::History::Manager::RegisterComponent("HistoryManager", GameCore::Game::History::Manager::CreateComponent);
    GameCore::Game::SecretSocietyManager::RegisterComponent("SecretSocietyManager", GameCore::Game::SecretSocietyManager::CreateComponent);
    GameCore::Game::Stats::RegisterComponent("GameStats", GameCore::Game::Stats::CreateComponent);
    GameCore::Game::Techs::RegisterComponent("Techs", GameCore::Game::Techs::CreateComponent);
    GameCore::Game::HeroesManager::RegisterComponent("HeroesManager", GameCore::Game::HeroesManager::CreateComponent);
    GameCore::Game::Climate::Manager::RegisterComponent("GameClimate", GameCore::Game::Climate::Manager::CreateComponent);
    GameCore::Game::RandomEvents::RegisterComponent("RandomEvents", GameCore::Game::RandomEvents::CreateComponent);
    GameCore::Congress::Manager::RegisterComponent("WorldCongress", GameCore::Congress::Manager::CreateComponent);
    GameCore::AI::BehaviorTree::Factory::RegisterComponent("BehaviorTreeFactory", GameCore::AI::BehaviorTree::Factory::CreateComponent);
    GameCore::Game::Economic::Manager::RegisterComponent("GameEconomic", GameCore::Game::Economic::Manager::CreateComponent);
    GameCore::Quests::Manager::RegisterComponent("GameQuests", GameCore::Quests::Manager::CreateComponent);
    GameCore::Boost::Manager::RegisterComponent("BoostManager", GameCore::Boost::Manager::CreateComponent);
    GameCore::Rules::Manager::Get().Register("APPEAL", GameCore::Rules::Appeal::Create);
    GameCore::Rules::Manager::Get().Register("BUILDINGS", GameCore::Rules::Buildings::Create);
    GameCore::Rules::Manager::Get().Register("CITIES", GameCore::Rules::Cities::Create);
    GameCore::Rules::Manager::Get().Register("CIVICS", GameCore::Rules::Civics::Create);
    GameCore::Rules::Manager::Get().Register("CIVILIZATIONS", GameCore::Rules::Civilizations::Create);
    GameCore::Rules::Manager::Get().Register("COMBAT", GameCore::Rules::Combat::Create);
    GameCore::Rules::Manager::Get().Register("DIPLOMACY", GameCore::Rules::Diplomacy::Create);
    GameCore::Rules::Manager::Get().Register("DISTRICTS", GameCore::Rules::Districts::Create);
    GameCore::Rules::Manager::Get().Register("ECONOMIC", GameCore::Rules::Economic::Create);
    GameCore::Rules::Manager::Get().Register("ERA", GameCore::Rules::Era::Create);
    GameCore::Rules::Manager::Get().Register("ESPIONAGE", GameCore::Rules::Espionage::Create);
    GameCore::Rules::Manager::Get().Register("GOVERNMENTS", GameCore::Rules::Governments::Create);
    GameCore::Rules::Manager::Get().Register("IMPROVEMENT", GameCore::Rules::Improvements::Create);
    GameCore::Rules::Manager::Get().Register("MOVEMENT", GameCore::Rules::Movement::Create);
    GameCore::Rules::Manager::Get().Register("PLACEMENT", GameCore::Rules::Placement::Create);
    GameCore::Rules::Manager::Get().Register("PLAYERS", GameCore::Rules::Players::Create);
    GameCore::Rules::Manager::Get().Register("RELIGIONS", GameCore::Rules::Religions::Create);
    GameCore::Rules::Manager::Get().Register("TECHS", GameCore::Rules::Techs::Create);
    GameCore::Rules::Manager::Get().Register("UNITS", GameCore::Rules::Units::Create);
    GameCore::Rules::Manager::Get().Register("YIELDS", GameCore::Rules::Yields::Create);
}

// Linux XP2 RVA 0x2d77d80
void Instance::InitializeComponents() {
    GameCore::Game::Instance::InitializeComponents();
    GameCore::City::Commands::XP2::Purchase::Register();
    GameCore::City::Commands::RangeAttack::Register();
    GameCore::City::Commands::SetFocus::Register();
    GameCore::City::Commands::ManageCitizen::Register();
    GameCore::City::Commands::XP1::Destroy::Register();
    GameCore::City::Commands::WMDStrike::Register();
    GameCore::City::Commands::SwapTileOwner::Register();
    GameCore::City::Commands::NameCity::Register();
    GameCore::City::Operations::Build::Register();
    GameCore::City::Operations::XP2::Build::Register();
    GameCore::Unit::Operations::MoveTo::Register();
    GameCore::Unit::Operations::MoveToUnit::Register();
    GameCore::Unit::Operations::RouteTo::Register();
    GameCore::Unit::Operations::SwapUnits::Register();
    GameCore::Unit::Operations::Embark::Register();
    GameCore::Unit::Operations::Disembark::Register();
    GameCore::Unit::Operations::RangeAttack::Register();
    GameCore::Unit::Operations::AirAttack::Register();
    GameCore::Unit::Operations::AutomateExplore::Register();
    GameCore::Unit::Operations::WMDStrike::Register();
    GameCore::Unit::Operations::CoastalRaid::Register();
    GameCore::Unit::Operations::Deploy::Register();
    GameCore::Unit::Operations::ReBase::Register();
    GameCore::Unit::Operations::FoundCity::Register();
    GameCore::Unit::Operations::FoundReligion::Register();
    GameCore::Unit::Operations::RemoveHeresy::Register();
    GameCore::Unit::Operations::SpreadReligion::Register();
    GameCore::Unit::Operations::EvangelizeBelief::Register();
    GameCore::Unit::Operations::LaunchInquisition::Register();
    GameCore::Unit::Operations::ConvertBarbarians::Register();
    GameCore::Unit::Operations::ExtractArtifact::Register();
    GameCore::Unit::Operations::WaitFor::Register();
    GameCore::Unit::Operations::XP2::BuildImprovement::Register();
    GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::Register();
    GameCore::Unit::Operations::XP2::BuildRoute::Register();
    GameCore::Unit::Operations::HarvestResource::Register();
    GameCore::Unit::Operations::PlantForest::Register();
    GameCore::Unit::Operations::RemoveFeature::Register();
    GameCore::Unit::Operations::XP2::RemoveImprovement::Register();
    GameCore::Unit::Operations::Retrain::Register();
    GameCore::Unit::Operations::SkipTurn::Register();
    GameCore::Unit::Operations::Sleep::Register();
    GameCore::Unit::Operations::Upgrade::Register();
    GameCore::Unit::Operations::Fortify::Register();
    GameCore::Unit::Operations::RestRepair::Register();
    GameCore::Unit::Operations::Heal::Register();
    GameCore::Unit::Operations::Pillage::Register();
    GameCore::Unit::Operations::PillageRoute::Register();
    GameCore::Unit::Operations::XP2::RemoveFeature::Register();
    GameCore::Unit::Operations::XP2::Repair::Register();
    GameCore::Unit::Operations::RepairRoute::Register();
    GameCore::Unit::Operations::XP2::MakeTradeRoute::Register();
    GameCore::Unit::Operations::TeleportTo::Register();
    GameCore::Unit::Operations::TeleportToCity::Register();
    GameCore::Unit::Operations::DesignatePark::Register();
    GameCore::Unit::Operations::XP1::SpyCounterspy::Register();
    GameCore::Unit::Operations::XP1::SpyDisruptRocketry::Register();
    GameCore::Unit::Operations::XP1::SpyGainSources::Register();
    GameCore::Unit::Operations::XP1::SpyGreatWorkHeist::Register();
    GameCore::Unit::Operations::XP1::SpyListeningPost::Register();
    GameCore::Unit::Operations::XP1::SpyRecruitPartisans::Register();
    GameCore::Unit::Operations::XP1::SpySabotageProduction::Register();
    GameCore::Unit::Operations::XP1::SpySiphonFunds::Register();
    GameCore::Unit::Operations::XP1::SpyStealTechBoost::Register();
    GameCore::Unit::Operations::XP1::SpyTravelNewCity::Register();
    GameCore::Unit::Operations::ClearContamination::Register();
    GameCore::Unit::Operations::Alert::Register();
    GameCore::Unit::Operations::ReligiousHeal::Register();
    GameCore::Unit::Operations::ExecuteScript::Register();
    GameCore::Unit::Operations::XP1::SpyFabricateScandal::Register();
    GameCore::Unit::Operations::XP1::SpyFomentUnrest::Register();
    GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor::Register();
    GameCore::Unit::Operations::XP2::CoastalRaid::Register();
    GameCore::Unit::Operations::XP2::Pillage::Register();
    GameCore::Unit::Operations::XP2::SpreadReligion::Register();
    GameCore::Unit::Operations::XP2::TourismBomb::Register();
    GameCore::Unit::Operations::XP2::SpyBreachDam::Register();
    GameCore::Unit::Operations::XP3::CauseDisaster::Register();
    GameCore::Unit::Operations::XP3::SacrificeUnit::Register();
    GameCore::Unit::Operations::SpyZombify::Register();
    GameCore::Unit::Commands::XP2::Upgrade::Register();
}

// Linux XP2 RVA 0x2d77f20
GameCore::Map::Instance * Instance::CreateMap() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_TARGET("Target_Game_Instance.cpp"), 369, 51, 0)
        GameCore::XP2::Map::Instance(this);
}

// Linux XP2 RVA 0x2d77fa0
void Instance::DoBeginTurn() {
    EditMap().DoTurn();
    GameCore::Game::Climate::Manager::Edit().GameCore::Game::Climate::Manager::DoTurn();
    GameCore::Trade::Manager::Edit().DoTurn();
    GameCore::Game::GreatPeople::Edit().DoTurn();
    GameCore::Game::Religion::Edit().GameCore::Game::Religion::DoTurn();
    GameCore::Quests::Manager::Edit().GameCore::Quests::Manager::DoTurn();
    GameCore::Game::RandomEvents::Edit().GameCore::Game::RandomEvents::DoTurn();
    GameCore::Game::Fallout::Manager::Edit().DoTurn();
    GameCore::Game::DiplomaticRelations::Edit().DoTurn();
    GameCore::Game::Eras::Edit().DoTurn();
    GameCore::Emergency::Manager::Edit().DoTurn();
    GameCore::Congress::Manager::Edit().DoTurn();
    GameCore::Game::Economic::Manager::Edit().DoTurn();
    GameCore::Game::HeroesManager::Edit().GameCore::Game::HeroesManager::DoTurn();
}

} // namespace GameCore::XP2::Game
