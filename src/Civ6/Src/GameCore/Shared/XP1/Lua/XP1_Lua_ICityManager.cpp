#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IFreeCities.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_ICityManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.parts/StaticVirtualInstance.inl"
#include "au/GameCore/Lua/XP1/ICityManager.cpp.h"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea100
void ICityManager::RegisterMembers(lua_State * L) {
    GameCore::Lua::ICityManager::RegisterMembers(L);
    RegisterMethod(L, lGetFreeCityAt, "GetFreeCityAt");
}

// Linux XP2 RVA 0x2cea090
void ICityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_LUA("XP1_Lua_ICityManager.cpp"),
            23, 51, 0) ICityManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Lua::XP1

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea120
int32 ICityManager::lGetFreeCityAt(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr)) {
        auto& value = GameCore::FreeCities::Manager::Get();
        GameCore::Lua::IFreeCities::Push(L, const_cast<GameCore::FreeCities::Instance *>(value.GetFreeCityAt(plotCoord)));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua::XP1
