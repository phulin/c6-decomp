#include "GameCore/Lua/Utility/functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "c6/initialization/make_hash.hpp"

#include <cmath>
#include <cstring>

namespace Lua::Details {
// Linux XP2 RVA 0x2ce75d0
void Push(lua_State* L, const c6::PlotCoord& location) {
    lua_createtable(L, 0, 2);
    lua_pushinteger(L, location.x);
    lua_setfield(L, -2, "x");
    lua_pushinteger(L, location.y);
    lua_setfield(L, -2, "y");
}
} // namespace Lua::Details

namespace GameCore::Lua::Utility {
namespace {

// Civ6 hksi_lua_tointeger 0x2f85d50 truncates to signed 32 bits. LuaJIT
// uses a wider lua_Integer. Match cvttsd2si on overflow and unordered input.
int propertyInteger(lua_State* L, int index) {
    const double n = std::trunc(lua_tonumber(L, index));
    return n >= INT32_MIN && n <= INT32_MAX ? static_cast<int>(n) : INT32_MIN;
}

// Civ6 Lua::Details::ToVariantValue 0x3bf41c0 and TableToTypedVariantMap
// 0x3bf4380. Inside tables the switch uses the exact Lua tag, so a string
// of digits remains a string. At the outer level isnumber runs first.
void readProperty(lua_State* L, int idx, Data::TypedVariant& value, int depth = 0) {
    const int type = lua_type(L, idx);
    if (type == detail::table) {
        if (depth >= 256 || !lua_checkstack(L, 6)) luaL_error(L, "Property table too deep.");
        value.Clear();
        value.type = 10;
        value.entries = std::make_shared<Data::TypedVariantMap>();
        auto& names = ScriptMapBindings::Get(L).propertyNames;
        lua_pushnil(L);
        while (lua_next(L, idx)) {
            const auto key = lua_type(L, -2) == 4
                ? names.RegisterKey(lua_tolstring(L, -2, nullptr))
                : static_cast<Data::VariantKey>(propertyInteger(L, -2));
            const int tag = lua_type(L, -1);
            if (tag == 4)
                value.entries->SetVariant(key, lua_tolstring(L, -1, nullptr));
            else if (tag == 1 || tag == 3 || tag == detail::table)
                readProperty(L, lua_gettop(L), (*value.entries)[key], depth + 1);
            lua_settop(L, -2);
        }
    } else if (type == 1) {
        value.Clear();
        value.Set(lua_toboolean(L, idx) != 0);
    } else if (depth ? type == 3 : lua_isnumber(L, idx)) {
        const double number = lua_tonumber(L, idx);
        value.Clear();
        if (number >= INT32_MIN && number <= INT32_MAX && number == std::trunc(number))
            value.Set(static_cast<std::int32_t>(number));
        else
            value.Set(static_cast<float>(number));
    } else if (type == 4) {
        value.Clear();
        value.Set(lua_tolstring(L, idx, nullptr));
    }
}

// Civ6 0x3bf38ea through 0x3bf3d16. Coordinates use a single record
// for one element, otherwise the ordinary one-based array representation.
void pushArray(lua_State* L, const Data::TypedVariant& value) {
    using enum Data::VariantValueType;
    const auto type = value.GetType();
    const auto count = value.GetElementCount();
    const bool point = type == dvt_Coord2DInt32;
    const unsigned width = point ? 8 : type == dvt_Bool ? 1 : 4;
    if (type == dvt_char8) {
        lua_pushstring(L, value.AsString());
        return;
    }
    if ((!point && type != dvt_Bool && type != dvt_Int32 && type != dvt_UInt32 && type != dvt_Float)
        || value.bytes.size() < width * count) {
        lua_pushinteger(L, 0);
        return;
    }
    const bool single = point && count == 1;
    if (!single) lua_createtable(L, count, 0);
    for (unsigned i = 0; i < count; ++i) {
        const char* data = value.bytes.data() + width * i;
        if (point) {
            std::int32_t xy[2];
            std::memcpy(xy, data, sizeof xy);
            lua_createtable(L, 0, 2);
            lua_pushinteger(L, xy[0]);
            lua_setfield(L, -2, "x");
            lua_pushinteger(L, xy[1]);
            lua_setfield(L, -2, "y");
        } else if (type == dvt_Bool) {
            lua_pushboolean(L, *data != 0);
        } else if (type == dvt_Float) {
            float scalar;
            std::memcpy(&scalar, data, sizeof scalar);
            lua_pushnumber(L, scalar);
        } else {
            std::int32_t scalar;
            std::memcpy(&scalar, data, sizeof scalar);
            lua_pushinteger(L, scalar);
        }
        if (!single) lua_rawseti(L, -2, i + 1);
    }
}

} // namespace

// Civ6 Lua::Details::PushDataVariantValue 0x3bf3870, scalar and map subset.
int PushProperty(lua_State* L, const Data::TypedVariant* value) {
    if (!value) return 0;
    if (value->IsArray()) {
        pushArray(L, *value);
        return 1;
    }
    using enum Data::VariantValueType;
    switch (value->GetType()) {
    case dvt_Bool: lua_pushboolean(L, bool(*value)); break;
    case dvt_Int32:
    case dvt_UInt32: lua_pushinteger(L, static_cast<std::int32_t>(value->bits)); break;
    case dvt_Float: lua_pushnumber(L, float(*value)); break;
    case dvt_TypedVariantMap:
        if (value->entries) PushProperties(L, *value->entries);
        break;
    default: lua_pushinteger(L, 0); break;
    }
    return 1;
}

// Civ6 Lua::Details::PushDataVariantMap 0x3bf3df0 and entry writer 0x3bf3fd0.
void PushProperties(lua_State* L, const Data::TypedVariantMap& properties) {
    if (!lua_checkstack(L, 6)) luaL_error(L, "Property table too deep.");
    const auto& names = ScriptMapBindings::Get(L).propertyNames.names;
    lua_createtable(L, 0, properties.GetSize());
    for (const auto& [key, value] : properties) {
        if (key == 0x22ce766e) continue; // reserved vector entry
        auto it = names.find(key);
        if (it != names.end()) lua_pushstring(L, it->second.c_str());
        else lua_pushinteger(L, static_cast<std::int32_t>(key));
        if (value.GetType() == Data::VariantValueType::dvt_TypedVariantMap && !value.entries)
            lua_pushnil(L);
        else
            PushProperty(L, &value);
        lua_rawset(L, -3);
    }
}

// Linux XP2 RVA 0x2c9b170
int GetProperty(lua_State* L, int idx, const PropertyMap& properties) {
    Data::VariantKey key = 0;
    if (lua_isnumber(L, idx)) {
        key = static_cast<Data::VariantKey>(propertyInteger(L, idx));
    } else if (lua_isstring(L, idx)) {
        const char* name = lua_tolstring(L, idx, nullptr);
        if (!*name) return 0;
        key = c6::initialization::MakeHash(name);
    }
    return PushProperty(L, properties.FindVariant(key));
}

// Linux XP2 RVA 0x2c9b200
PropertyResult SetProperty(lua_State* L, int idx, PropertyMap& properties, unsigned int* out) {
    Data::VariantKey key;
    if (lua_isnumber(L, idx)) {
        key = static_cast<Data::VariantKey>(propertyInteger(L, idx));
    } else if (lua_isstring(L, idx)) {
        const char* name = lua_tolstring(L, idx, nullptr);
        if (!*name) return PropertyResult::MissingKey;
        key = ScriptMapBindings::Get(L).propertyNames.RegisterKey(name);
    } else {
        return PropertyResult::InvalidKey;
    }
    if (!key || key == UINT32_MAX) return PropertyResult::InvalidKey;
    if (out) *out = key;
    if (lua_type(L, idx + 1) <= detail::nil)
        return properties.RemoveVariant(key) ? PropertyResult::Removed : PropertyResult::Success;
    readProperty(L, idx + 1, properties.CreateVariant(key));
    return PropertyResult::Updated;
}

// Linux XP2 RVA 0x2ce82f0
int GetNumberOrHash(lua_State* L, int iParamIndex) {
    if (lua_gettop(L) < iParamIndex) return -1;
    if (lua_isnumber(L, iParamIndex)) return propertyInteger(L, iParamIndex);
    if (!lua_isstring(L, iParamIndex)) return -1;
    const char* name = lua_tolstring(L, iParamIndex, nullptr);
    return *name ? int(c6::initialization::MakeHash(name)) : -1;
}

// Linux XP2 RVA 0x2ce83b0
bool GetNumberOrHashArray(lua_State* L, int index, NumberOrHashArray& out) {
    if (lua_type(L, index) != detail::table) return false;
    for (int i = 1; ; ++i) {
        lua_rawgeti(L, index, i);
        const int type = lua_type(L, -1);
        if (type == 3) {
            out.push_back(propertyInteger(L, -1));
        } else if (type == 4) {
            if (const auto* name = lua_tolstring(L, -1, nullptr))
                out.push_back(int(c6::initialization::MakeHash(name)));
        }
        lua_settop(L, -2);
        if (type == detail::nil) return true;
    }
}

} // namespace GameCore::Lua::Utility
