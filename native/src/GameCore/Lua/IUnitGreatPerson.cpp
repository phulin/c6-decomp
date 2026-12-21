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

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce39e0
const char * IUnitGreatPerson::GetTypeName() { return "Unit::GreatPerson"; }

// Linux XP2 RVA 0x2ce4790
void IUnitGreatPerson::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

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

// Linux XP2 RVA 0x2ce47a0
int32 IUnitGreatPerson::lGetIndividual(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::GreatPerson::GetIndividual);
}

// Linux XP2 RVA 0x2ce47b0
int32 IUnitGreatPerson::lGetClass(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::GreatPerson::GetClass);
}

// Linux XP2 RVA 0x2ce47c0
int32 IUnitGreatPerson::lGetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::GreatPerson::GetActionCharges);
}

// Linux XP2 RVA 0x2ce4720
int32 IUnitGreatPerson::lGetIndividualHash(lua_State* L) {
    const auto* person = GetInstance(L, 1, true);
    if (person->IsGreatPerson()) {
        const auto& definitions = Definitions::GetGreatPersonIndividualDefinitions();
        lua_pushinteger(L, static_cast<int>(definitions.Find(static_cast<unsigned>(person->GetIndividual()))->GetTypeHash()));
    } else {
        lua_pushinteger(L, -1);
    }
    return 1;
}

} // namespace GameCore::Lua
