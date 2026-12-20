#include "GameCore/City/Commands/XP1/Destroy.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"

namespace GameCore::City::Commands::XP1 {

// Linux XP2 RVA 0x281ff30
GameCore::City::Commands::XP1::Destroy * Destroy::Create() { return new Destroy(); }

// Linux XP2 RVA 0x281ffa0
Destroy::Destroy() = default;

// Linux XP2 RVA 0x281ff00
void Destroy::Register() {
    Manager::Edit().Register(Create());
}

} // namespace GameCore::City::Commands::XP1
