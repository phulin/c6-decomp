#include "GameCore/Unit/Commands/Unlevy.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/Unlevy.cpp.h"

namespace GameCore::Unit::Commands {















} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void Unlevy::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void Unlevy::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    GameCore::Unit::Manager::Edit().ChangeOwner(
        pkUnit, pkUnit->GetOriginalOwner(), false, true, nullptr);
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands
