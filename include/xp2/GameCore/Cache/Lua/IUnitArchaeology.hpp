#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IUnitArchaeology : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology">> {
public:
    // XP2 declaration 0x27af690
    static const char * GetTypeName();
    // XP2 declaration 0x27afd60
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27afdd0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27afde0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27aff30
    // DWARF: static int32 lGetUnit(lua_State * L);
    static int32_t lGetUnit(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27aff60
    // DWARF: static int32 lGetActivationHighlightPlots(lua_State * L);
    static int32_t lGetActivationHighlightPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0050
    // DWARF: static int32 lGetAreaHighlightPlots(lua_State * L);
    static int32_t lGetAreaHighlightPlots(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b0140
    IUnitArchaeology();
protected:
    // XP2 declaration 0x27b0160
    // DWARF: static int32 lGetArtifactIndex(lua_State * L);
    static int32_t lGetArtifactIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0170
    // DWARF: static int32 lGetGreatWorkIndex(lua_State * L);
    static int32_t lGetGreatWorkIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0180
    // DWARF: static int32 lGetHomeCityID(lua_State * L);
    static int32_t lGetHomeCityID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0190
    // DWARF: static int32 lGetHomeBuilding(lua_State * L);
    static int32_t lGetHomeBuilding(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
