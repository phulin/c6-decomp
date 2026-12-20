#include "GameCore/City/Commands/XP2/Purchase.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"

namespace GameCore::City::Commands::XP2 {

// Linux XP2 RVA 0x2704f60
GameCore::City::Commands::XP2::Purchase * Purchase::Create() { return new Purchase(); }

// Linux XP2 RVA 0x2704fd0
Purchase::Purchase() = default;

// Linux XP2 RVA 0x2704f30
void Purchase::Register() {
    Manager::Edit().Register(Create());
}

} // namespace GameCore::City::Commands::XP2
