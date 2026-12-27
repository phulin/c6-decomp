#include "Platform/Memory.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/XP2/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/XP2/Upgrade.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Commands/ManageCitizen.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/NameCity.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Commands/SetFocus.hpp"
#include "GameCore/City/Commands/SwapTileOwner.hpp"
#include "GameCore/City/Commands/WMDStrike.hpp"
#include "GameCore/City/Commands/XP1/Destroy.hpp"
#include "GameCore/City/Commands/XP2/Purchase.hpp"
#include "GameCore/City/Operations/Build.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Rules/Manager.hpp"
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
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Unit/Operations/AirAttack.hpp"
#include "GameCore/Unit/Operations/Alert.hpp"
#include "GameCore/Unit/Operations/AutomateExplore.hpp"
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
#include "GameCore/Unit/Operations/Manager.hpp"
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
#include "GameCore/Unit/Operations/RepairRoute.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/Retrain.hpp"
#include "GameCore/Unit/Operations/RouteTo.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Unit/Operations/Sleep.hpp"
#include "GameCore/Unit/Operations/SpreadReligion.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/SwapUnits.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Operations/TeleportToCity.hpp"
#include "GameCore/Unit/Operations/Upgrade.hpp"
#include "GameCore/Unit/Operations/WaitFor.hpp"
#include "GameCore/Unit/Operations/WMDStrike.hpp"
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
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "au/GameCore/XP2/Game/Instance.cpp.h"

namespace GameCore::XP2::Game {

// Linux XP2 RVA 0x2d76b70
Instance::Instance(GameCore::Context::Instance * pkParent)
    : GameCore::Game::Instance(pkParent) {}

// Linux XP2 RVA 0x2d76b90
GameCore::Player::Manager * Instance::CreatePlayerManager() {
    auto * manager = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.cpp", 192, 51, 0)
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.cpp", 369, 51, 0)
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
