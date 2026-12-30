#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IPlayerGovernors.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd9d90
void IPlayerGovernors::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Lua\Lua_IPlayerGovernors.cpp)", "Shared/XP1/Lua/Lua_IPlayerGovernors.cpp"),
            24, 51, 0) IPlayerGovernors());
    }
}

// Linux XP2 RVA 0x2cd9e10
void IPlayerGovernors::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetGovernorPoints, 0, "lGetGovernorPoints", 0);
    lua_setfield(L, t, "GetGovernorPoints");
    hks_pushnamedcclosure(L, lChangeGovernorPoints, 0, "lChangeGovernorPoints", 0);
    lua_setfield(L, t, "ChangeGovernorPoints");
    hks_pushnamedcclosure(L, lGetGovernorPointsSpent, 0, "lGetGovernorPointsSpent", 0);
    lua_setfield(L, t, "GetGovernorPointsSpent");
}

// Linux XP2 RVA 0x2cd9e00
void IPlayerGovernors::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
