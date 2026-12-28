#include "GameCore/Lua/IMapFeatureManager.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticInstance.inl"
#include "au/GameCore/Lua/IMapFeatureManager.cpp.h"

#include "GameCore/Map/Feature/IManager.hpp"
#include "GameCore/Cache/Map/Feature/Manager.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc6970
static Map::Feature::IManager & GetFeatureManager(lua_State * L) {
    if (Scripting::Manager::GetInstance().IsGameCoreState(L)) return Map::Feature::Manager::Edit();
    return Cache::Map::Feature::Manager::Edit();
}




// Linux XP2 RVA 0x2cc5fe0
void IMapFeatureManager::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lIsVolcano, "IsVolcano");
    RegisterMethod(L, lGetNumVolcanoes, "GetNumVolcanoes");
    RegisterMethod(L, lGetNumNaturalWonderVolcanoes, "GetNumNaturalWonderVolcanoes");
    RegisterMethod(L, lGetNumActiveVolcanoes, "GetNumActiveVolcanoes");
    RegisterMethod(L, lGetVolcanoTypeAtIndex, "GetVolcanoTypeAtIndex");
    RegisterMethod(L, lGetVolcanoType, "GetVolcanoType");
    RegisterMethod(L, lGetVolcanoName, "GetVolcanoName");
    RegisterMethod(L, lGetVolcanoNameByType, "GetVolcanoNameByType");
    RegisterMethod(L, lGetPercentVolcanoesActive, "GetPercentVolcanoesActive");
    RegisterMethod(L, lGetNumEruptions, "GetNumEruptions");
    RegisterMethod(L, lGetTotalVolcanoes, "GetTotalVolcanoes");
    RegisterMethod(L, lGetNumNormalVolcanoes, "GetNumNormalVolcanoes");
    RegisterMethod(L, lGetNamedVolcanoes, "GetNamedVolcanoes");
    RegisterMethod(L, lCanSufferEruption, "CanSufferEruption");
    RegisterMethod(L, lIsActiveVolcano, "IsActiveVolcano");
    RegisterMethod(L, lIsVolcanoErupting, "IsVolcanoErupting");
    RegisterMethod(L, lIsAffectedByEruption, "IsAffectedByEruption");
    GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L);
}

} // namespace GameCore::Lua
