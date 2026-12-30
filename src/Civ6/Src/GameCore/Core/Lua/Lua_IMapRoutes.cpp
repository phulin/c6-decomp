#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPortal.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapRoutes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc6e0
void IMapRoutes::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetPortalCount, "GetPortalCount");
    RegisterMethod(L, lGetIndexedPortal, "GetIndexedPortal");
}

// Linux XP2 RVA 0x2ccc710
int32 IMapRoutes::lGetPortalCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetPortalCount());
    return 1;
}

// Linux XP2 RVA 0x2ccc740
int32 IMapRoutes::lGetIndexedPortal(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto* instance = GetInstance(L, 1);
    auto* indexedPortal = instance->GetIndexedPortal(value);
    if (indexedPortal) {
        GameCore::Lua::IMapAreaPortal::Push(L, const_cast<GameCore::Map::Route::Portal::AreaInstance *>(indexedPortal));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccc6d0
GameCore::Map::Route::Manager * IMapRoutes::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Map::Route::Manager::Edit();
}

} // namespace GameCore::Lua
