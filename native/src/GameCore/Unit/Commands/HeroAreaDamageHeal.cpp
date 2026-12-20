#include "GameCore/Unit/Commands/HeroAreaDamageHeal.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d83940
void HeroAreaDamageHeal::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d839c0
HeroAreaDamageHeal* HeroAreaDamageHeal::Create() {
    return new HeroAreaDamageHeal();
}

// Linux XP2 RVA 0x2d83a30
HeroAreaDamageHeal::HeroAreaDamageHeal() {
    m_uiCommandTypeHash = Types::AREA_DAMAGE_HEAL;
    if (const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash)) {
        m_iStrength = static_cast<int>(command->GetProperty(0xef75826bu));
    }
    Initialize();
}

} // namespace GameCore::Unit::Commands
