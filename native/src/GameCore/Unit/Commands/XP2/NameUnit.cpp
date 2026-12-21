#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d937f0
GameCore::Unit::Commands::XP2::NameUnit * NameUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.cpp",
        28, 51, 0) NameUnit();
}

// Linux XP2 RVA 0x2d93860
NameUnit::NameUnit() = default;

// Linux XP2 RVA 0x2d93770
void NameUnit::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands::XP2
