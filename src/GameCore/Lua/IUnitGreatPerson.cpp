#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Lua/IUnitGreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"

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
    const auto& person = GetInstance(L, 1)->GetGreatPerson();
    int hash = -1;
    if (person.IsGreatPerson()) {
        if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions())
            return luaL_error(L, "Great Person definitions are unavailable.");
        const auto* row = Definitions::GetGreatPersonIndividualDefinitions().Find(int(person.GetIndividual()));
        if (!row) return luaL_error(L, "Missing Great Person individual.");
        hash = int(row->GetTypeHash());
    }
    lua_pushinteger(L, hash);
    return 1;
}

// Linux XP2 RVA 0x2ce47a0
int32_t IUnitGreatPerson::lGetIndividual(lua_State* L) {
    Args::pushValue(L, int(GetInstance(L, 1)->GetGreatPerson().GetIndividual()));
    return 1;
}

// Linux XP2 RVA 0x2ce47b0
int32_t IUnitGreatPerson::lGetClass(lua_State* L) {
    Args::pushValue(L, int(GetInstance(L, 1)->GetGreatPerson().GetClass()));
    return 1;
}

// Linux XP2 RVA 0x2ce47c0
int32_t IUnitGreatPerson::lGetActionCharges(lua_State* L) {
    Args::pushValue(L, int(GetInstance(L, 1)->GetGreatPerson().GetActionCharges()));
    return 1;
}

// Linux XP2 RVA 0x2ce39e0
const char* IUnitGreatPerson::GetTypeName() { return "Unit::GreatPerson"; }

// Linux XP2 RVA 0x2ce4790
void IUnitGreatPerson::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
