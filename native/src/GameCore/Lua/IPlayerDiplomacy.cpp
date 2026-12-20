#include "GameCore/Lua/IPlayerDiplomacy.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Processor.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6270
const char * IPlayerDiplomacy::GetTypeName() { return "PlayerDiplomacy"; }

// Linux XP2 RVA 0x2cd88e0
void IPlayerDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd8870
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<IPlayerDiplomacy>();
}

// Linux XP2 RVA 0x2cd88f0
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsAtWarWith, 0, "lIsAtWarWith", 0);
    lua_setfield(L, t, "IsAtWarWith");
    hks_pushnamedcclosure(L, lIsAtWarWithHumans, 0, "lIsAtWarWithHumans", 0);
    lua_setfield(L, t, "IsAtWarWithHumans");
    hks_pushnamedcclosure(L, lCanDeclareWarOn, 0, "lCanDeclareWarOn", 0);
    lua_setfield(L, t, "CanDeclareWarOn");
    hks_pushnamedcclosure(L, lDeclareWarOn, 0, "lDeclareWarOn", 0);
    lua_setfield(L, t, "DeclareWarOn");
    hks_pushnamedcclosure(L, lCanMakePeaceWith, 0, "lCanMakePeaceWith", 0);
    lua_setfield(L, t, "CanMakePeaceWith");
    hks_pushnamedcclosure(L, lMakePeaceWith, 0, "lMakePeaceWith", 0);
    lua_setfield(L, t, "MakePeaceWith");
    hks_pushnamedcclosure(L, lHasMet, 0, "lHasMet", 0);
    lua_setfield(L, t, "HasMet");
    hks_pushnamedcclosure(L, lGetMetTurn, 0, "lGetMetTurn", 0);
    lua_setfield(L, t, "GetMetTurn");
    hks_pushnamedcclosure(L, lSetHasMet, 0, "lSetHasMet", 0);
    lua_setfield(L, t, "SetHasMet");
    hks_pushnamedcclosure(L, lHasAllied, 0, "lHasAllied", 0);
    lua_setfield(L, t, "HasAllied");
    hks_pushnamedcclosure(L, lSetHasAllied, 0, "lSetHasAllied", 0);
    lua_setfield(L, t, "SetHasAllied");
    hks_pushnamedcclosure(L, lHasDeclaredFriendship, 0, "lHasDeclaredFriendship", 0);
    lua_setfield(L, t, "HasDeclaredFriendship");
    hks_pushnamedcclosure(L, lSetHasDeclaredFriendship, 0, "lSetHasDeclaredFriendship", 0);
    lua_setfield(L, t, "SetHasDeclaredFriendship");
    hks_pushnamedcclosure(L, lSetPermanentAlliance, 0, "lSetPermanentAlliance", 0);
    lua_setfield(L, t, "SetPermanentAlliance");
    hks_pushnamedcclosure(L, lGetVisibilityOn, 0, "lGetVisibilityOn", 0);
    lua_setfield(L, t, "GetVisibilityOn");
    hks_pushnamedcclosure(L, lSetVisibilityOn, 0, "lSetVisibilityOn", 0);
    lua_setfield(L, t, "SetVisibilityOn");
    hks_pushnamedcclosure(L, lIsVisibilitySourceActive, 0, "lIsVisibilitySourceActive", 0);
    lua_setfield(L, t, "IsVisibilitySourceActive");
    hks_pushnamedcclosure(L, lRecheckVisibilityOnAll, 0, "lRecheckVisibilityOnAll", 0);
    lua_setfield(L, t, "RecheckVisibilityOnAll");
    hks_pushnamedcclosure(L, lRecheckVisibilityOn, 0, "lRecheckVisibilityOn", 0);
    lua_setfield(L, t, "RecheckVisibilityOn");
    hks_pushnamedcclosure(L, lNeverMakePeaceWith, 0, "lNeverMakePeaceWith", 0);
    lua_setfield(L, t, "NeverMakePeaceWith");
    hks_pushnamedcclosure(L, lSendKudoTo, 0, "lSendKudoTo", 0);
    lua_setfield(L, t, "SendKudoTo");
    hks_pushnamedcclosure(L, lSendWarningTo, 0, "lSendWarningTo", 0);
    lua_setfield(L, t, "SendWarningTo");
    hks_pushnamedcclosure(L, lHasDelegationAt, 0, "lHasDelegationAt", 0);
    lua_setfield(L, t, "HasDelegationAt");
    hks_pushnamedcclosure(L, lSetHasDelegationAt, 0, "lSetHasDelegationAt", 0);
    lua_setfield(L, t, "SetHasDelegationAt");
    hks_pushnamedcclosure(L, lHasEmbassyAt, 0, "lHasEmbassyAt", 0);
    lua_setfield(L, t, "HasEmbassyAt");
    hks_pushnamedcclosure(L, lSetHasEmbassyAt, 0, "lSetHasEmbassyAt", 0);
    lua_setfield(L, t, "SetHasEmbassyAt");
}

} // namespace GameCore::Lua
