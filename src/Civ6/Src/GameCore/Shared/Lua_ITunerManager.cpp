#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ITunerManager.h"
#include "Civ6/Src/GameCore/Shared/Tuner_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "au/GameCore/Lua/ITunerManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3ec20
void ITunerManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lRequestUpdate, "RequestUpdate");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3ec40
int32 ITunerManager::lRequestUpdate(lua_State * L) {
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x2b5a0873, (lua_gettop(L) > 0 ? GameCore::Lua::Utility::GetNumberOrHash(L, 1) : 0)));
    return 0;
}

} // namespace GameCore::Lua
