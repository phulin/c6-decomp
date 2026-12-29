#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace hks { class InternString; }
struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"

namespace hks {

class StaticStringCache {
public:
    static const hks::InternString s_strings[41];
    HksObject m_objects[41];
    void initialize(lua_State *);
    HksObject & getStringObject(int);
    hks::InternString * getInternString(int);
    HksRegister getRegister(int);
};

} // namespace hks
