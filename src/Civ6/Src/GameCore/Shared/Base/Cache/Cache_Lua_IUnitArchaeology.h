#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class Archaeology; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IUnitArchaeology : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology> {
public:
    // XP2 declaration 0x27afd60
    static void Register(lua_State * L);
    // XP2 declaration 0x27afde0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27afdd0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27af690
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27aff30
    static int32 lGetUnit(lua_State * L);
    // XP2 declaration 0x27aff60
    static int32 lGetActivationHighlightPlots(lua_State * L);
    // XP2 declaration 0x27b0050
    static int32 lGetAreaHighlightPlots(lua_State * L);
    // XP2 declaration 0x27b0160
    static int32 lGetArtifactIndex(lua_State * L);
    // XP2 declaration 0x27b0170
    static int32 lGetGreatWorkIndex(lua_State * L);
    // XP2 declaration 0x27b0180
    static int32 lGetHomeCityID(lua_State * L);
    // XP2 declaration 0x27b0190
    static int32 lGetHomeBuilding(lua_State * L);
};

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {
inline const char * IUnitArchaeology::GetTypeName() { return "CacheUnitArchaeology"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
namespace GameCore::Cache::Lua {
inline void IUnitArchaeology::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IUnitArchaeology::lGetArtifactIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetArtifactIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitArchaeology::lGetGreatWorkIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetGreatWorkIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitArchaeology::lGetHomeCityID(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetHomeCityID);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitArchaeology::lGetHomeBuilding(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetHomeBuilding);
}
}
