#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitGreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "au/GameCore/Lua/IUnitGreatPerson.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce4660
void IUnitGreatPerson::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetIndividual, 0, "lGetIndividual", 0);
    lua_setfield(L, t, "GetIndividual");
    hks_pushnamedcclosure(L, lGetClass, 0, "lGetClass", 0);
    lua_setfield(L, t, "GetClass");
    hks_pushnamedcclosure(L, lGetActionCharges, 0, "lGetActionCharges", 0);
    lua_setfield(L, t, "GetActionCharges");
    hks_pushnamedcclosure(L, lGetIndividualHash, 0, "lGetIndividualHash", 0);
    lua_setfield(L, t, "GetIndividualHash");
}

// Linux XP2 RVA 0x2ce4720
int32 IUnitGreatPerson::lGetIndividualHash(lua_State* L) {
    const auto* person = GetInstance(L, 1, true);
    if (person->IsGreatPerson()) {
        lua_pushinteger(L, static_cast<int>(Definitions::GetGreatPersonIndividualDefinitions().Find(static_cast<unsigned>(person->GetIndividual()))->GetTypeHash()));
    } else {
        lua_pushinteger(L, -1);
    }
    return 1;
}

} // namespace GameCore::Lua
