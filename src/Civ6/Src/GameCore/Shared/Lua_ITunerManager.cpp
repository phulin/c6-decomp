#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ITunerManager.h"
#include "Civ6/Src/GameCore/Shared/Tuner_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"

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
