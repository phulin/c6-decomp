#include "GameCore/City/Instance.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/CityTransferTypes.hpp"
#include "GameCore/Lua/IDistrict.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.inl"
#include "GameCore/Lua/ICity.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "au/GameCore/Lua/IDistrict.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cabf30
void IDistrict::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2caba10
void IDistrict::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lIsComplete, 0, "lIsComplete", 0);
    lua_setfield(L, t, "IsComplete");
    hks_pushnamedcclosure(L, lIsPillaged, 0, "lIsPillaged", 0);
    lua_setfield(L, t, "IsPillaged");
    hks_pushnamedcclosure(L, lSetPillaged, 0, "lSetPillaged", 0);
    lua_setfield(L, t, "SetPillaged");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lGetType, 0, "lGetType", 0);
    lua_setfield(L, t, "GetType");
    hks_pushnamedcclosure(L, lGetDamage, 0, "lGetDamage", 0);
    lua_setfield(L, t, "GetDamage");
    hks_pushnamedcclosure(L, lSetDamage, 0, "lSetDamage", 0);
    lua_setfield(L, t, "SetDamage");
    hks_pushnamedcclosure(L, lChangeDamage, 0, "lChangeDamage", 0);
    lua_setfield(L, t, "ChangeDamage");
    hks_pushnamedcclosure(L, lGetMaxDamage, 0, "lGetMaxDamage", 0);
    lua_setfield(L, t, "GetMaxDamage");
    hks_pushnamedcclosure(L, lGetDefenseStrength, 0, "lGetDefenseStrength", 0);
    lua_setfield(L, t, "GetDefenseStrength");
    hks_pushnamedcclosure(L, lGetYield, 0, "lGetYield", 0);
    lua_setfield(L, t, "GetYield");
    hks_pushnamedcclosure(L, lGetProperty, 0, "lGetProperty", 0);
    lua_setfield(L, t, "GetProperty");
    hks_pushnamedcclosure(L, lSetProperty, 0, "lSetProperty", 0);
    lua_setfield(L, t, "SetProperty");
}

// Linux XP2 RVA 0x2cabf40
int32 IDistrict::lGetX(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetX);
}

// Linux XP2 RVA 0x2cabf50
int32 IDistrict::lGetY(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetY);
}

// Linux XP2 RVA 0x2cabf60
int32 IDistrict::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetID);
}

// Linux XP2 RVA 0x2cabf70
int32 IDistrict::lIsComplete(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::IsComplete);
}

// Linux XP2 RVA 0x2cabf80
int32 IDistrict::lIsPillaged(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::IsPillaged);
}

// Linux XP2 RVA 0x2cabf90
int32 IDistrict::lGetOwner(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetOwner);
}

// Linux XP2 RVA 0x2cabfa0
int32 IDistrict::lGetType(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetType);
}

// Linux XP2 RVA 0x2cabfb0
int32 IDistrict::lGetDamage(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::GetDamage);
}

// Linux XP2 RVA 0x2cabfc0
int32 IDistrict::lSetDamage(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::SetDamage);
}

// Linux XP2 RVA 0x2cabfd0
int32 IDistrict::lChangeDamage(lua_State* L) {
    return BasicLuaMethod(L, &District::Instance::ChangeDamage);
}

// Linux XP2 RVA 0x2cabe80
int32 IDistrict::lGetProperty(lua_State* L) {
    return Utility::GetProperty(L, 2, GetInstance(L, 1, true)->GetDynamicProperties());
}

// Linux XP2 RVA 0x2cabeb0
int32 IDistrict::lSetProperty(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    uint key;
    const auto result = Utility::SetProperty(L, 2, instance->EditDynamicProperties(), &key);
    if (result == Utility::PropertyResult::Updated || result == Utility::PropertyResult::Removed)
        Reporting::Event::Send(0x9ef8f3e7u, instance->GetComponentID(), int(key));
    return 0;
}

// Linux XP2 RVA 0x2cabe00
int32 IDistrict::lGetCity(lua_State* L) {
    auto* district = GetInstance(L, 1, true);
    if (district) {
        ICity::Push(L, const_cast<City::Instance*>(district->GetCity()));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cabfe0
int32 IDistrict::lGetMaxDamage(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::District::Instance::GetMaxDamage);
}

// Linux XP2 RVA 0x2cabff0
int32 IDistrict::lGetYield(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::District::Instance::GetYield);
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cabd40
int32 IDistrict::lGetLocation(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetX());
    lua_pushinteger(L, instance->GetY());
    return 2;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cabd90
int32 IDistrict::lSetPillaged(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    if (instance) {
        const auto value = lua_toboolean(L, 2);
        auto* city = instance->EditCity();
        if (city) {
            auto& districts = city->EditDistricts();
            districts.SetPillaged(instance, value, static_cast<GameCore::PlayerTypes>(-1), static_cast<GameCore::CityTransferTypes>(-1));
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
