#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "Host.hpp"
#include "../Data/Variant.inl"
#include "CivTech/Libs/Lua/Lua_Common.parts/Conversions.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "Reconstruction/src/Platform/Memory.hpp"

namespace Lua {

template<>
inline float Details::Get<float>(lua_State* L, int index) { return static_cast<float>(lua_tonumber(L, index)); }

template<>
inline bool Details::Get<bool>(lua_State* L, int index) { return lua_toboolean(L, index); }

template<>
inline void Details::ArgValidator<double>::Validate(lua_Number&, bool&, lua_State*) {}

template<>
inline double Details::FromLuaAnalog<double>::Convert(lua_Number value) { return value; }

// Linux Civ6 VA 0x3255ff0
Value::operator bool() const { return GetAs<bool>(); }

// Linux Civ6 VA 0x3bf5400
Value::operator double() const { return GetAs<double>(); }

namespace Details {

template<class T>
static T ArrayElement(const Value& field) {
    LockAccess();
    T result{};
    if (field.Push()) {
        result = Get<T>(field.GetLuaState(), lua_gettop(field.GetLuaState()));
        lua_pop(field.GetLuaState(), 1);
    }
    UnlockAccess();
    return result;
}

// Windows XP2 RVA 0x9af980
void ToArray(lua_State*, Table& table, Type type, unsigned count, bool integral,
             ::Data::TypedVariant& value, ::Data::TypedVariantManager& manager) {
    if (type == TYPE_NUMBER) {
        if (integral) {
            manager.CreateVariant(value, static_cast<const unsigned*>(nullptr), count);
            auto* out = value.IsArray() ? static_cast<unsigned*>(value.GetValue().m_pBuffer) : nullptr;
            for (auto it = table.begin(); it != table.end() && count--; ++it)
                *out++ = ArrayElement<int>(it->second);
        } else {
            manager.CreateVariant(value, static_cast<const float*>(nullptr), count);
            auto* out = value.IsArray() ? static_cast<float*>(value.GetValue().m_pBuffer) : nullptr;
            for (auto it = table.begin(); it != table.end() && count--; ++it)
                *out++ = ArrayElement<float>(it->second);
        }
    } else if (type == TYPE_BOOLEAN) {
        manager.CreateVariant(value, static_cast<const bool*>(nullptr), count);
        auto* out = value.IsArray() ? static_cast<bool*>(value.GetValue().m_pBuffer) : nullptr;
        for (auto it = table.begin(); it != table.end() && count--; ++it)
            *out++ = ArrayElement<bool>(it->second);
    } else if (type == TYPE_STRING) {
        manager.CreateVariantVector(value);
        auto* out = value.GetType() == ::Data::VariantValueType::dvt_TypedVariantVector
            ? value.GetValue().m_pkTypedVariantVector : nullptr;
        for (auto it = table.begin(); it != table.end() && count--; ++it)
            out->AddVariant(ArrayElement<const char*>(it->second));
    }
}

// Copies a script table into a property map, and the tables in it into maps of
// their own.
// Linux Civ6 VA 0x3bf4380
void TableToTypedVariantMap(lua_State* L, Table& table, ::Data::TypedVariantMap* map) {
    for (auto field = table.begin(); field != table.end(); ++field) {
        unsigned int key;
        if (field->first.GetType() == TYPE_STRING) {
            const String name = field->first.ToString();
            key = map->GetManager()->RegisterKey(name.c_str());
        } else {
            key = field->first.GetAs<int>();
        }

        switch (field->second.GetType()) {
        case TYPE_NIL: map->SetVariant(key, 0u); break;
        case TYPE_BOOLEAN: {
            const bool flag = field->second;
            map->SetVariant(key, flag);
            break;
        }
        case TYPE_NUMBER: {
            const int whole = field->second;
            const double number = field->second;
            if (number != whole) map->SetVariant(key, static_cast<float>(number));
            else map->SetVariant(key, whole);
            break;
        }
        case TYPE_STRING: {
            const char* const text = field->second;
            map->SetVariant(key, text);
            break;
        }
        case TYPE_TABLE: {
            Table child(field->second);
            auto* childMap = new (Platform::GetMemBlockType(),
                R"(G:\BuildAgent\work\26d31e7d2eca7bbe\CivTech\Libs\Lua\Lua_DataVariantSupport.cpp)", 516, 51, 0) ::Data::TypedVariantMap;
            childMap->SetManager(map->GetManager());
            map->SetVariant(key, childMap);
            TableToTypedVariantMap(L, child, childMap);
            break;
        }
        default: break;
        }
    }
}

// Linux Civ6 VA 0x3bf4310
void TableToTypedVariantMap(lua_State* L, int index, ::Data::TypedVariantMap* map) {
    if (lua_istable(L, index)) {
        Table table(L, index);
        TableToTypedVariantMap(L, table, map);
    }
}

} // namespace Details

} // namespace Lua
