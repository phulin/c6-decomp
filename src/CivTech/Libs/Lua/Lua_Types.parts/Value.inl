#pragma once

#include "CivTech/Libs/Lua/Lua_Types.h"
#include "CivTech/Libs/Lua/Lua_Common.parts/Conversions.inl"

#include <type_traits>

namespace Lua {

// Linux XP2 RVA 0x2775870
inline lua_State* Value::GetLuaState() const { return m_pkLuaState; }

// Linux XP2 RVA 0x27a1910
// Linux XP2 RVA 0x2ce8950
// Linux XP2 RVA 0x2ce8a10
template<class T>
T Value::GetAs() const {
    using Analog = std::conditional_t<std::is_same<T, unsigned int>::value, lua_Number, T>;
    T result{};
    Details::LockAccess();
    if (Push()) {
        Analog analog = Details::Get<Analog>(m_pkLuaState, lua_gettop(m_pkLuaState));
        bool valid = true;
        Details::ArgValidator<T>::Validate(analog, valid, nullptr);
        if (valid) result = Details::FromLuaAnalog<T>::Convert(analog);
        lua_pop(m_pkLuaState, 1);
    }
    Details::UnlockAccess();
    return result;
}

// Linux XP2 RVA 0x27a0fc0
inline Value::operator int() const { return GetAs<int>(); }

// Linux XP2 RVA 0x2ce8940
inline Value::operator unsigned int() const { return GetAs<unsigned int>(); }

// Linux XP2 RVA 0x2ce8a00
inline Value::operator const char*() const { return GetAs<const char*>(); }

} // namespace Lua
