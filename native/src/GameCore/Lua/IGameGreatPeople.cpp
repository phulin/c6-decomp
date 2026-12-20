#include "GameCore/Lua/IGameGreatPeople.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55c0
const char * IGameGreatPeople::GetTypeName() { return "GameGreatPeople"; }

// Linux XP2 RVA 0x2cbd880
void IGameGreatPeople::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cbd890
int32 IGameGreatPeople::lIsClassAvailable(lua_State * L) {
    return BasicLuaMethod(L, &Game::GreatPeople::IsClassAvailable);
}

// Linux XP2 RVA 0x2cbd350
void IGameGreatPeople::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsClassAvailable, 0, "lIsClassAvailable", 0);
    lua_setfield(L, t, "IsClassAvailable");
    hks_pushnamedcclosure(L, lGetRecruitCost, 0, "lGetRecruitCost", 0);
    lua_setfield(L, t, "GetRecruitCost");
    hks_pushnamedcclosure(L, lCanRecruitPerson, 0, "lCanRecruitPerson", 0);
    lua_setfield(L, t, "CanRecruitPerson");
    hks_pushnamedcclosure(L, lGetRejectCost, 0, "lGetRejectCost", 0);
    lua_setfield(L, t, "GetRejectCost");
    hks_pushnamedcclosure(L, lCanRejectPerson, 0, "lCanRejectPerson", 0);
    lua_setfield(L, t, "CanRejectPerson");
    hks_pushnamedcclosure(L, lGetPatronizeCost, 0, "lGetPatronizeCost", 0);
    lua_setfield(L, t, "GetPatronizeCost");
    hks_pushnamedcclosure(L, lCanPatronizePerson, 0, "lCanPatronizePerson", 0);
    lua_setfield(L, t, "CanPatronizePerson");
    hks_pushnamedcclosure(L, lGetTimeline, 0, "lGetTimeline", 0);
    lua_setfield(L, t, "GetTimeline");
    hks_pushnamedcclosure(L, lRecruitPerson, 0, "lRecruitPerson", 0);
    lua_setfield(L, t, "RecruitPerson");
    hks_pushnamedcclosure(L, lCreatePerson, 0, "lCreatePerson", 0);
    lua_setfield(L, t, "CreatePerson");
    hks_pushnamedcclosure(L, lGrantPerson, 0, "lGrantPerson", 0);
    lua_setfield(L, t, "GrantPerson");
}

} // namespace GameCore::Lua
