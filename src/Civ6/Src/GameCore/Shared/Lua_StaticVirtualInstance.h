#pragma once

#include "CivTech/Libs/Lua/Lua_Common.h"
#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"

namespace GameCore::Lua {

template<class Derived, class InstanceType>
class StaticVirtualInstance : public GameCore::Lua::MethodWrapper<Derived, InstanceType> {
    enum  { PARAM_START_INDEX = 1, };
protected:
    static std::unique_ptr<Derived, std::default_delete<Derived> > ms_pkInitializer;
public:
    // XP2 declaration 0x2770bf0
    // XP2 declaration 0x277c7a0
    // XP2 declaration 0x27802a0
    // XP2 declaration 0x2781410
    // XP2 declaration 0x2788700
    // XP2 declaration 0x2798d70
    // XP2 declaration 0x27a6390
    // XP2 declaration 0x27aaa70
    // XP2 declaration 0x27b3a10
    // XP2 declaration 0x27b5bd0
    // XP2 declaration 0x2ca5e50
    // XP2 declaration 0x2cb3c70
    // XP2 declaration 0x2cbceb0
    // XP2 declaration 0x2cdbaf0
    static void RegisterMethods(lua_State * L);
    // XP2 declaration 0x278ade0
    // XP2 declaration 0x27a6610
    // XP2 declaration 0x2cb52b0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2770f20
    // XP2 declaration 0x277c900
    // XP2 declaration 0x2780310
    // XP2 declaration 0x27814f0
    // XP2 declaration 0x278b140
    // XP2 declaration 0x2799710
    // XP2 declaration 0x27a6620
    // XP2 declaration 0x27aaae0
    // XP2 declaration 0x27b4120
    // XP2 declaration 0x27b5d80
    // XP2 declaration 0x2ca5ec0
    // XP2 declaration 0x2cb5500
    // XP2 declaration 0x2cbcf20
    // XP2 declaration 0x2cdbc00
    static int pRegister(lua_State * L);
    // XP2 declaration 0x2770c00
    // XP2 declaration 0x277c7b0
    // XP2 declaration 0x27802b0
    // XP2 declaration 0x2781420
    // XP2 declaration 0x2788710
    // XP2 declaration 0x2798d80
    // XP2 declaration 0x27a63a0
    // XP2 declaration 0x27aaa80
    // XP2 declaration 0x27b3a20
    // XP2 declaration 0x27b5be0
    // XP2 declaration 0x2ca5e60
    // XP2 declaration 0x2cb3c80
    // XP2 declaration 0x2cbcec0
    // XP2 declaration 0x2cdbb00
    static void RegisterMethod(lua_State * L, lua_CFunction func, const char * funcName);
};

template<class Derived, class InstanceType>
std::unique_ptr<Derived> StaticVirtualInstance<Derived, InstanceType>::ms_pkInitializer;

// Linux XP2 template StaticVirtualInstance.GetStartingArgIndex
template<class Derived, class InstanceType>
const int StaticVirtualInstance<Derived, InstanceType>::GetStartingArgIndex() {
    return PARAM_START_INDEX;
}

// Linux XP2 template StaticVirtualInstance.RegisterMethods
template<class Derived, class InstanceType>
void StaticVirtualInstance<Derived, InstanceType>::RegisterMethods(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 template StaticVirtualInstance.RegisterMethod
template<class Derived, class InstanceType>
void StaticVirtualInstance<Derived, InstanceType>::RegisterMethod(lua_State* L, lua_CFunction func, const char* funcName) {
    hks_pushnamedcclosure(L, func, 0, "func", 0);
    lua_setfield(L, -2, funcName);
}

// Linux XP2 template StaticVirtualInstance.pRegister
template<class Derived, class InstanceType>
int StaticVirtualInstance<Derived, InstanceType>::pRegister(lua_State* L) {
    const char* name = Derived::GetInstanceName();
    lua_getglobal(L, name);
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, name);
    }
    if (!ms_pkInitializer) Derived::Register(L);
    ms_pkInitializer->RegisterMembers(L);
    return 0;
}

} // namespace GameCore::Lua
