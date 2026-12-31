#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Shared/Lua_ITunerManager.h"
#include "Civ6/Src/GameCore/Shared/Tuner_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3ec20
void ITunerManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lRequestUpdate, "RequestUpdate");
}

// Linux XP2 RVA 0x2d3ec40
int32 ITunerManager::lRequestUpdate(lua_State * L) {
    auto eventValue = 0;
    if (lua_gettop(L) >= 1)
        eventValue = GameCore::Lua::Utility::GetNumberOrHash(L, 1);
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x2b5a0873, eventValue));
    return 0;
}

} // namespace GameCore::Lua
