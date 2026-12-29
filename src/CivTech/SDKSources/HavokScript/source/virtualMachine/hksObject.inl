#pragma once

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.parts/lua_Number.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksExtendedApi.parts/lua_Integer.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/UserData.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"

namespace {
constexpr hksUint32 TYPE_MASK = 15;
}

// Linux XP2 RVA 0x276db20
inline void hks_obj_newnil(HksObject* object) {
    object->t = TNIL;
}

// Linux XP2 RVA 0x276db70
inline void hks_obj_newinteger(int value, HksObject* object) {
    object->v.number = value;
    object->t = TNUMBER;
}

// Linux XP2 RVA 0x276dd80
inline int hks_obj_type(const HksObject* object) {
    const hksUint32 type = object->t & TYPE_MASK;
    return type == TIFUNCTION || type == TCFUNCTION ? LUA_TFUNCTION : static_cast<int>(type);
}

// Linux XP2 RVA 0x276df50
inline void*hks_obj_touserdata(const HksObject* object) {
    const hksUint32 type = object->t & TYPE_MASK;
    if (type == TUSERDATA) return object->v.userData->getData();
    if (type == TLIGHTUSERDATA) return object->v.ptr;
    return nullptr;
}

// Linux XP2 RVA 0x276efb0
inline void hks_obj_newboolean(int value, HksObject* object) {
    object->v.boolean = value != 0;
    object->t = TBOOLEAN;
}

// Linux XP2 RVA 0x276ff20
inline int hks_obj_isnil(const HksObject* object) {
    return (object->t & TYPE_MASK) == TNIL;
}

// Linux XP2 RVA 0x2770340
inline void hks_obj_newlightuserdata(void* pointer, HksObject* object) {
    object->v.ptr = pointer;
    object->t = TLIGHTUSERDATA;
}

// Linux XP2 RVA 0x2773c20
inline int hks_obj_isstring(const HksObject* object) {
    switch (object->t & TYPE_MASK) {
    case TNUMBER:
    case TSTRING: return 1;
    default: return 0;
    }
}

// Linux XP2 RVA 0x2773d40
inline void hks_obj_newnumber(lua_Number value, HksObject* object) {
    object->v.number = value;
    object->t = TNUMBER;
}

// Linux XP2 RVA 0x2775680
inline int hks_obj_istable(const HksObject* object) {
    switch (object->t & TYPE_MASK) {
    case TTABLE:
    case TSTRUCT: return 1;
    default: return 0;
    }
}

// Linux XP2 RVA 0x2775770
inline int hks_obj_isboolean(const HksObject* object) {
    return (object->t & TYPE_MASK) == TBOOLEAN;
}

// Linux XP2 RVA 0x2d024b0
inline int hks_obj_isfunction(const HksObject* object) {
    const hksUint32 type = object->t & TYPE_MASK;
    return type == TIFUNCTION || type == TCFUNCTION;
}
