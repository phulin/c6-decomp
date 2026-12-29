#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPortal.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapRoutes.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/AreaInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc6e0
void IMapRoutes::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetPortalCount, "GetPortalCount");
    RegisterMethod(L, lGetIndexedPortal, "GetIndexedPortal");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc710
int32 IMapRoutes::lGetPortalCount(lua_State * L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetPortalCount());
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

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

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccc6d0
GameCore::Map::Route::Manager * IMapRoutes::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Map::Route::Manager::Edit();
}

} // namespace GameCore::Lua
