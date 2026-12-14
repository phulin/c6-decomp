#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnitArchaeology : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology> {
public:
    // Linux XP2 RVA 0x27af690
    static const char* GetTypeName() { return "CacheUnitArchaeology"; }
    // XP2 declaration 0x27afd60
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27afdd0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27afde0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27aff30
    static int32_t lGetUnit(lua_State * L);
    // XP2 declaration 0x27aff60
    static int32_t lGetActivationHighlightPlots(lua_State * L);
    // XP2 declaration 0x27b0050
    static int32_t lGetAreaHighlightPlots(lua_State * L);
public:
    // XP2 declaration 0x27b0140
    IUnitArchaeology();
protected:
    // XP2 declaration 0x27b0160
    static int32_t lGetArtifactIndex(lua_State * L);
    // XP2 declaration 0x27b0170
    static int32_t lGetGreatWorkIndex(lua_State * L);
    // XP2 declaration 0x27b0180
    static int32_t lGetHomeCityID(lua_State * L);
    // XP2 declaration 0x27b0190
    static int32_t lGetHomeBuilding(lua_State * L);
};

} // namespace GameCore::Cache::Lua
