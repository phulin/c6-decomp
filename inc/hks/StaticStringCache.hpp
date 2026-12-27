#pragma once

#include "Libraries.hpp"

namespace hks { class InternString; }
struct lua_State;

#include "HksObject.hpp"
#include "HksRegister.hpp"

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
