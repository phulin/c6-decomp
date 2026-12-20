#include "GameCore/Unit/Commands/HeroResourceInspire.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d88ac0
void HeroResourceInspire::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d88b40
HeroResourceInspire* HeroResourceInspire::Create() {
    return new HeroResourceInspire();
}

// Linux XP2 RVA 0x2d88bb0
HeroResourceInspire::HeroResourceInspire() {
    m_uiCommandTypeHash = Types::RESOURCE_INSPIRE;
    if (const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash)) {
        m_iRewardScience = static_cast<int>(command->GetProperty(0xb831a0ccu));
        m_iRewardCulture = static_cast<int>(command->GetProperty(0x698f0d8fu));
    }
    Initialize();
}

} // namespace GameCore::Unit::Commands
