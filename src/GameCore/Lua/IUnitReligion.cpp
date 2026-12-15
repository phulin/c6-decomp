#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Lua/IUnitReligion.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"

namespace GameCore::Lua {

namespace {
Unit::Instance& parentUnit(lua_State* L, const Unit::Religion& religion) {
    const auto& parent = religion.ParentUnit();
    auto* unit = parent ? unitManager(L).EditUnit({GameCore::PlayerTypes(parent->owner), parent->unit, GameCore::Player::ComponentID::UNIT}) : nullptr;
    if (!unit || &unit->religion != &religion) luaL_error(L, "Missing unit religion parent.");
    return *unit;
}

auto& movement(lua_State* L, const Unit::Religion& religion) {
    const auto& unit = parentUnit(L, religion);
    return unitGrants(L).players.at(unit.owner).movement.units.at(unit.id);
}
} // namespace

// Linux XP2 RVA 0x2ce5a70
void IUnitReligion::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetReligiousStrength", lGetReligiousStrength);
    GameCore::Lua::detail::setMethod(L, t, "ChangeReligiousStrength", lChangeReligiousStrength);
    GameCore::Lua::detail::setMethod(L, t, "GetReligionType", lGetReligionType);
    GameCore::Lua::detail::setMethod(L, t, "SetReligionType", lSetReligionType);
    GameCore::Lua::detail::setMethod(L, t, "GetSpreadCharges", lGetSpreadCharges);
    GameCore::Lua::detail::setMethod(L, t, "ChangeSpreadCharges", lChangeSpreadCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetReligiousHealCharges", lGetReligiousHealCharges);
    GameCore::Lua::detail::setMethod(L, t, "ChangeReligiousHealCharges", lChangeReligiousHealCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetNWDeferredCharges", lGetNWDeferredCharges);
    GameCore::Lua::detail::setMethod(L, t, "ChangeNWDeferredCharges", lChangeNWDeferredCharges);
    GameCore::Lua::detail::setMethod(L, t, "GetInitiationYield", lGetInitiationYield);
    GameCore::Lua::detail::setMethod(L, t, "SetInitiationYield", lSetInitiationYield);
    GameCore::Lua::detail::setMethod(L, t, "GetInitiationAmount", lGetInitiationAmount);
    GameCore::Lua::detail::setMethod(L, t, "SetInitiationAmount", lSetInitiationAmount);
    GameCore::Lua::detail::setMethod(L, t, "GetEvictPercent", lGetEvictPercent);
    GameCore::Lua::detail::setMethod(L, t, "SetEvictPercent", lSetEvictPercent);
    GameCore::Lua::detail::setMethod(L, t, "ChangeEvictPercent", lChangeEvictPercent);
    GameCore::Lua::detail::setMethod(L, t, "GetForeignSpreadModifier", lGetForeignSpreadModifier);
    GameCore::Lua::detail::setMethod(L, t, "SetForeignSpreadModifier", lSetForeignSpreadModifier);
    GameCore::Lua::detail::setMethod(L, t, "ChangeForeignSpreadModifier", lChangeForeignSpreadModifier);
    GameCore::Lua::detail::setMethod(L, t, "IsConvertsBarbarians", lIsConvertsBarbarians);
    GameCore::Lua::detail::setMethod(L, t, "SetConvertsBarbarians", lSetConvertsBarbarians);
    GameCore::Lua::detail::setMethod(L, t, "IsNoForeignSpread", lIsNoForeignSpread);
    GameCore::Lua::detail::setMethod(L, t, "SetNoForeignSpread", lSetNoForeignSpread);
    GameCore::Lua::detail::setMethod(L, t, "IsRelicUponDeath", lIsRelicUponDeath);
    GameCore::Lua::detail::setMethod(L, t, "SetRelicUponDeath", lSetRelicUponDeath);
}

// Linux XP2 RVA 0x2ce5f00
int32_t IUnitReligion::lSetReligionType(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    if (religion && lua_gettop(L) >= 2) {
        const auto value = Utility::GetNumberOrHash(L, 2);
        religion->SetReligionType(movement(L, *religion), value, unitManager(L).world.religions.religion_hashes);
    }
    return 0;
}

// Linux XP2 RVA 0x2ce5f60
int32_t IUnitReligion::lGetReligiousStrength(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    Args::pushValue(L, religion->GetReligiousStrength(movement(L, *religion)));
    return 1;
}

// Linux XP2 RVA 0x2ce5f70
int32_t IUnitReligion::lChangeReligiousStrength(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const int delta = Args::toValue<int>(L, GetStartingArgIndex());
    religion->ChangeReligiousStrength(movement(L, *religion), delta);
    return 0;
}

// Linux XP2 RVA 0x2ce5f80
int32_t IUnitReligion::lGetReligionType(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    Args::pushValue(L, religion->GetReligionType(movement(L, *religion)));
    return 1;
}

// Linux XP2 RVA 0x2ce5f90
int32_t IUnitReligion::lGetSpreadCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetSpreadCharges);
}

