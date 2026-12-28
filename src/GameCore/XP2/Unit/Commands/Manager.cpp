#include "GameCore/XP2/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/ActivateGreatPerson.hpp"
#include "GameCore/Unit/Commands/Airlift.hpp"
#include "GameCore/Unit/Commands/BuildingProduction.hpp"
#include "GameCore/Unit/Commands/Cancel.hpp"
#include "GameCore/Unit/Commands/CondemnHeretic.hpp"
#include "GameCore/Unit/Commands/Delete.hpp"
#include "GameCore/Unit/Commands/DisperseClan.hpp"
#include "GameCore/Unit/Commands/DistrictProduction.hpp"
#include "GameCore/Unit/Commands/EnterFormation.hpp"
#include "GameCore/Unit/Commands/ExecuteScript.hpp"
#include "GameCore/Unit/Commands/ExitFormation.hpp"
#include "GameCore/Unit/Commands/FormArmy.hpp"
#include "GameCore/Unit/Commands/FormCorps.hpp"
#include "GameCore/Unit/Commands/HarvestWonder.hpp"
#include "GameCore/Unit/Commands/HeroAreaDamageHeal.hpp"
#include "GameCore/Unit/Commands/HeroCompleteDistrict.hpp"
#include "GameCore/Unit/Commands/HeroCreateRandomResource.hpp"
#include "GameCore/Unit/Commands/HeroDestroyDevelopment.hpp"
#include "GameCore/Unit/Commands/HeroForceLevyMilitary.hpp"
#include "GameCore/Unit/Commands/HeroGrantEnvoy.hpp"
#include "GameCore/Unit/Commands/HeroGrantRandomTechBoost.hpp"
#include "GameCore/Unit/Commands/HeroKillWeakerUnit.hpp"
#include "GameCore/Unit/Commands/HeroNavalGoldRaid.hpp"
#include "GameCore/Unit/Commands/HeroResourceInspire.hpp"
#include "GameCore/Unit/Commands/HeroRestoreUnitMoves.hpp"
#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "GameCore/Unit/Commands/Jump.hpp"
#include "GameCore/Unit/Commands/NameUnit.hpp"
#include "GameCore/Unit/Commands/Paradrop.hpp"
#include "GameCore/Unit/Commands/PriorityTarget.hpp"
#include "GameCore/Unit/Commands/ProjectProduction.hpp"
#include "GameCore/Unit/Commands/Promote.hpp"
#include "GameCore/Unit/Commands/RaidClan.hpp"
#include "GameCore/Unit/Commands/SpreadDissent.hpp"
#include "GameCore/Unit/Commands/Unlevy.hpp"
#include "GameCore/Unit/Commands/Upgrade.hpp"
#include "GameCore/Unit/Commands/Wake.hpp"
#include "GameCore/Unit/Commands/WonderProduction.hpp"
#include "GameCore/Unit/Commands/XP2/CondemnHeretic.hpp"
#include "GameCore/Unit/Commands/XP2/DistrictProduction.hpp"
#include "GameCore/Unit/Commands/XP2/PlunderTradeRoute.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/XP2/Unit/Commands/Manager.cpp.h"

namespace GameCore::XP2::Unit::Commands {


// Linux XP2 RVA 0x2d7be40
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Target/Target_Unit_Commands_Manager.cpp",
        57, 51, 0) Manager();
}

// Linux XP2 RVA 0x2d7bed0
void Manager::RegisterCommands() {
    GameCore::Unit::Commands::Wake::Register();
    GameCore::Unit::Commands::Cancel::Register();
    GameCore::Unit::Commands::Delete::Register();
    GameCore::Unit::Commands::EnterFormation::Register();
    GameCore::Unit::Commands::ExitFormation::Register();
    GameCore::Unit::Commands::ActivateGreatPerson::Register();
    GameCore::Unit::Commands::DistrictProduction::Register();
    GameCore::Unit::Commands::FormCorps::Register();
    GameCore::Unit::Commands::FormArmy::Register();
    GameCore::Unit::Commands::CondemnHeretic::Register();
    GameCore::Unit::Commands::NameUnit::Register();
    GameCore::Unit::Commands::WonderProduction::Register();
    GameCore::Unit::Commands::HarvestWonder::Register();
    GameCore::Unit::Commands::Promote::Register();
    GameCore::Unit::Commands::Airlift::Register();
    GameCore::Unit::Commands::Upgrade::Register();
    GameCore::Unit::Commands::Jump::Register();
    GameCore::Unit::Commands::ExecuteScript::Register();
    GameCore::Unit::Commands::BuildingProduction::Register();
    GameCore::Unit::Commands::HeroKillWeakerUnit::Register();
    GameCore::Unit::Commands::HeroTransformUnit::Register();
    GameCore::Unit::Commands::HeroGrantRandomTechBoost::Register();
    GameCore::Unit::Commands::HeroGrantEnvoy::Register();
    GameCore::Unit::Commands::HeroForceLevyMilitary::Register();
    GameCore::Unit::Commands::HeroCompleteDistrict::Register();
    GameCore::Unit::Commands::HeroDestroyDevelopment::Register();
    GameCore::Unit::Commands::HeroRestoreUnitMoves::Register();
    GameCore::Unit::Commands::HeroNavalGoldRaid::Register();
    GameCore::Unit::Commands::HeroResourceInspire::Register();
    GameCore::Unit::Commands::HeroAreaDamageHeal::Register();
    GameCore::Unit::Commands::HeroCreateRandomResource::Register();
    GameCore::Unit::Commands::DisperseClan::Register();
    GameCore::Unit::Commands::RaidClan::Register();
    GameCore::Unit::Commands::Unlevy::Register();
    GameCore::Unit::Commands::PetTheDog::Register();
    GameCore::Unit::Commands::ProjectProduction::Register();
    GameCore::Unit::Commands::Paradrop::Register();
    GameCore::Unit::Commands::PriorityTarget::Register();
    GameCore::Unit::Commands::SpreadDissent::Register();
    GameCore::Unit::Commands::XP2::CondemnHeretic::Register();
    GameCore::Unit::Commands::XP2::DistrictProduction::Register();
    GameCore::Unit::Commands::XP2::NameUnit::Register();
    GameCore::Unit::Commands::XP2::PlunderTradeRoute::Register();
}

} // namespace GameCore::XP2::Unit::Commands

namespace GameCore::XP2::Unit::Commands {
Manager::Manager() = default;
}
