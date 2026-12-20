#include "GameCore/Interfaces/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/LocalOptions/Functions.hpp"

namespace GameCore::LocalOptions {

// Linux XP2 RVA 0x2a415b0
const GameCore::LocalOptions::MapType & GetLocalOptions() {
    return Context::Globals::GetEngineUtility()->GetLocalOptions();
}

// Linux XP2 RVA 0x2a415d0
const GameCore::LocalOptions::MapType & GetLocalOptions(unsigned int uiKey) {
    return Context::Globals::GetEngineUtility()->GetLocalOptions(uiKey);
}

} // namespace GameCore::LocalOptions