// Linux XP2 RVA 0x2ce5fa0
int32_t IUnitReligion::lChangeSpreadCharges(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const int delta = Args::toValue<int>(L, GetStartingArgIndex());
    religion->ChangeSpreadCharges(delta, unitServices(L, parentUnit(L, *religion)).effects);
    return 0;
}

// Linux XP2 RVA 0x2ce5fb0
int32_t IUnitReligion::lGetReligiousHealCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetReligiousHealCharges);
}

// Linux XP2 RVA 0x2ce5fc0
int32_t IUnitReligion::lChangeReligiousHealCharges(lua_State* L) {
    auto* religion = GetInstance(L, 1);
    const int delta = Args::toValue<int>(L, GetStartingArgIndex());
    religion->ChangeReligiousHealCharges(delta, unitServices(L, parentUnit(L, *religion)).effects);
    return 0;
}

// Linux XP2 RVA 0x2ce5fd0
int32_t IUnitReligion::lGetNWDeferredCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetNWDeferredCharges);
}

// Linux XP2 RVA 0x2ce5fe0
int32_t IUnitReligion::lChangeNWDeferredCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeNWDeferredCharges);
}

// Linux XP2 RVA 0x2ce5ff0
int32_t IUnitReligion::lGetInitiationYield(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetInitiationYield);
}

// Linux XP2 RVA 0x2ce6000
int32_t IUnitReligion::lSetInitiationYield(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetInitiationYield);
}

// Linux XP2 RVA 0x2ce6010
int32_t IUnitReligion::lGetInitiationAmount(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetInitiationAmount);
}

// Linux XP2 RVA 0x2ce6020
int32_t IUnitReligion::lSetInitiationAmount(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetInitiationAmount);
}

// Linux XP2 RVA 0x2ce6030
int32_t IUnitReligion::lGetEvictPercent(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetEvictPercent);
}

// Linux XP2 RVA 0x2ce6040
int32_t IUnitReligion::lSetEvictPercent(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetEvictPercent);
}

// Linux XP2 RVA 0x2ce6050
int32_t IUnitReligion::lChangeEvictPercent(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeEvictPercent);
}

// Linux XP2 RVA 0x2ce6060
int32_t IUnitReligion::lGetForeignSpreadModifier(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::GetForeignSpreadModifier);
}

// Linux XP2 RVA 0x2ce6070
int32_t IUnitReligion::lSetForeignSpreadModifier(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetForeignSpreadModifier);
}

// Linux XP2 RVA 0x2ce6080
int32_t IUnitReligion::lChangeForeignSpreadModifier(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::ChangeForeignSpreadModifier);
}

// Linux XP2 RVA 0x2ce6090
int32_t IUnitReligion::lIsConvertsBarbarians(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::IsConvertsBarbarians);
}

// Linux XP2 RVA 0x2ce60a0
int32_t IUnitReligion::lSetConvertsBarbarians(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetConvertsBarbarians);
}

// Linux XP2 RVA 0x2ce60b0
int32_t IUnitReligion::lIsNoForeignSpread(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::IsNoForeignSpread);
}

// Linux XP2 RVA 0x2ce60c0
int32_t IUnitReligion::lSetNoForeignSpread(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetNoForeignSpread);
}

// Linux XP2 RVA 0x2ce60d0
int32_t IUnitReligion::lIsRelicUponDeath(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::IsRelicUponDeath);
}

// Linux XP2 RVA 0x2ce60e0
int32_t IUnitReligion::lSetRelicUponDeath(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Religion::SetRelicUponDeath);
}

// Linux XP2 RVA 0x2ce39f0
const char* IUnitReligion::GetTypeName() { return "Unit::Religion"; }

// Linux XP2 RVA 0x2ce5f50
void IUnitReligion::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
