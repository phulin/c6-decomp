#include "GameCore/Unit/Commands/XP2/CondemnHeretic.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d92770
void CondemnHeretic::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d927f0
CondemnHeretic* CondemnHeretic::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_CondemnHeretic.cpp",
        33, 51, 0) CondemnHeretic();
}

// Linux XP2 RVA 0x2d92860
CondemnHeretic::CondemnHeretic() {
    m_uiCommandTypeHash = Types::CONDEMN_HERETIC;
}

} // namespace GameCore::Unit::Commands::XP2
