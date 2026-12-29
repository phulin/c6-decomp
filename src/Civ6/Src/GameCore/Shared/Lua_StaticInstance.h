#pragma once

#include "CivTech/Libs/Lua/Lua_Common.h"
#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"

namespace GameCore::Lua {

template<class Derived, class InstanceType>
class StaticInstance : public GameCore::Lua::MethodWrapper<Derived, InstanceType> {
public:
    // XP2 declaration 0x2ce8e00
    // XP2 declaration 0x2ce8e10
    // XP2 declaration 0x2ce8e20
    // XP2 declaration 0x2ce8e30
    // XP2 declaration 0x2ce8e40
    // XP2 declaration 0x2ce8e50
    // XP2 declaration 0x2ce8e60
    // XP2 declaration 0x2ce8e70
    // XP2 declaration 0x2ce8e80
    // XP2 declaration 0x2ce8e90
    // XP2 declaration 0x2ce8ea0
    // XP2 declaration 0x2ce8eb0
    // XP2 declaration 0x2ce8ec0
    // XP2 declaration 0x2ce8ed0
    // XP2 declaration 0x2ce8ee0
    // XP2 declaration 0x2ce8ef0
    // XP2 declaration 0x2ce8f00
    // XP2 declaration 0x2ce8f10
    // XP2 declaration 0x2ce8f20
    // XP2 declaration 0x2ce8f30
    // XP2 declaration 0x2ce8f40
    // XP2 declaration 0x2ce8f50
    // XP2 declaration 0x2ce8f60
    // XP2 declaration 0x2ce8f70
    // XP2 declaration 0x2ce8f80
    // XP2 declaration 0x2ce8f90
    // XP2 declaration 0x2ce8fa0
    // XP2 declaration 0x2ce8fb0
    // XP2 declaration 0x2ce8fc0
    // XP2 declaration 0x2ce8fd0
    // XP2 declaration 0x2ce8fe0
    static void Register(lua_State * L);
    // XP2 declaration 0x2d421b0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ce8ff0
    // XP2 declaration 0x2ce9070
    // XP2 declaration 0x2ce90f0
    // XP2 declaration 0x2ce9170
    // XP2 declaration 0x2ce91f0
    // XP2 declaration 0x2ce9270
    // XP2 declaration 0x2ce92f0
    // XP2 declaration 0x2ce9370
    // XP2 declaration 0x2ce93f0
    // XP2 declaration 0x2ce9470
    // XP2 declaration 0x2ce94f0
    // XP2 declaration 0x2ce9570
    // XP2 declaration 0x2ce95f0
    // XP2 declaration 0x2ce9670
    // XP2 declaration 0x2ce96f0
    // XP2 declaration 0x2ce9760
    // XP2 declaration 0x2ce97e0
    // XP2 declaration 0x2ce9860
    // XP2 declaration 0x2ce98e0
    // XP2 declaration 0x2ce9960
    // XP2 declaration 0x2ce99e0
    // XP2 declaration 0x2ce9a60
    // XP2 declaration 0x2ce9ae0
    // XP2 declaration 0x2ce9b60
    // XP2 declaration 0x2ce9be0
    // XP2 declaration 0x2ce9c60
    // XP2 declaration 0x2ce9ce0
    // XP2 declaration 0x2ce9d60
    // XP2 declaration 0x2ce9de0
    // XP2 declaration 0x2ce9e60
    // XP2 declaration 0x2ce9ee0
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2ca0770
    // XP2 declaration 0x2ca1030
    // XP2 declaration 0x2ca8160
    // XP2 declaration 0x2cab780
    // XP2 declaration 0x2cb72f0
    // XP2 declaration 0x2cb7890
    // XP2 declaration 0x2cbeb00
    // XP2 declaration 0x2cc02a0
    // XP2 declaration 0x2cc31e0
    // XP2 declaration 0x2cc4ab0
    // XP2 declaration 0x2cc55c0
    // XP2 declaration 0x2cc5890
    // XP2 declaration 0x2cc5c40
    // XP2 declaration 0x2cc69c0
    // XP2 declaration 0x2cc6bb0
    // XP2 declaration 0x2ccae70
    // XP2 declaration 0x2ccc3a0
    // XP2 declaration 0x2ccc690
    // XP2 declaration 0x2ccc7a0
    // XP2 declaration 0x2ccd650
    // XP2 declaration 0x2cce610
    // XP2 declaration 0x2ccea40
    // XP2 declaration 0x2ccecd0
    // XP2 declaration 0x2cd1080
    // XP2 declaration 0x2cdf330
    // XP2 declaration 0x2ce5970
    // XP2 declaration 0x2ce74b0
    // XP2 declaration 0x2d3e8a0
    // XP2 declaration 0x2d3ec90
    // XP2 declaration 0x2d411f0
    // XP2 declaration 0x2d420c0
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};

// Linux XP2 template StaticInstance.GetStartingArgIndex
template<class Derived, class InstanceType>
const int StaticInstance<Derived, InstanceType>::GetStartingArgIndex() {
    return 1;
}

// Linux XP2 template StaticInstance.Register
template<class Derived, class InstanceType>
void StaticInstance<Derived, InstanceType>::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 template StaticInstance.RegisterMethod
template<class Derived, class InstanceType>
void StaticInstance<Derived, InstanceType>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    hks_pushnamedcclosure(L, func, 0, "func", 0);
    lua_setfield(L, -2, funcName);
}

// Linux XP2 template StaticInstance.pRegister
template<class Derived, class InstanceType>
int StaticInstance<Derived, InstanceType>::pRegister(lua_State* L) {
    const char* name = Derived::GetInstanceName();
    lua_getglobal(L, name);
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, name);
    }
    Derived::RegisterMembers(L);
    return 0;
}

} // namespace GameCore::Lua
