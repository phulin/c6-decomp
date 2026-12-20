#include "GameCore/Unit/Commands/HeroDestroyDevelopment.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d85800
void HeroDestroyDevelopment::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d85880
HeroDestroyDevelopment* HeroDestroyDevelopment::Create() {
    return new HeroDestroyDevelopment();
}

// Linux XP2 RVA 0x2d858f0
HeroDestroyDevelopment::HeroDestroyDevelopment() {
    m_uiCommandTypeHash = Types::DESTROY_DEVELOPMENT;
    Initialize();
}

} // namespace GameCore::Unit::Commands
