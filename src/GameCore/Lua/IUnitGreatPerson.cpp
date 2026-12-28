#include "GameCore/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/GreatPersonIndividualCollection.hpp"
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
