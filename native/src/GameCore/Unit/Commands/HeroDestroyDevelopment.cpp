#include "GameCore/Unit/Commands/HeroDestroyDevelopment.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d85800
void HeroDestroyDevelopment::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d85880
HeroDestroyDevelopment* HeroDestroyDevelopment::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_DestroyDevelopment.cpp",
        36, 51, 0) HeroDestroyDevelopment();
}

// Linux XP2 RVA 0x2d858f0
HeroDestroyDevelopment::HeroDestroyDevelopment() {
    m_uiCommandTypeHash = Types::DESTROY_DEVELOPMENT;
    Initialize();
}

} // namespace GameCore::Unit::Commands
