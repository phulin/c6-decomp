#include "GameCore/Unit/Commands/HeroForceLevyMilitary.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d85e90
void HeroForceLevyMilitary::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d85f10
HeroForceLevyMilitary* HeroForceLevyMilitary::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ForceLevyMilitary.cpp",
        35, 51, 0) HeroForceLevyMilitary();
}

// Linux XP2 RVA 0x2d85f80
HeroForceLevyMilitary::HeroForceLevyMilitary() {
    m_uiCommandTypeHash = Types::FORCE_LEVY_MILITARY;
    Initialize();
}

} // namespace GameCore::Unit::Commands
