#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/LocalOptions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "au/GameCore/LocalOptions/Functions.cpp.h"

namespace GameCore::LocalOptions {

// Linux XP2 RVA 0x2a415b0
const MapType& GetLocalOptions() {
    return Context::Globals::GetEngineUtility()->GetLocalOptions();
}

// Linux XP2 RVA 0x2a415d0
const MapType& GetLocalOptions(uint uiKey) {
    return Context::Globals::GetEngineUtility()->GetLocalOptions(uiKey);
}

} // namespace GameCore::LocalOptions
