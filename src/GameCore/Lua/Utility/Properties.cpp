#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <cmath>
#include <cstring>

namespace Lua::Details {
namespace {
// XP2 uses cvttsd2si. An unrepresentable conversion produces the minimum
// signed value of the destination width, including for unordered inputs.
int truncate32(double n) {
    n = std::trunc(n);
    return n >= INT32_MIN && n <= INT32_MAX ? static_cast<int>(n) : INT32_MIN;
}

unsigned lowWord64(double n) {
    if (!(n >= -0x1p63 && n < 0x1p63)) return 0;
    return static_cast<unsigned>(static_cast<std::int64_t>(n));
}
} // namespace

// Linux XP2 RVA 0x27a0be0, 0x27b39c0, 0x27bb200, 0x2cbeae0, 0x2cce5f0, 0x2ce8850
int DecodeS32(double n) {
    return n > INT32_MAX ? static_cast<int>(lowWord64(n)) : truncate32(n);
}

// Linux XP2 RVA 0x2ce8880
unsigned DecodeU32(double n) {
    return n < 0 ? static_cast<unsigned>(truncate32(n)) : lowWord64(n);
}

// Linux XP2 RVA 0x2775380, 0x2779360, 0x277e6e0, 0x2785d70, 0x278b710, 0x278e750, 0x2791f80, 0x2795f10, 0x2796d00, 0x27b39f0, 0x27ba6b0, 0x27bb1f0, 0x28121a0, 0x2812610, 0x2812f30, 0x2cb72d0, 0x2cbead0, 0x2cc69a0, 0x2ccc380, 0x2cd6e60, 0x2ce7750, 0x2ceb070, 0x2ceb6a0, 0x2d408e0
void Push(lua_State* L, const char* value) {
    lua_pushstring(L, value);
}

// Linux XP2 RVA 0x2775390, 0x2785d80, 0x278b700, 0x278e760, 0x2791f70, 0x2795f20, 0x2796cf0, 0x27ac590, 0x27b39e0, 0x27ba6d0, 0x280ebe0, 0x2812620, 0x2812f40, 0x2cb72e0, 0x2cbeac0, 0x2cc69b0, 0x2ccc390, 0x2cd6e70, 0x2ce8870, 0x2ceb080, 0x2ceb6b0, 0x2d408f0
void Push(lua_State* L, int value) {
    lua_pushinteger(L, value);
}

// Linux XP2 RVA 0x277e810, 0x2785d90, 0x2791f90, 0x27ba6e0, 0x2d40900
void Push(lua_State* L, bool value) {
    lua_pushboolean(L, value);
}

// Linux XP2 RVA 0x2779370, 0x277e6f0, 0x28121b0
void Push(lua_State* L, float value) {
    lua_pushnumber(L, value);
}

// Linux XP2 RVA 0x2785d60, 0x2795f00, 0x27ba6c0, 0x2812f20, 0x2ceb690
void Push(lua_State* L, double value) {
    lua_pushnumber(L, value);
}

// Linux XP2 RVA 0x2ce7730
void Push(lua_State* L, const std::string& value) {
    Push(L, value.c_str());
}

// Linux XP2 RVA 0x2ce76a0
void Push(lua_State* L, const GameCore::Player::ComponentID& key) {
    lua_createtable(L, 0, 3);
    lua_pushinteger(L, int(key.GetPlayer()));
    lua_setfield(L, -2, "player");
    lua_pushinteger(L, key.GetType());
    lua_setfield(L, -2, "type");
    lua_pushinteger(L, static_cast<int>(key.GetID()));
    lua_setfield(L, -2, "id");
}

// Linux XP2 RVA 0x2ce75d0
void Push(lua_State* L, const Simulation::PlotCoord& location) {
    lua_createtable(L, 0, 2);
    Push(L, location.x);
    lua_setfield(L, -2, "x");
    Push(L, location.y);
    lua_setfield(L, -2, "y");
}
} // namespace Lua::Details

