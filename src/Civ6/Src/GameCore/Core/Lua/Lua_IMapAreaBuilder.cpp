#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapAreaBuilder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "au/GameCore/Lua/IMapAreaBuilder.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5550
void IMapAreaBuilder::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lRecalculate, "Recalculate");
    RegisterMethod(L, lCalculate, "Calculate");
}

// Linux XP2 RVA 0x2cc5580
int32 IMapAreaBuilder::lRecalculate(lua_State*) {
    Context::Globals::EditMap()->GetAreaBuilder().Recalculate();
    return 0;
}

// Linux XP2 RVA 0x2cc55a0
int32 IMapAreaBuilder::lCalculate(lua_State*) {
    Context::Globals::EditMap()->GetAreaBuilder().Calculate();
    return 0;
}

} // namespace GameCore::Lua
