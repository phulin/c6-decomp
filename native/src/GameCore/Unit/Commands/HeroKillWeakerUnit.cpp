#include "GameCore/Unit/Commands/HeroKillWeakerUnit.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d87ed0
GameCore::Unit::Commands::HeroKillWeakerUnit::ClassParameters * HeroKillWeakerUnit::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}

// Linux XP2 RVA 0x2d87420
void HeroKillWeakerUnit::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d874a0
HeroKillWeakerUnit* HeroKillWeakerUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_KillWeakerUnit.cpp",
        37, 51, 0) HeroKillWeakerUnit();
}

// Linux XP2 RVA 0x2d87c80
SharedParameters::InstanceRef HeroKillWeakerUnit::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_KillWeakerUnit.cpp",
        196, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d87ec0
const HeroKillWeakerUnit::ClassParameters* HeroKillWeakerUnit::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d87510
HeroKillWeakerUnit::HeroKillWeakerUnit() : m_iRange(1) {
    m_uiCommandTypeHash = Types::KILL_WEAKER_UNIT;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    m_iMovesCost = 1;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iRange = static_cast<int>(command->GetProperty(0x9b2c6706u));
    }
    Initialize();
}

} // namespace GameCore::Unit::Commands
