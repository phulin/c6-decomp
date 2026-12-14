#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definition/great_person_individual.hpp"
#include "GameCore/Definitions/functions.hpp"
#include "GameCore/Lua/IUnitGreatPerson.hpp"
#include "c6/initialization/starting_grants.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce4660
void IUnitGreatPerson::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetIndividual", lGetIndividual);
    GameCore::Lua::detail::setMethod(L, t, "GetClass", lGetClass);
    GameCore::Lua::detail::setMethod(L, t, "GetActionCharges", lGetActionCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetIndividualHash", lGetIndividualHash);
}

// Linux XP2 RVA 0x2ce4720
int32_t IUnitGreatPerson::lGetIndividualHash(lua_State* L) {
    const auto person = GetInstance(L, 1)->GetGreatPerson();
    int hash = -1;
    if (person.IsGreatPerson()) {
        if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
            return luaL_error(L, "Great Person definitions are unavailable.");
        const auto* row = Definitions::GetGreatPersonIndividualDefinitions().Find(person.individual);
        if (!row) return luaL_error(L, "Missing Great Person individual.");
        hash = int(row->GetTypeHash());
    }
    lua_pushinteger(L, hash);
    return 1;
}

// Linux XP2 RVA 0x2ce47a0
int32_t IUnitGreatPerson::lGetIndividual(lua_State* L) {
    Args::pushValue(L, GetInstance(L, 1)->GetGreatPerson().individual);
    return 1;
}

// Linux XP2 RVA 0x2ce47b0
int32_t IUnitGreatPerson::lGetClass(lua_State* L) {
    Args::pushValue(L, GetInstance(L, 1)->GetGreatPerson().person_class);
    return 1;
}

// Linux XP2 RVA 0x2ce47c0
int32_t IUnitGreatPerson::lGetActionCharges(lua_State* L) {
    Args::pushValue(L, GetInstance(L, 1)->GetGreatPerson().charges);
    return 1;
}

} // namespace GameCore::Lua
