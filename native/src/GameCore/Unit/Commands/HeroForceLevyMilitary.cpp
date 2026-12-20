#include "GameCore/Unit/Commands/HeroForceLevyMilitary.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d85e90
void HeroForceLevyMilitary::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d85f10
HeroForceLevyMilitary* HeroForceLevyMilitary::Create() {
    return new HeroForceLevyMilitary();
}

// Linux XP2 RVA 0x2d85f80
HeroForceLevyMilitary::HeroForceLevyMilitary() {
    m_uiCommandTypeHash = Types::FORCE_LEVY_MILITARY;
    Initialize();
}

} // namespace GameCore::Unit::Commands
