#include "Civ6/Src/GameCore/XP2/Target/Target_Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Airlift.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_BuildingProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Cancel.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_CondemnHeretic.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Delete.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DisperseClan.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DistrictProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormArmy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormCorps.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_HarvestWonder.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_AreaDamageHeal.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CompleteDistrict.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CreateRandomResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_DestroyDevelopment.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ForceLevyMilitary.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantEnvoy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantRandomTechBoost.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_KillWeakerUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_NavalGoldRaid.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ResourceInspire.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_TransformUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Jump.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_NameUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Paradrop.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_PriorityTarget.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_ProjectProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_RaidClan.h"
#include "Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Unlevy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Upgrade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Wake.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_WonderProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_CondemnHeretic.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_DistrictProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_PlunderTradeRoute.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PetTheDog.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/XP2/Unit/Commands/Manager.cpp.h"

namespace GameCore::XP2::Unit::Commands {

// Linux XP2 RVA 0x2d7be40
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_TARGET("Target_Unit_Commands_Manager.cpp"),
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