namespace GameCore::Lua::Utility {
using ::Lua::Details::Push;

namespace {

// Civ6 hksi_lua_tointeger (VA 0x2f85d50) truncates to signed 32 bits. LuaJIT
// uses a wider lua_Integer. Match cvttsd2si on overflow and unordered input.
int propertyInteger(lua_State* L, int index) {
    return ::Lua::Details::truncate32(lua_tonumber(L, index));
}

// Linux Civ6 VA 0x3bf41c0 and 0x3bf4380
// Lua::Details::ToVariantValue and TableToTypedVariantMap. Inside tables the switch uses the exact Lua tag, so a string
// of digits remains a string. At the outer level isnumber runs first.
void readProperty(lua_State* L, int idx, Data::TypedVariant& value, Definition::PropertyManager* manager, int depth) {
    const int type = lua_type(L, idx);
    if (type == detail::table) {
        if (depth >= 256 || !lua_checkstack(L, 6)) luaL_error(L, "Property table too deep.");
        value.Clear();
        value.type = 10;
        value.flags = 0x05000000; // Civ6 VA 0x395e680, owned TypedVariantMap.
        value.entries = std::make_shared<Data::TypedVariantMap>();
        if (!manager) manager = &ScriptMapBindings::Get(L).propertyNames;
        lua_pushnil(L);
        while (lua_next(L, idx)) {
            const auto key = lua_type(L, -2) == 4
                ? manager->RegisterKey(lua_tolstring(L, -2, nullptr))
                : static_cast<Data::VariantKey>(propertyInteger(L, -2));
            const int tag = lua_type(L, -1);
            if (tag == 4)
                value.entries->SetVariant(key, lua_tolstring(L, -1, nullptr));
            else if (tag == 1 || tag == 3 || tag == detail::table)
                readProperty(L, lua_gettop(L), (*value.entries)[key], manager, depth + 1);
            lua_settop(L, -2);
        }
    } else if (type == 1) {
        value.Clear();
        value.Set(lua_toboolean(L, idx) != 0);
    } else if (depth ? type == 3 : lua_isnumber(L, idx)) {
        const double number = ::Lua::Details::Get<double>(L, idx);
        value.Clear();
        if (number >= INT32_MIN && number <= INT32_MAX && number == std::trunc(number))
            value.Set(static_cast<std::int32_t>(number));
        else
            value.Set(static_cast<float>(number));
    } else if (type == 4) {
        value.Clear();
        value.Set(::Lua::Details::Get<const char*>(L, idx));
    }
}

// Civ6 VA 0x3bf38ea through 0x3bf3d16. Coordinates use a single record
// for one element, otherwise the ordinary one-based array representation.
void pushArray(lua_State* L, const Data::TypedVariant& value) {
    using enum Data::VariantValueType;
    const auto type = value.GetType();
    const auto count = value.GetElementCount();
    const bool point = type == dvt_Coord2DInt32;
    const unsigned width = point ? 8 : type == dvt_Bool ? 1 : 4;
    if (type == dvt_char8) {
        Push(L, value.AsString());
        return;
    }
    if ((!point && type != dvt_Bool && type != dvt_Int32 && type != dvt_UInt32 && type != dvt_Float)
        || value.bytes.size() < width * count) {
        Push(L, 0);
        return;
    }
    const bool single = point && count == 1;
    if (!single) lua_createtable(L, count, 0);
    for (unsigned i = 0; i < count; ++i) {
        const char* data = value.bytes.data() + width * i;
        if (point) {
            std::int32_t xy[2];
            std::memcpy(xy, data, sizeof xy);
            Push(L, Simulation::PlotCoord::FromXY(xy[0], xy[1]));
        } else if (type == dvt_Bool) {
            Push(L, *data != 0);
        } else if (type == dvt_Float) {
            float scalar;
            std::memcpy(&scalar, data, sizeof scalar);
            Push(L, scalar);
        } else {
            std::int32_t scalar;
            std::memcpy(&scalar, data, sizeof scalar);
            Push(L, scalar);
        }
        if (!single) lua_rawseti(L, -2, i + 1);
    }
}

} // namespace

void ToVariantValue(lua_State* L, int index, Data::TypedVariant& value, Definition::PropertyManager* manager) {
    if (lua_gettop(L) >= index) readProperty(L, index, value, manager, 0);
}

// Linux Civ6 VA 0x3bf3870
// Lua::Details::PushDataVariantValue, scalar, map and vector subset.
static int pushValue(lua_State* L, const Data::TypedVariant* value, bool resolveNames,
                     const Definition::PropertyManager* manager) {
    if (!value) return 0;
    if (value->IsArray()) {
        pushArray(L, *value);
        return 1;
    }
    using enum Data::VariantValueType;
    switch (value->GetType()) {
    case dvt_Bool: Push(L, bool(*value)); break;
    case dvt_Int32:
    case dvt_UInt32: Push(L, static_cast<std::int32_t>(value->bits)); break;
    case dvt_Float: Push(L, float(*value)); break;
    case dvt_TypedVariantVector:
        // Civ6 VA 0x3bf40b2 and 0x3bf3d50. Vector positions bypass key lookup.
        if (!value->entries) {
            lua_pushnil(L);
        } else {
            if (!lua_checkstack(L, 6)) luaL_error(L, "Property table too deep.");
            lua_createtable(L, value->entries->GetSize(), 0);
            int index = 1;
            for (const auto& entry : *value->entries) {
                pushValue(L, &entry.second, resolveNames, manager);
                lua_rawseti(L, -2, index++);
            }
        }
        break;
    case dvt_TypedVariantMap:
        if (value->entries) PushDataVariantMap(L, *value->entries, resolveNames, manager);
        else lua_pushnil(L);
        break;
    default: Push(L, 0); break;
    }
    return 1;
}

// Linux Civ6 VA 0x3bf3df0
// Lua::Details::PushDataVariantMap and its local entry writer (Civ6 VA 0x3bf3fd0).
void PushDataVariantMap(lua_State* L, const Data::TypedVariantMap& properties, bool resolveNames,
                        const Definition::PropertyManager* manager) {
    if (!lua_checkstack(L, 6)) luaL_error(L, "Property table too deep.");
    if (resolveNames && !manager) manager = &ScriptMapBindings::Get(L).propertyNames;
    lua_createtable(L, 0, properties.GetSize());
    for (const auto& [key, value] : properties) {
        if (key == 0x22ce766e) continue; // reserved vector entry
        if (resolveNames && manager->names.contains(key)) Push(L, manager->names.at(key));
        else Push(L, static_cast<std::int32_t>(key));
        pushValue(L, &value, resolveNames, manager);
        lua_rawset(L, -3);
    }
}

int PushProperty(lua_State* L, const Data::TypedVariant* value, const Definition::PropertyManager* manager) {
    return pushValue(L, value, true, manager);
}

void PushProperties(lua_State* L, const Data::TypedVariantMap& properties, const Definition::PropertyManager* manager) {
    PushDataVariantMap(L, properties, true, manager);
}

// Linux XP2 RVA 0x2c9b170
int GetProperty(lua_State* L, int idx, const PropertyMap& properties) {
    Data::VariantKey key = 0;
    if (lua_isnumber(L, idx)) {
        key = static_cast<Data::VariantKey>(propertyInteger(L, idx));
    } else if (lua_isstring(L, idx)) {
        const char* name = ::Lua::Details::Get<const char*>(L, idx);
        if (!*name) return 0;
        key = GameCore::Utilities::MakeHash(name);
    }
    return PushProperty(L, properties.FindVariant(key));
}

// Linux XP2 RVA 0x2c9b200
PropertyResult SetProperty(lua_State* L, int idx, PropertyMap& properties, unsigned int* out) {
    Data::VariantKey key;
    if (lua_isnumber(L, idx)) {
        key = static_cast<Data::VariantKey>(propertyInteger(L, idx));
    } else if (lua_isstring(L, idx)) {
        const char* name = ::Lua::Details::Get<const char*>(L, idx);
        if (!*name) return PropertyResult::MissingKey;
        key = ScriptMapBindings::Get(L).propertyNames.RegisterKey(name);
    } else {
        return PropertyResult::InvalidKey;
    }
    if (!key || key == UINT32_MAX) return PropertyResult::InvalidKey;
    if (out) *out = key;
    if (lua_type(L, idx + 1) <= detail::nil)
        return properties.RemoveVariant(key) ? PropertyResult::Removed : PropertyResult::Success;
    ToVariantValue(L, idx + 1, properties.CreateVariant(key));
    return PropertyResult::Updated;
}

// Linux XP2 RVA 0x2ce82f0
int GetNumberOrHash(lua_State* L, int iParamIndex) {
    if (lua_gettop(L) < iParamIndex) return -1;
    if (lua_isnumber(L, iParamIndex)) return propertyInteger(L, iParamIndex);
    if (!lua_isstring(L, iParamIndex)) return -1;
    const char* name = lua_tolstring(L, iParamIndex, nullptr);
    return *name ? int(GameCore::Utilities::MakeHash(name)) : -1;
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
                out.push_back(int(GameCore::Utilities::MakeHash(name)));
        }
        lua_settop(L, -2);
        if (type == detail::nil) return true;
    }
}

} // namespace GameCore::Lua::Utility
