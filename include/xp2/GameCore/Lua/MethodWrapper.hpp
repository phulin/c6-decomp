#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Lua {

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic">> {
protected:
    // XP2 declaration 0x276e4e0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">);
    // XP2 declaration 0x276e650
    // DWARF: static int32 BasicLuaMethod<GameCore::AI::DiplomaticThreat, GameCore::PlayerTypes>(lua_State * L, GameCore::AI::DiplomaticThreat (GameCore::Cache::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::AI::DiplomaticThreat (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"GameCore::AI::DiplomaticThreat, GameCore::PlayerTypes">);
    // XP2 declaration 0x276e6d0
    // DWARF: static int32 BasicLuaMethod<GameCore::AI::DiplomaticTrust, GameCore::PlayerTypes>(lua_State * L, GameCore::AI::DiplomaticTrust (GameCore::Cache::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::AI::DiplomaticTrust (GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"GameCore::AI::DiplomaticTrust, GameCore::PlayerTypes">);
    // XP2 declaration 0x276e750
    // DWARF: static int32 BasicLuaMethod<const char *, GameCore::PlayerTypes>(lua_State * L, const char *(GameCore::Cache::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Cache::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"const char *, GameCore::PlayerTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">> {
protected:
    // XP2 declaration 0x276fa10
    // DWARF: static int32 BasicLuaMethod<int, int, int>(lua_State * L, int (GameCore::Cache::Barbarian::Manager::* func)(int, int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Barbarian::Manager::*)(int, int) const"> func, xp2::Specialization<"int, int, int">);
    // XP2 declaration 0x276fab0
    // DWARF: static int32 BasicLuaMethod<GameCore::BarbarianTribeTypes, int>(lua_State * L, GameCore::BarbarianTribeTypes (GameCore::Cache::Barbarian::Manager::* func)(int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BarbarianTribeTypes (GameCore::Cache::Barbarian::Manager::*)(int) const"> func, xp2::Specialization<"GameCore::BarbarianTribeTypes, int">);
    // XP2 declaration 0x276fb30
    // DWARF: static int32 BasicLuaMethod<GameCore::BarbarianNameTypes, int>(lua_State * L, GameCore::BarbarianNameTypes (GameCore::Cache::Barbarian::Manager::* func)(int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BarbarianNameTypes (GameCore::Cache::Barbarian::Manager::*)(int) const"> func, xp2::Specialization<"GameCore::BarbarianNameTypes, int">);
    // XP2 declaration 0x276fbb0
    // DWARF: static int32 BasicLuaMethod<int, int>(lua_State * L, int (GameCore::Cache::Barbarian::Manager::* func)(int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Barbarian::Manager::*)(int) const"> func, xp2::Specialization<"int, int">);
    // XP2 declaration 0x276fc20
    // DWARF: static int32 BasicLuaMethod<int, int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Barbarian::Manager::* func)(int, GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Barbarian::Manager::*)(int, GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, int, GameCore::PlayerTypes">);
    // XP2 declaration 0x276fca0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, int>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Barbarian::Manager::* func)(int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Barbarian::Manager::*)(int) const"> func, xp2::Specialization<"GameCore::PlayerTypes, int">);
    // XP2 declaration 0x276fd20
    // DWARF: static int32 BasicLuaMethod<int, int, GameCore::PlayerTypes, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Barbarian::Manager::* func)(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Barbarian::Manager::*)(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, int, GameCore::PlayerTypes, GameCore::PlayerTypes">);
    // XP2 declaration 0x276fdc0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::UnitTypes>(lua_State * L, bool (GameCore::Cache::Barbarian::Manager::* func)(GameCore::UnitTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Barbarian::Manager::*)(GameCore::UnitTypes) const"> func, xp2::Specialization<"bool, GameCore::UnitTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance">> {
protected:
    // XP2 declaration 0x2773970
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::City::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27739e0
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Cache::City::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Cache::City::Instance::*)() const"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x2773a50
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::City::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::City::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x2773ad0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::City::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Instance::*)() const"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">> {
protected:
    // XP2 declaration 0x2776220
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State * L, bool (GameCore::Cache::City::Buildings::* func)(GameCore::BuildingTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"bool, GameCore::BuildingTypes">);
    // XP2 declaration 0x27762b0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::City::Buildings::* func)(GameCore::BuildingTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::BuildingTypes">);
    // XP2 declaration 0x2776320
    // DWARF: static int32 BasicLuaMethod<GameCore::GreatWorkListIndex, GameCore::BuildingTypes, int>(lua_State * L, GameCore::GreatWorkListIndex (GameCore::Cache::City::Buildings::* func)(GameCore::BuildingTypes, int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatWorkListIndex (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes, int) const"> func, xp2::Specialization<"GameCore::GreatWorkListIndex, GameCore::BuildingTypes, int">);
    // XP2 declaration 0x27763b0
    // DWARF: static int32 BasicLuaMethod<GameCore::GreatWorkSlotTypes, GameCore::BuildingTypes, int>(lua_State * L, GameCore::GreatWorkSlotTypes (GameCore::Cache::City::Buildings::* func)(GameCore::BuildingTypes, int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatWorkSlotTypes (GameCore::Cache::City::Buildings::*)(GameCore::BuildingTypes, int) const"> func, xp2::Specialization<"GameCore::GreatWorkSlotTypes, GameCore::BuildingTypes, int">);
    // XP2 declaration 0x2776440
    // DWARF: static int32 BasicLuaMethod<GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex>(lua_State * L, GameCore::GreatWorkTypes (GameCore::Cache::City::Buildings::* func)(GameCore::GreatWorkListIndex) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatWorkTypes (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const"> func, xp2::Specialization<"GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex">);
    // XP2 declaration 0x27764d0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::GreatWorkListIndex>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::City::Buildings::* func)(GameCore::GreatWorkListIndex) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::GreatWorkListIndex">);
    // XP2 declaration 0x2776540
    // DWARF: static int32 BasicLuaMethod<int, GameCore::GreatWorkListIndex>(lua_State * L, int (GameCore::Cache::City::Buildings::* func)(GameCore::GreatWorkListIndex) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const"> func, xp2::Specialization<"int, GameCore::GreatWorkListIndex">);
    // XP2 declaration 0x27765b0
    // DWARF: static int32 BasicLuaMethod<const char *, GameCore::GreatWorkListIndex>(lua_State * L, const char *(GameCore::Cache::City::Buildings::* func)(GameCore::GreatWorkListIndex) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Cache::City::Buildings::*)(GameCore::GreatWorkListIndex) const"> func, xp2::Specialization<"const char *, GameCore::GreatWorkListIndex">);
    // XP2 declaration 0x2776620
    // DWARF: static int32 BasicLuaMethod<int, GameCore::YieldTypes, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::City::Buildings::* func)(GameCore::YieldTypes, GameCore::BuildingTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Buildings::*)(GameCore::YieldTypes, GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::YieldTypes, GameCore::BuildingTypes">);
    // XP2 declaration 0x27766b0
    // DWARF: static int32 BasicLuaMethod<int, bool, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::City::Buildings::* func)(bool, GameCore::BuildingTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Buildings::*)(bool, GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, bool, GameCore::BuildingTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens">> {
protected:
    // XP2 declaration 0x2776a10
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State * L, bool (GameCore::Cache::City::Citizens::* func)(GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Citizens::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"bool, GameCore::YieldTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity">> {
protected:
    // XP2 declaration 0x2779890
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::CulturalIdentity::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x2779950
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::City::CulturalIdentity::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x27799b0
    // DWARF: static int32 BasicLuaMethod<const GameCore::IdentityConversionOutcome>(lua_State * L, const GameCore::IdentityConversionOutcome (GameCore::Cache::City::CulturalIdentity::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"GameCore::IdentityConversionOutcome (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"const GameCore::IdentityConversionOutcome">);
    // XP2 declaration 0x2779a10
    // DWARF: static int32 BasicLuaMethod<const int>(lua_State * L, const int (GameCore::Cache::City::CulturalIdentity::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"int (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"const int">);
    // XP2 declaration 0x2779a80
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::City::CulturalIdentity::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2779ad0
    // DWARF: static int32 BasicLuaMethod<GameCore::LoyaltyLevels>(lua_State * L, GameCore::LoyaltyLevels (GameCore::Cache::City::CulturalIdentity::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::LoyaltyLevels (GameCore::Cache::City::CulturalIdentity::*)() const"> func, xp2::Specialization<"GameCore::LoyaltyLevels">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture">> {
protected:
    // XP2 declaration 0x2779fc0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::City::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Culture::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x277a010
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::Culture::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts">> {
protected:
    // XP2 declaration 0x277a9a0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::DistrictTypes, bool, bool>(lua_State * L, bool (GameCore::Cache::City::Districts::* func)(GameCore::DistrictTypes, bool, bool) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Districts::*)(GameCore::DistrictTypes, bool, bool) const"> func, xp2::Specialization<"bool, GameCore::DistrictTypes, bool, bool">);
    // XP2 declaration 0x277aa60
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::City::Districts::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Districts::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x277aab0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::DistrictTypes>(lua_State * L, bool (GameCore::Cache::City::Districts::* func)(GameCore::DistrictTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Districts::*)(GameCore::DistrictTypes) const"> func, xp2::Specialization<"bool, GameCore::DistrictTypes">);
    // XP2 declaration 0x277ab20
    // DWARF: static int32 BasicLuaMethod<int, bool, bool, bool, bool>(lua_State * L, int (GameCore::Cache::City::Districts::* func)(bool, bool, bool, bool) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Districts::*)(bool, bool, bool, bool) const"> func, xp2::Specialization<"int, bool, bool, bool, bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth">> {
protected:
    // XP2 declaration 0x277bb00
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::City::Growth::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Growth::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x277bb50
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Growth::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::Growth::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x277bbb0
    // DWARF: static int32 BasicLuaMethod<GameCore::HappinessTypes>(lua_State * L, GameCore::HappinessTypes (GameCore::Cache::City::Growth::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HappinessTypes (GameCore::Cache::City::Growth::*)() const"> func, xp2::Specialization<"GameCore::HappinessTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power">> {
protected:
    // XP2 declaration 0x277ebf0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Power::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::Power::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x277ed00
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::City::Power::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Power::*)() const"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion">> {
protected:
    // XP2 declaration 0x277f620
    // DWARF: static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::Cache::City::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::Cache::City::Religion::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">);
    // XP2 declaration 0x277f680
    // DWARF: static int32 BasicLuaMethod<GameCore::BeliefTypes>(lua_State * L, GameCore::BeliefTypes (GameCore::Cache::City::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BeliefTypes (GameCore::Cache::City::Religion::*)() const"> func, xp2::Specialization<"GameCore::BeliefTypes">);
    // XP2 declaration 0x277f6e0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::Religion::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x277f740
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::ReligionTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Religion::* func)(GameCore::ReligionTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::City::Religion::*)(GameCore::ReligionTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::ReligionTypes">);
    // XP2 declaration 0x277f7e0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::City::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::City::Religion::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade">> {
protected:
    // XP2 declaration 0x277ffd0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::City::Trade::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::City::Trade::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">> {
protected:
    // XP2 declaration 0x2781fa0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2782010
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Cache::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x2782060
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27820b0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x2782100
    // DWARF: static int32 BasicLuaMethod<GameCore::DistrictTypes>(lua_State * L, GameCore::DistrictTypes (GameCore::Cache::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::DistrictTypes (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"GameCore::DistrictTypes">);
    // XP2 declaration 0x2782160
    // DWARF: static int32 BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State * L, int (GameCore::Cache::District::Instance::* func)(GameCore::DefenseTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::District::Instance::*)(GameCore::DefenseTypes) const"> func, xp2::Specialization<"int, GameCore::DefenseTypes">);
    // XP2 declaration 0x27821f0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::District::Instance::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x2782250
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::YieldTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::District::Instance::* func)(GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::District::Instance::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::YieldTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">> {
protected:
    // XP2 declaration 0x278ace0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x278ad40
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Game::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Game::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x278ad80
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Instance::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Instance::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
    // XP2 declaration 0x278adf0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Instance::* func)(GameCore::PlayerTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Instance::*)(GameCore::PlayerTypes)"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
    // XP2 declaration 0x278ae50
    // DWARF: static int32 BasicLuaMethod<GameCore::TurnPhaseTypes>(lua_State * L, GameCore::TurnPhaseTypes (GameCore::Cache::Game::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TurnPhaseTypes (GameCore::Cache::Game::Instance::*)() const"> func, xp2::Specialization<"GameCore::TurnPhaseTypes">);
    // XP2 declaration 0x278aea0
    // DWARF: static int32 BasicLuaMethod<const char *>(lua_State * L, const char *(GameCore::Cache::Game::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Cache::Game::Instance::*)() const"> func, xp2::Specialization<"const char *">);
    // XP2 declaration 0x278aee0
    // DWARF: static int32 BasicLuaMethod<GameCore::TurnSegmentTypes>(lua_State * L, GameCore::TurnSegmentTypes (GameCore::Cache::Game::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TurnSegmentTypes (GameCore::Cache::Game::Instance::*)() const"> func, xp2::Specialization<"GameCore::TurnSegmentTypes">);
    // XP2 declaration 0x278af30
    // DWARF: static int32 BasicLuaMethod<GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex>(lua_State * L, GameCore::GreatWorkTypes (GameCore::Cache::Game::Instance::* func)(GameCore::GreatWorkListIndex) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatWorkTypes (GameCore::Cache::Game::Instance::*)(GameCore::GreatWorkListIndex) const"> func, xp2::Specialization<"GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager">> {
protected:
    // XP2 declaration 0x278c470
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State * L, bool (GameCore::Cache::Game::Economic::Manager::* func)(GameCore::PlayerTypes, GameCore::ResourceTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes, GameCore::ResourceTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::ResourceTypes">);
    // XP2 declaration 0x278c510
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Economic::Manager::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Economic::Manager::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras">> {
protected:
    // XP2 declaration 0x278e9e0
    // DWARF: static int32 BasicLuaMethod<GameCore::EraTypes>(lua_State * L, GameCore::EraTypes (GameCore::Cache::Game::Eras::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::EraTypes (GameCore::Cache::Game::Eras::*)() const"> func, xp2::Specialization<"GameCore::EraTypes">);
    // XP2 declaration 0x278ea40
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::Eras::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::Eras::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x278ea90
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Eras::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
    // XP2 declaration 0x278eb10
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Game::Eras::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::Eras::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager">> {
protected:
    // XP2 declaration 0x2786a60
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::Fallout::Manager::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::Fallout::Manager::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople">> {
protected:
    // XP2 declaration 0x278f880
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State * L, int (GameCore::Cache::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes">);
    // XP2 declaration 0x278f920
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State * L, bool (GameCore::Cache::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes">);
    // XP2 declaration 0x278f9a0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State * L, int (GameCore::Cache::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes">);
    // XP2 declaration 0x278fa40
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State * L, bool (GameCore::Cache::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager">> {
protected:
    // XP2 declaration 0x278fec0
    // DWARF: static int32 BasicLuaMethod<GameCore::HeroClassTypes, GameCore::UnitTypes>(lua_State * L, GameCore::HeroClassTypes (GameCore::Cache::Game::HeroesManager::* func)(GameCore::UnitTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HeroClassTypes (GameCore::Cache::Game::HeroesManager::*)(GameCore::UnitTypes) const"> func, xp2::Specialization<"GameCore::HeroClassTypes, GameCore::UnitTypes">);
    // XP2 declaration 0x278ff50
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::HeroClassTypes>(lua_State * L, bool (GameCore::Cache::Game::HeroesManager::* func)(GameCore::PlayerTypes, GameCore::HeroClassTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::HeroesManager::*)(GameCore::PlayerTypes, GameCore::HeroClassTypes)"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::HeroClassTypes">);
    // XP2 declaration 0x278ffe0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::HeroClassTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Game::HeroesManager::* func)(GameCore::HeroClassTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Game::HeroesManager::*)(GameCore::HeroClassTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::HeroClassTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager">> {
protected:
    // XP2 declaration 0x2792af0
    // DWARF: static int32 BasicLuaMethod<GameCore::MomentTypes, int>(lua_State * L, GameCore::MomentTypes (GameCore::Cache::Game::History::Manager::* func)(int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::MomentTypes (GameCore::Cache::Game::History::Manager::*)(int) const"> func, xp2::Specialization<"GameCore::MomentTypes, int">);
    // XP2 declaration 0x2792b80
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::History::Manager::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::History::Manager::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion">> {
protected:
    // XP2 declaration 0x2796710
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::ReligionTypes>(lua_State * L, bool (GameCore::Cache::Game::Religion::* func)(GameCore::ReligionTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Religion::*)(GameCore::ReligionTypes) const"> func, xp2::Specialization<"bool, GameCore::ReligionTypes">);
    // XP2 declaration 0x2796790
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::ReligionTypes, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Religion::* func)(GameCore::ReligionTypes, GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Religion::*)(GameCore::ReligionTypes, GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::ReligionTypes, GameCore::PlayerTypes">);
    // XP2 declaration 0x2796810
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State * L, bool (GameCore::Cache::Game::Religion::* func)(GameCore::BeliefTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes) const"> func, xp2::Specialization<"bool, GameCore::BeliefTypes">);
    // XP2 declaration 0x2796890
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State * L, bool (GameCore::Cache::Game::Religion::* func)(GameCore::BeliefTypes, GameCore::ReligionTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const"> func, xp2::Specialization<"bool, GameCore::BeliefTypes, GameCore::ReligionTypes">);
    // XP2 declaration 0x2796910
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Game::Religion::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance">> {
protected:
    // XP2 declaration 0x27974a0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Governor::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Governor::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2797500
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Governor::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Governor::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x2797560
    // DWARF: static int32 BasicLuaMethod<const char *>(lua_State * L, const char *(GameCore::Cache::Governor::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Cache::Governor::Instance::*)() const"> func, xp2::Specialization<"const char *">);
    // XP2 declaration 0x27975c0
    // DWARF: static int32 BasicLuaMethod<GameCore::GovernorTypes>(lua_State * L, GameCore::GovernorTypes (GameCore::Cache::Governor::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GovernorTypes (GameCore::Cache::Governor::Instance::*)() const"> func, xp2::Specialization<"GameCore::GovernorTypes">);
    // XP2 declaration 0x2797650
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Governor::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Governor::Instance::*)() const"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance">> {
protected:
    // XP2 declaration 0x27996c0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Map::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Map::Instance::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">> {
protected:
    // XP2 declaration 0x27a10c0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x27a1120
    // DWARF: static int32 BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"std::__1::basic_string<char>">);
    // XP2 declaration 0x27a11c0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27a1210
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">);
    // XP2 declaration 0x27a1290
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Player::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27a12f0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::GovernmentTypes>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(GameCore::GovernmentTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentTypes) const"> func, xp2::Specialization<"int, GameCore::GovernmentTypes">);
    // XP2 declaration 0x27a1370
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State * L, bool (GameCore::Cache::Player::Culture::* func)(GameCore::CivicTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const"> func, xp2::Specialization<"bool, GameCore::CivicTypes">);
    // XP2 declaration 0x27a13f0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::CivicTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Culture::* func)(GameCore::CivicTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::CivicTypes">);
    // XP2 declaration 0x27a14c0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::CivicTypes>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(GameCore::CivicTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(GameCore::CivicTypes) const"> func, xp2::Specialization<"int, GameCore::CivicTypes">);
    // XP2 declaration 0x27a1570
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Cache::Player::Culture::* func)(GameCore::TechTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Culture::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"bool, GameCore::TechTypes">);
    // XP2 declaration 0x27a1630
    // DWARF: static int32 BasicLuaMethod<GameCore::CivicTypes>(lua_State * L, GameCore::CivicTypes (GameCore::Cache::Player::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::CivicTypes (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"GameCore::CivicTypes">);
    // XP2 declaration 0x27a1690
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Cache::Player::Culture::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Cache::Player::Culture::*)(bool)"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27a16f0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(GameCore::GovernmentBonusTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(GameCore::GovernmentBonusTypes) const"> func, xp2::Specialization<"int, GameCore::GovernmentBonusTypes">);
    // XP2 declaration 0x27a1770
    // DWARF: static int32 BasicLuaMethod<int, int>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(int) const"> func, xp2::Specialization<"int, int">);
    // XP2 declaration 0x27a17e0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Culture::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Culture::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
    // XP2 declaration 0x27a1850
    // DWARF: static int32 BasicLuaMethod<GameCore::BuildingTypes>(lua_State * L, GameCore::BuildingTypes (GameCore::Cache::Player::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BuildingTypes (GameCore::Cache::Player::Culture::*)() const"> func, xp2::Specialization<"GameCore::BuildingTypes">);
    // XP2 declaration 0x280f250
    // DWARF: static int32 BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(GameCore::BuildingTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Culture::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::BuildingTypes">);
    // XP2 declaration 0x2813820
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State * L, bool (GameCore::Cache::Player::Culture::* func)(GameCore::BuildingTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Culture::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"bool, GameCore::BuildingTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">> {
protected:
    // XP2 declaration 0x27a30b0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Player::Diplomacy::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Diplomacy::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27a3100
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
    // XP2 declaration 0x27a3180
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">);
    // XP2 declaration 0x27a31f0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Diplomacy::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Diplomacy::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27a3240
    // DWARF: static int32 BasicLuaMethod<GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes>(lua_State * L, GameCore::DiplomaticVisibilityTypes (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::DiplomaticVisibilityTypes (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes">);
    // XP2 declaration 0x27a32c0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources>(lua_State * L, bool (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources)"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources">);
    // XP2 declaration 0x27a3350
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::PlayerTypes">);
    // XP2 declaration 0x27a33d0
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Cache::Player::Diplomacy::* func)());
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Cache::Player::Diplomacy::*)()"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x27a3420
    // DWARF: static int32 BasicLuaMethod<GameCore::TechTypes, GameCore::PlayerTypes>(lua_State * L, GameCore::TechTypes (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TechTypes (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes)"> func, xp2::Specialization<"GameCore::TechTypes, GameCore::PlayerTypes">);
    // XP2 declaration 0x27a34a0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::TechTypes>(lua_State * L, int (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::TechTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::TechTypes)"> func, xp2::Specialization<"int, GameCore::PlayerTypes, GameCore::TechTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors">> {
protected:
    // XP2 declaration 0x27a4890
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Governors::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Governors::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27a48f0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Player::Governors::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Governors::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27a4970
    // DWARF: static int32 BasicLuaMethod<const int>(lua_State * L, const int (GameCore::Cache::Player::Governors::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"int (GameCore::Cache::Player::Governors::*)() const"> func, xp2::Specialization<"const int">);
    // XP2 declaration 0x27a49d0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Cache::Player::Governors::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Cache::Player::Governors::*)(bool)"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27a4a40
    // DWARF: static int32 BasicLuaMethod<GameCore::HashID>(lua_State * L, GameCore::HashID (GameCore::Cache::Player::Governors::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HashID (GameCore::Cache::Player::Governors::*)() const"> func, xp2::Specialization<"GameCore::HashID">);
    // XP2 declaration 0x27a4ac0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::HashID>(lua_State * L, bool (GameCore::Cache::Player::Governors::* func)(GameCore::HashID) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Governors::*)(GameCore::HashID) const"> func, xp2::Specialization<"bool, GameCore::HashID">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints">> {
protected:
    // XP2 declaration 0x27a4cf0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::GreatPersonClassTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::GreatPeoplePoints::* func)(GameCore::GreatPersonClassTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::GreatPersonClassTypes">);
    // XP2 declaration 0x280f660
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State * L, bool (GameCore::Cache::Player::GreatPeoplePoints::* func)(GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::GreatPeoplePoints::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"bool, GameCore::YieldTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">> {
protected:
    // XP2 declaration 0x27a55c0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Player::Influence::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Influence::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27a56f0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Influence::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
    // XP2 declaration 0x27a5770
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Influence::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Influence::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x27a57d0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Influence::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Influence::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27a5820
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Player::Influence::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Influence::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">);
    // XP2 declaration 0x27a5890
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Cache::Player::Influence::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Cache::Player::Influence::*)(bool)"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27a58f0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Player::Influence::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Player::Influence::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager">> {
protected:
    // XP2 declaration 0x27a6520
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Manager::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Manager::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27a65b0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Manager::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Manager::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion">> {
protected:
    // XP2 declaration 0x27a6bd0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x27a6c30
    // DWARF: static int32 BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"std::__1::basic_string<char>">);
    // XP2 declaration 0x27a6cb0
    // DWARF: static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::Cache::Player::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">);
    // XP2 declaration 0x27a6d00
    // DWARF: static int32 BasicLuaMethod<GameCore::BeliefTypes>(lua_State * L, GameCore::BeliefTypes (GameCore::Cache::Player::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BeliefTypes (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"GameCore::BeliefTypes">);
    // XP2 declaration 0x27a6d50
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Player::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27a6da0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Religion::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources">> {
protected:
    // XP2 declaration 0x27a7a40
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::ResourceTypes>(lua_State * L, bool (GameCore::Cache::Player::Resources::* func)(GameCore::ResourceTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Resources::*)(GameCore::ResourceTypes) const"> func, xp2::Specialization<"bool, GameCore::ResourceTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats">> {
protected:
    // XP2 declaration 0x27a7ed0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Stats::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Stats::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27a8000
    // DWARF: static int32 BasicLuaMethod<int, GameCore::ProjectTypes>(lua_State * L, int (GameCore::Cache::Player::Stats::* func)(GameCore::ProjectTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Stats::*)(GameCore::ProjectTypes) const"> func, xp2::Specialization<"int, GameCore::ProjectTypes">);
    // XP2 declaration 0x27a8090
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Stats::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Stats::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x27a80f0
    // DWARF: static int32 BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Stats::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Stats::*)() const"> func, xp2::Specialization<"std::__1::basic_string<char>">);
    // XP2 declaration 0x27a8170
    // DWARF: static int32 BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::Player::Stats::* func)(GameCore::BuildingTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Stats::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::BuildingTypes">);
    // XP2 declaration 0x28142c0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Stats::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Stats::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs">> {
protected:
    // XP2 declaration 0x27a8b80
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Techs::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Techs::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x27a8c00
    // DWARF: static int32 BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Techs::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Techs::*)() const"> func, xp2::Specialization<"std::__1::basic_string<char>">);
    // XP2 declaration 0x27a8c80
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Cache::Player::Techs::* func)(GameCore::TechTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"bool, GameCore::TechTypes">);
    // XP2 declaration 0x27a8d00
    // DWARF: static int32 BasicLuaMethod<GameCore::TechTypes>(lua_State * L, GameCore::TechTypes (GameCore::Cache::Player::Techs::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TechTypes (GameCore::Cache::Player::Techs::*)() const"> func, xp2::Specialization<"GameCore::TechTypes">);
    // XP2 declaration 0x27a8d60
    // DWARF: static int32 BasicLuaMethod<int, GameCore::TechTypes>(lua_State * L, int (GameCore::Cache::Player::Techs::* func)(GameCore::TechTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"int, GameCore::TechTypes">);
    // XP2 declaration 0x27a8dd0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::TechTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Techs::* func)(GameCore::TechTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::TechTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade">> {
protected:
    // XP2 declaration 0x27a9140
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Trade::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Trade::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27a9270
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::YieldTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Trade::* func)(GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Trade::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::YieldTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury">> {
protected:
    // XP2 declaration 0x27a97b0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Treasury::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Player::Treasury::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x27a9810
    // DWARF: static int32 BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Treasury::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Treasury::*)() const"> func, xp2::Specialization<"std::__1::basic_string<char>">);
    // XP2 declaration 0x27a9890
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Treasury::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Player::Treasury::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager">> {
protected:
    // XP2 declaration 0x27ab280
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes>(lua_State * L, bool (GameCore::Cache::Quests::Manager::* func)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager">> {
protected:
    // XP2 declaration 0x27ac8b0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes>(lua_State * L, bool (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes">);
    // XP2 declaration 0x27ac980
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes">);
    // XP2 declaration 0x27aca50
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes">);
    // XP2 declaration 0x27acb30
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes">);
    // XP2 declaration 0x27acc00
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Trade::Manager::*)(GameCore::PlayerTypes, int, GameCore::YieldTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::YieldTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">> {
protected:
    // XP2 declaration 0x27aef40
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27aefb0
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x27af000
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x27af050
    // DWARF: static int32 BasicLuaMethod<GameCore::UnitTypes>(lua_State * L, GameCore::UnitTypes (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::UnitTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::UnitTypes">);
    // XP2 declaration 0x27af0d0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27af270
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x27af3c0
    // DWARF: static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">);
    // XP2 declaration 0x27af430
    // DWARF: static int32 BasicLuaMethod<GameCore::HeroClassTypes>(lua_State * L, GameCore::HeroClassTypes (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HeroClassTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::HeroClassTypes">);
    // XP2 declaration 0x27af480
    // DWARF: static int32 BasicLuaMethod<const char *>(lua_State * L, const char *(GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"const char *">);
    // XP2 declaration 0x27af4e0
    // DWARF: static int32 BasicLuaMethod<GameCore::MilitaryFormationTypes>(lua_State * L, GameCore::MilitaryFormationTypes (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::MilitaryFormationTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::MilitaryFormationTypes">);
    // XP2 declaration 0x27af550
    // DWARF: static int32 BasicLuaMethod<GameCore::FormationClassTypes>(lua_State * L, GameCore::FormationClassTypes (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::FormationClassTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::FormationClassTypes">);
    // XP2 declaration 0x27af5f0
    // DWARF: static int32 BasicLuaMethod<GameCore::UnitOperationTypes>(lua_State * L, GameCore::UnitOperationTypes (GameCore::Cache::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::UnitOperationTypes (GameCore::Cache::Unit::Instance::*)() const"> func, xp2::Specialization<"GameCore::UnitOperationTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology">> {
protected:
    // XP2 declaration 0x27b0350
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Unit::Archaeology::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Unit::Archaeology::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27b03b0
    // DWARF: static int32 BasicLuaMethod<GameCore::GreatWorkListIndex>(lua_State * L, GameCore::GreatWorkListIndex (GameCore::Cache::Unit::Archaeology::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatWorkListIndex (GameCore::Cache::Unit::Archaeology::*)() const"> func, xp2::Specialization<"GameCore::GreatWorkListIndex">);
    // XP2 declaration 0x27b0410
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Cache::Unit::Archaeology::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Cache::Unit::Archaeology::*)() const"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x27b0470
    // DWARF: static int32 BasicLuaMethod<GameCore::BuildingTypes>(lua_State * L, GameCore::BuildingTypes (GameCore::Cache::Unit::Archaeology::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BuildingTypes (GameCore::Cache::Unit::Archaeology::*)() const"> func, xp2::Specialization<"GameCore::BuildingTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson">> {
protected:
    // XP2 declaration 0x27b10b0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Unit::GreatPerson::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x27b1100
    // DWARF: static int32 BasicLuaMethod<GameCore::GreatPersonIndividualTypes>(lua_State * L, GameCore::GreatPersonIndividualTypes (GameCore::Cache::Unit::GreatPerson::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatPersonIndividualTypes (GameCore::Cache::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"GameCore::GreatPersonIndividualTypes">);
    // XP2 declaration 0x27b1160
    // DWARF: static int32 BasicLuaMethod<GameCore::GreatPersonClassTypes>(lua_State * L, GameCore::GreatPersonClassTypes (GameCore::Cache::Unit::GreatPerson::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatPersonClassTypes (GameCore::Cache::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"GameCore::GreatPersonClassTypes">);
    // XP2 declaration 0x27b11c0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Unit::GreatPerson::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand">> {
protected:
    // XP2 declaration 0x27b4850
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Unit::RockBand::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Cache::Unit::RockBand::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x27b48a0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Unit::RockBand::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Cache::Unit::RockBand::*)() const"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic">> {
protected:
    // XP2 declaration 0x2c9f790
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, int>(lua_State * L, void (GameCore::AI::Diplomatic::* func)(GameCore::PlayerTypes, int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int)"> func, xp2::Specialization<"GameCore::PlayerTypes, int">);
    // XP2 declaration 0x2c9f810
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">);
    // XP2 declaration 0x2c9f880
    // DWARF: static int32 BasicLuaMethod<const char *, GameCore::PlayerTypes>(lua_State * L, const char *(GameCore::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"const char *, GameCore::PlayerTypes">);
    // XP2 declaration 0x2c9f8f0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::AI::Diplomatic::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::AI::Diplomatic::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2c9f940
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::AI::Diplomatic::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Diplomatic::*)(bool)"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IAiMilitary, GameCore::AI::Military">> {
protected:
    // XP2 declaration 0x2c9fc70
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS>(lua_State * L, bool (GameCore::AI::Military::* func)(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::AI::Military::*)(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS">);
    // XP2 declaration 0x2c9fe30
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State * L, void (GameCore::AI::Military::* func)(GameCore::PlayerTypes, bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(GameCore::PlayerTypes, bool)"> func, xp2::Specialization<"GameCore::PlayerTypes, bool">);
    // XP2 declaration 0x2c9fea0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::AI::Military::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(bool)"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2c9ff70
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::AI::Military::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::AI::Military::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2c9ffc0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, void (GameCore::AI::Military::* func)(GameCore::PlayerTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(GameCore::PlayerTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x2ca0020
    // DWARF: static int32 BasicLuaMethod<unsigned int, const char *, GameCore::PlayerTypes, int, int>(lua_State * L, unsigned int (GameCore::AI::Military::* func)(const char *, GameCore::PlayerTypes, int, int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::AI::Military::*)(const char *, GameCore::PlayerTypes, int, int)"> func, xp2::Specialization<"unsigned int, const char *, GameCore::PlayerTypes, int, int">);
    // XP2 declaration 0x2ca00e0
    // DWARF: static int32 BasicLuaMethod<unsigned int, const char *, GameCore::PlayerTypes>(lua_State * L, unsigned int (GameCore::AI::Military::* func)(const char *, GameCore::PlayerTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::AI::Military::*)(const char *, GameCore::PlayerTypes)"> func, xp2::Specialization<"unsigned int, const char *, GameCore::PlayerTypes">);
    // XP2 declaration 0x2ca0160
    // DWARF: static int32 BasicLuaMethod<unsigned int, int, int>(lua_State * L, void (GameCore::AI::Military::* func)(unsigned int, int, int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(unsigned int, int, int)"> func, xp2::Specialization<"unsigned int, int, int">);
    // XP2 declaration 0x2ca0200
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, void (GameCore::AI::Military::* func)(unsigned int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(unsigned int)"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x2ca0260
    // DWARF: static int32 BasicLuaMethod<unsigned int, unsigned int>(lua_State * L, void (GameCore::AI::Military::* func)(unsigned int, unsigned int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)(unsigned int, unsigned int)"> func, xp2::Specialization<"unsigned int, unsigned int">);
    // XP2 declaration 0x2ca02d0
    // DWARF: static int32 BasicLuaMethod(lua_State * L, void (GameCore::AI::Military::* func)());
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Military::*)()"> func);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IAiReligious, GameCore::AI::Religious">> {
protected:
    // XP2 declaration 0x2ca0380
    // DWARF: static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, void (GameCore::AI::Religious::* func)(GameCore::ReligionTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::AI::Religious::*)(GameCore::ReligionTypes)"> func, xp2::Specialization<"GameCore::ReligionTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager">> {
protected:
    // XP2 declaration 0x2ca0910
    // DWARF: static int32 BasicLuaMethod<int, GameCore::BarbarianTribeTypes, int>(lua_State * L, int (GameCore::Barbarian::Manager::* func)(GameCore::BarbarianTribeTypes, int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Barbarian::Manager::*)(GameCore::BarbarianTribeTypes, int)"> func, xp2::Specialization<"int, GameCore::BarbarianTribeTypes, int">);
    // XP2 declaration 0x2ca0aa0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::BarbarianNameTypes, int>(lua_State * L, int (GameCore::Barbarian::Manager::* func)(GameCore::BarbarianNameTypes, int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Barbarian::Manager::*)(GameCore::BarbarianNameTypes, int)"> func, xp2::Specialization<"int, GameCore::BarbarianNameTypes, int">);
    // XP2 declaration 0x2ca0b30
    // DWARF: static int32 BasicLuaMethod<bool, int, const char *, int, int, int>(lua_State * L, bool (GameCore::Barbarian::Manager::* func)(int, const char *, int, int, int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Barbarian::Manager::*)(int, const char *, int, int, int)"> func, xp2::Specialization<"bool, int, const char *, int, int, int">);
    // XP2 declaration 0x2ca0c00
    // DWARF: static int32 BasicLuaMethod<bool, int, const char *, GameCore::PlayerTypes, unsigned int>(lua_State * L, bool (GameCore::Barbarian::Manager::* func)(int, const char *, GameCore::PlayerTypes, unsigned int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Barbarian::Manager::*)(int, const char *, GameCore::PlayerTypes, unsigned int)"> func, xp2::Specialization<"bool, int, const char *, GameCore::PlayerTypes, unsigned int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::ICity, GameCore::City::Instance">> {
protected:
    // XP2 declaration 0x2ca2f60
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::City::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2ca2fb0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::City::Instance::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::City::Instance::*)(int)"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2ca3020
    // DWARF: static int32 BasicLuaMethod<const char *>(lua_State * L, void (GameCore::City::Instance::* func)(const char *));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::City::Instance::*)(const char *)"> func, xp2::Specialization<"const char *">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::ICityBuildings, GameCore::City::Buildings">> {
protected:
    // XP2 declaration 0x2ca4240
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State * L, bool (GameCore::City::Buildings::* func)(GameCore::BuildingTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"bool, GameCore::BuildingTypes">);
    // XP2 declaration 0x2ca42c0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::City::Buildings::* func)(GameCore::BuildingTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Buildings::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::BuildingTypes">);
    // XP2 declaration 0x2ca4330
    // DWARF: static int32 BasicLuaMethod<GameCore::BuildingTypes>(lua_State * L, void (GameCore::City::Buildings::* func)(GameCore::BuildingTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::City::Buildings::*)(GameCore::BuildingTypes)"> func, xp2::Specialization<"GameCore::BuildingTypes">);
    // XP2 declaration 0x2ca4390
    // DWARF: static int32 BasicLuaMethod<GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes>(lua_State * L, void (GameCore::City::Buildings::* func)(GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::City::Buildings::*)(GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes)"> func, xp2::Specialization<"GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::ICityCitizens, GameCore::City::Citizens">> {
protected:
    // XP2 declaration 0x2ca4550
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State * L, bool (GameCore::City::Citizens::* func)(GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::City::Citizens::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"bool, GameCore::YieldTypes">);
    // XP2 declaration 0x2ca46b0
    // DWARF: static int32 BasicLuaMethod<GameCore::YieldTypes, bool>(lua_State * L, void (GameCore::City::Citizens::* func)(GameCore::YieldTypes, bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::City::Citizens::*)(GameCore::YieldTypes, bool)"> func, xp2::Specialization<"GameCore::YieldTypes, bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::ICityDistricts, GameCore::City::Districts">> {
protected:
    // XP2 declaration 0x2ca5020
    // DWARF: static int32 BasicLuaMethod<int, GameCore::DistrictTypes>(lua_State * L, int (GameCore::City::Districts::* func)(GameCore::DistrictTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Districts::*)(GameCore::DistrictTypes) const"> func, xp2::Specialization<"int, GameCore::DistrictTypes">);
    // XP2 declaration 0x2ca50a0
    // DWARF: static int32 BasicLuaMethod<int, bool, bool, bool, bool, bool>(lua_State * L, int (GameCore::City::Districts::* func)(bool, bool, bool, bool, bool) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Districts::*)(bool, bool, bool, bool, bool) const"> func, xp2::Specialization<"int, bool, bool, bool, bool, bool">);
    // XP2 declaration 0x2ca5170
    // DWARF: static int32 BasicLuaMethod<int, GameCore::DistrictTypes, bool, bool>(lua_State * L, int (GameCore::City::Districts::* func)(GameCore::DistrictTypes, bool, bool) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Districts::*)(GameCore::DistrictTypes, bool, bool) const"> func, xp2::Specialization<"int, GameCore::DistrictTypes, bool, bool">);
    // XP2 declaration 0x2ca5210
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::DistrictTypes, bool, bool>(lua_State * L, bool (GameCore::City::Districts::* func)(GameCore::DistrictTypes, bool, bool) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::City::Districts::*)(GameCore::DistrictTypes, bool, bool) const"> func, xp2::Specialization<"bool, GameCore::DistrictTypes, bool, bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::ICityGrowth, GameCore::City::Growth">> {
protected:
    // XP2 declaration 0x2ca5600
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::City::Growth::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::City::Growth::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2ca5730
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::City::Growth::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::City::Growth::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x2ca5790
    // DWARF: static int32 BasicLuaMethod<GameCore::HappinessTypes>(lua_State * L, GameCore::HappinessTypes (GameCore::City::Growth::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HappinessTypes (GameCore::City::Growth::*)() const"> func, xp2::Specialization<"GameCore::HappinessTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::ICityReligion, GameCore::City::Religion">> {
protected:
    // XP2 declaration 0x2ca6450
    // DWARF: static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::City::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::City::Religion::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">);
    // XP2 declaration 0x2ca64a0
    // DWARF: static int32 BasicLuaMethod<GameCore::BeliefTypes>(lua_State * L, GameCore::BeliefTypes (GameCore::City::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BeliefTypes (GameCore::City::Religion::*)() const"> func, xp2::Specialization<"GameCore::BeliefTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance">> {
protected:
    // XP2 declaration 0x2ca9a30
    // DWARF: static int32 BasicLuaMethod<bool, unsigned int>(lua_State * L, bool (GameCore::Diplomacy::Deal::Instance::* func)(unsigned int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Diplomacy::Deal::Instance::*)(unsigned int)"> func, xp2::Specialization<"bool, unsigned int">);
    // XP2 declaration 0x2ca9ab0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Diplomacy::Deal::Instance::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Diplomacy::Deal::Instance::*)(int)"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2ca9b10
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, void (GameCore::Diplomacy::Deal::Instance::* func)(unsigned int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Diplomacy::Deal::Instance::*)(unsigned int)"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x2ca9b70
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Diplomacy::Deal::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Diplomacy::Deal::Instance::*)() const"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance">> {
protected:
    // XP2 declaration 0x2caad90
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Diplomacy::Deal::Item::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Diplomacy::Deal::Item::Instance::*)() const"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x2caade0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Diplomacy::Deal::Item::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Diplomacy::Deal::Item::Instance::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2caae30
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, void (GameCore::Diplomacy::Deal::Item::Instance::* func)(unsigned int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Diplomacy::Deal::Item::Instance::*)(unsigned int)"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x2caaea0
    // DWARF: static int32 BasicLuaMethod<GameCore::Diplomacy::Deal::Item::Types>(lua_State * L, GameCore::Diplomacy::Deal::Item::Types (GameCore::Diplomacy::Deal::Item::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::Diplomacy::Deal::Item::Types (GameCore::Diplomacy::Deal::Item::Instance::*)() const"> func, xp2::Specialization<"GameCore::Diplomacy::Deal::Item::Types">);
    // XP2 declaration 0x2caaf00
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Diplomacy::Deal::Item::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Diplomacy::Deal::Item::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2caaf50
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Diplomacy::Deal::Item::Instance::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Diplomacy::Deal::Item::Instance::*)(int)"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2caafb0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Diplomacy::Deal::Item::Instance::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Diplomacy::Deal::Item::Instance::*)(bool)"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IDistrict, GameCore::District::Instance">> {
protected:
    // XP2 declaration 0x2cac020
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::District::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cac070
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::District::Instance::*)() const"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x2cac0c0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::District::Instance::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2cac110
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::District::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x2cac160
    // DWARF: static int32 BasicLuaMethod<GameCore::DistrictTypes>(lua_State * L, GameCore::DistrictTypes (GameCore::District::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::DistrictTypes (GameCore::District::Instance::*)() const"> func, xp2::Specialization<"GameCore::DistrictTypes">);
    // XP2 declaration 0x2cac1b0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State * L, int (GameCore::District::Instance::* func)(GameCore::DefenseTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::District::Instance::*)(GameCore::DefenseTypes) const"> func, xp2::Specialization<"int, GameCore::DefenseTypes">);
    // XP2 declaration 0x2cac230
    // DWARF: static int32 BasicLuaMethod<GameCore::DefenseTypes, int>(lua_State * L, void (GameCore::District::Instance::* func)(GameCore::DefenseTypes, int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::District::Instance::*)(GameCore::DefenseTypes, int)"> func, xp2::Specialization<"GameCore::DefenseTypes, int">);
    // XP2 declaration 0x2cac2a0
    // DWARF: static int32 BasicLuaMethod<GameCore::DefenseTypes, int, GameCore::PlayerTypes>(lua_State * L, void (GameCore::District::Instance::* func)(GameCore::DefenseTypes, int, GameCore::PlayerTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::District::Instance::*)(GameCore::DefenseTypes, int, GameCore::PlayerTypes)"> func, xp2::Specialization<"GameCore::DefenseTypes, int, GameCore::PlayerTypes">);
    // XP2 declaration 0x2cac330
    // DWARF: static int32 BasicLuaMethod<int, GameCore::YieldTypes>(lua_State * L, int (GameCore::District::Instance::* func)(GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::District::Instance::*)(GameCore::YieldTypes) const"> func, xp2::Specialization<"int, GameCore::YieldTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance">> {
protected:
    // XP2 declaration 0x2cb2640
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::FreeCities::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::FreeCities::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cb26c0
    // DWARF: static int32 BasicLuaMethod<const int>(lua_State * L, const int (GameCore::FreeCities::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"int (GameCore::FreeCities::Instance::*)() const"> func, xp2::Specialization<"const int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IGame, GameCore::Game::Instance">> {
protected:
    // XP2 declaration 0x2cb5220
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Game::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Game::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cb5260
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Game::Instance::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::Instance::*)(int)"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cb52c0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Game::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Game::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x2cb5300
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Game::Instance::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Instance::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
    // XP2 declaration 0x2cb5360
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Game::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"unsigned int (GameCore::Game::Instance::*)() const"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x2cb53b0
    // DWARF: static int32 BasicLuaMethod<unsigned int>(lua_State * L, void (GameCore::Game::Instance::* func)(unsigned int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::Instance::*)(unsigned int)"> func, xp2::Specialization<"unsigned int">);
    // XP2 declaration 0x2cb5420
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Game::Instance::* func)(GameCore::PlayerTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Instance::*)(GameCore::PlayerTypes)"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
    // XP2 declaration 0x2cb5480
    // DWARF: static int32 BasicLuaMethod<const char *>(lua_State * L, const char *(GameCore::Game::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Game::Instance::*)() const"> func, xp2::Specialization<"const char *">);
    // XP2 declaration 0x2cb54c0
    // DWARF: static int32 BasicLuaMethod<GameCore::TurnSegmentTypes>(lua_State * L, GameCore::TurnSegmentTypes (GameCore::Game::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TurnSegmentTypes (GameCore::Game::Instance::*)() const"> func, xp2::Specialization<"GameCore::TurnSegmentTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations">> {
protected:
    // XP2 declaration 0x2cb79c0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Game::DiplomaticRelations::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::DiplomaticRelations::*)(bool)"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IGameEras, GameCore::Game::Eras">> {
protected:
    // XP2 declaration 0x2cbd210
    // DWARF: static int32 BasicLuaMethod<GameCore::EraTypes>(lua_State * L, GameCore::EraTypes (GameCore::Game::Eras::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::EraTypes (GameCore::Game::Eras::*)() const"> func, xp2::Specialization<"GameCore::EraTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager">> {
protected:
    // XP2 declaration 0x2ceb0c0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Game::Fallout::Manager::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Game::Fallout::Manager::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople">> {
protected:
    // XP2 declaration 0x2cbd9f0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::GreatPersonClassTypes>(lua_State * L, bool (GameCore::Game::GreatPeople::* func)(GameCore::GreatPersonClassTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::GreatPeople::*)(GameCore::GreatPersonClassTypes) const"> func, xp2::Specialization<"bool, GameCore::GreatPersonClassTypes">);
    // XP2 declaration 0x2cbda70
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State * L, int (GameCore::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes">);
    // XP2 declaration 0x2cbdaf0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State * L, bool (GameCore::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes">);
    // XP2 declaration 0x2cbdb70
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State * L, int (GameCore::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes">);
    // XP2 declaration 0x2cbdc10
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State * L, bool (GameCore::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::GreatPeople::*)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">> {
protected:
    // XP2 declaration 0x2cbf360
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::ReligionTypes>(lua_State * L, bool (GameCore::Game::Religion::* func)(GameCore::ReligionTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Religion::*)(GameCore::ReligionTypes) const"> func, xp2::Specialization<"bool, GameCore::ReligionTypes">);
    // XP2 declaration 0x2cbf3e0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::ReligionTypes, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Game::Religion::* func)(GameCore::ReligionTypes, GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Religion::*)(GameCore::ReligionTypes, GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::ReligionTypes, GameCore::PlayerTypes">);
    // XP2 declaration 0x2cbf460
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State * L, bool (GameCore::Game::Religion::* func)(GameCore::BeliefTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes) const"> func, xp2::Specialization<"bool, GameCore::BeliefTypes">);
    // XP2 declaration 0x2cbf4d0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State * L, bool (GameCore::Game::Religion::* func)(GameCore::BeliefTypes, GameCore::ReligionTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Game::Religion::*)(GameCore::BeliefTypes, GameCore::ReligionTypes) const"> func, xp2::Specialization<"bool, GameCore::BeliefTypes, GameCore::ReligionTypes">);
    // XP2 declaration 0x2cbf550
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::BeliefTypes>(lua_State * L, void (GameCore::Game::Religion::* func)(GameCore::PlayerTypes, GameCore::BeliefTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::Religion::*)(GameCore::PlayerTypes, GameCore::BeliefTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::BeliefTypes">);
    // XP2 declaration 0x2cbf5c0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::ReligionTypes, const char *>(lua_State * L, void (GameCore::Game::Religion::* func)(GameCore::PlayerTypes, GameCore::ReligionTypes, const char *));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::Religion::*)(GameCore::PlayerTypes, GameCore::ReligionTypes, const char *)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::ReligionTypes, const char *">);
    // XP2 declaration 0x2cbf650
    // DWARF: static int32 BasicLuaMethod<GameCore::ReligionTypes, GameCore::BuildingTypes>(lua_State * L, void (GameCore::Game::Religion::* func)(GameCore::ReligionTypes, GameCore::BuildingTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Game::Religion::*)(GameCore::ReligionTypes, GameCore::BuildingTypes)"> func, xp2::Specialization<"GameCore::ReligionTypes, GameCore::BuildingTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance">> {
protected:
    // XP2 declaration 0x2cc98c0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, unsigned int>(lua_State * L, void (GameCore::Map::Plot::Instance::* func)(GameCore::PlayerTypes, unsigned int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Map::Plot::Instance::*)(GameCore::PlayerTypes, unsigned int)"> func, xp2::Specialization<"GameCore::PlayerTypes, unsigned int">);
    // XP2 declaration 0x2cc9c60
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Map::Plot::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cc9cb0
    // DWARF: static int32 BasicLuaMethod<bool, int, int>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(int, int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Map::Plot::Instance::*)(int, int) const"> func, xp2::Specialization<"bool, int, int">);
    // XP2 declaration 0x2cc9d60
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Map::Plot::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x2cc9db0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2cc9ec0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::DirectionTypes>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(GameCore::DirectionTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Map::Plot::Instance::*)(GameCore::DirectionTypes) const"> func, xp2::Specialization<"bool, GameCore::DirectionTypes">);
    // XP2 declaration 0x2cc9f40
    // DWARF: static int32 BasicLuaMethod<GameCore::FlowDirectionTypes>(lua_State * L, GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"GameCore::FlowDirectionTypes">);
    // XP2 declaration 0x2cc9fa0
    // DWARF: static int32 BasicLuaMethod<bool, int>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Map::Plot::Instance::*)(int) const"> func, xp2::Specialization<"bool, int">);
    // XP2 declaration 0x2cca010
    // DWARF: static int32 BasicLuaMethod<GameCore::RouteTypes>(lua_State * L, GameCore::RouteTypes (GameCore::Map::Plot::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::RouteTypes (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"GameCore::RouteTypes">);
    // XP2 declaration 0x2cca070
    // DWARF: static int32 BasicLuaMethod<GameCore::ImprovementTypes>(lua_State * L, GameCore::ImprovementTypes (GameCore::Map::Plot::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ImprovementTypes (GameCore::Map::Plot::Instance::*)() const"> func, xp2::Specialization<"GameCore::ImprovementTypes">);
    // XP2 declaration 0x2cca0d0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, bool>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(GameCore::PlayerTypes, bool) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Map::Plot::Instance::*)(GameCore::PlayerTypes, bool) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance">> {
protected:
    // XP2 declaration 0x2cd0370
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Reporting::Notification::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2cd03c0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Reporting::Notification::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cd0430
    // DWARF: static int32 BasicLuaMethod<GameCore::EndTurnBlockingTypes>(lua_State * L, GameCore::EndTurnBlockingTypes (GameCore::Reporting::Notification::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::EndTurnBlockingTypes (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"GameCore::EndTurnBlockingTypes">);
    // XP2 declaration 0x2cd04a0
    // DWARF: static int32 BasicLuaMethod<GameCore::Notifications::Group::Types>(lua_State * L, GameCore::Notifications::Group::Types (GameCore::Reporting::Notification::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::Notifications::Group::Types (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"GameCore::Notifications::Group::Types">);
    // XP2 declaration 0x2cd0510
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Reporting::Notification::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x2cd0570
    // DWARF: static int32 BasicLuaMethod<GameCore::Notifications::Severity::Types>(lua_State * L, GameCore::Notifications::Severity::Types (GameCore::Reporting::Notification::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::Notifications::Severity::Types (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"GameCore::Notifications::Severity::Types">);
    // XP2 declaration 0x2cd05e0
    // DWARF: static int32 BasicLuaMethod<GameCore::Notifications::Types>(lua_State * L, GameCore::Notifications::Types (GameCore::Reporting::Notification::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::Notifications::Types (GameCore::Reporting::Notification::Instance::*)() const"> func, xp2::Specialization<"GameCore::Notifications::Types">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance">> {
protected:
    // XP2 declaration 0x2cd72b0
    // DWARF: static int32 BasicLuaMethod<GameCore::CivilizationTypes>(lua_State * L, GameCore::CivilizationTypes (GameCore::Configuration::Player::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::CivilizationTypes (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::CivilizationTypes">);
    // XP2 declaration 0x2cd7310
    // DWARF: static int32 BasicLuaMethod<const char *, bool>(lua_State * L, const char *(GameCore::Configuration::Player::Instance::* func)(bool) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Configuration::Player::Instance::*)(bool) const"> func, xp2::Specialization<"const char *, bool">);
    // XP2 declaration 0x2cd7390
    // DWARF: static int32 BasicLuaMethod<const char *>(lua_State * L, const char *(GameCore::Configuration::Player::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"char *(GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"const char *">);
    // XP2 declaration 0x2cd73e0
    // DWARF: static int32 BasicLuaMethod<GameCore::CivilizationLevelTypes>(lua_State * L, GameCore::CivilizationLevelTypes (GameCore::Configuration::Player::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::CivilizationLevelTypes (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::CivilizationLevelTypes">);
    // XP2 declaration 0x2cd7440
    // DWARF: static int32 BasicLuaMethod<GameCore::LeaderTypes>(lua_State * L, GameCore::LeaderTypes (GameCore::Configuration::Player::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::LeaderTypes (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::LeaderTypes">);
    // XP2 declaration 0x2cd74a0
    // DWARF: static int32 BasicLuaMethod<GameCore::HandicapTypes>(lua_State * L, GameCore::HandicapTypes (GameCore::Configuration::Player::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::HandicapTypes (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::HandicapTypes">);
    // XP2 declaration 0x2cd7500
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerColorTypes>(lua_State * L, GameCore::PlayerColorTypes (GameCore::Configuration::Player::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerColorTypes (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::PlayerColorTypes">);
    // XP2 declaration 0x2cd7560
    // DWARF: static int32 BasicLuaMethod<GameCore::SlotStatus>(lua_State * L, GameCore::SlotStatus (GameCore::Configuration::Player::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::SlotStatus (GameCore::Configuration::Player::Instance::*)() const"> func, xp2::Specialization<"GameCore::SlotStatus">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">> {
protected:
    // XP2 declaration 0x2cd7f20
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Culture::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x2cd7f80
    // DWARF: static int32 BasicLuaMethod<bool, FixedPointT<8> >(lua_State * L, bool (GameCore::Player::Culture::* func)(FixedPointT<8>));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(FixedPointT<8>)"> func, xp2::Specialization<"bool, FixedPointT<8>">);
    // XP2 declaration 0x2cd8030
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::CivicTypes, FixedPointT<8> >(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::CivicTypes, FixedPointT<8>));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::CivicTypes, FixedPointT<8>)"> func, xp2::Specialization<"bool, GameCore::CivicTypes, FixedPointT<8>">);
    // XP2 declaration 0x2cd80c0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::CivicTypes>(lua_State * L, int (GameCore::Player::Culture::* func)(GameCore::CivicTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Culture::*)(GameCore::CivicTypes) const"> func, xp2::Specialization<"int, GameCore::CivicTypes">);
    // XP2 declaration 0x2cd8130
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::CivicTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::CivicTypes) const"> func, xp2::Specialization<"bool, GameCore::CivicTypes">);
    // XP2 declaration 0x2cd81a0
    // DWARF: static int32 BasicLuaMethod<GameCore::CivicTypes, GameCore::BoostSource>(lua_State * L, void (GameCore::Player::Culture::* func)(GameCore::CivicTypes, GameCore::BoostSource));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(GameCore::CivicTypes, GameCore::BoostSource)"> func, xp2::Specialization<"GameCore::CivicTypes, GameCore::BoostSource">);
    // XP2 declaration 0x2cd8220
    // DWARF: static int32 BasicLuaMethod<GameCore::CivicTypes>(lua_State * L, void (GameCore::Player::Culture::* func)(GameCore::CivicTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(GameCore::CivicTypes)"> func, xp2::Specialization<"GameCore::CivicTypes">);
    // XP2 declaration 0x2cd8280
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PolicyTypes>(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::PolicyTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::PolicyTypes) const"> func, xp2::Specialization<"bool, GameCore::PolicyTypes">);
    // XP2 declaration 0x2cd8300
    // DWARF: static int32 BasicLuaMethod<GameCore::PolicyTypes, int>(lua_State * L, GameCore::PolicyTypes (GameCore::Player::Culture::* func)(int) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PolicyTypes (GameCore::Player::Culture::*)(int) const"> func, xp2::Specialization<"GameCore::PolicyTypes, int">);
    // XP2 declaration 0x2cd8380
    // DWARF: static int32 BasicLuaMethod<bool, int>(lua_State * L, bool (GameCore::Player::Culture::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(int)"> func, xp2::Specialization<"bool, int">);
    // XP2 declaration 0x2cd83f0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::GovernmentTypes>(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::GovernmentTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::GovernmentTypes) const"> func, xp2::Specialization<"bool, GameCore::GovernmentTypes">);
    // XP2 declaration 0x2cd8460
    // DWARF: static int32 BasicLuaMethod<int, GameCore::GovernmentTypes>(lua_State * L, int (GameCore::Player::Culture::* func)(GameCore::GovernmentTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Culture::*)(GameCore::GovernmentTypes) const"> func, xp2::Specialization<"int, GameCore::GovernmentTypes">);
    // XP2 declaration 0x2cd84d0
    // DWARF: static int32 BasicLuaMethod<GameCore::CivicTypes, bool>(lua_State * L, void (GameCore::Player::Culture::* func)(GameCore::CivicTypes, bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(GameCore::CivicTypes, bool)"> func, xp2::Specialization<"GameCore::CivicTypes, bool">);
    // XP2 declaration 0x2cd8540
    // DWARF: static int32 BasicLuaMethod<GameCore::GovernmentTypes>(lua_State * L, void (GameCore::Player::Culture::* func)(GameCore::GovernmentTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(GameCore::GovernmentTypes)"> func, xp2::Specialization<"GameCore::GovernmentTypes">);
    // XP2 declaration 0x2cd85a0
    // DWARF: static int32 BasicLuaMethod<GameCore::PolicyTypes>(lua_State * L, void (GameCore::Player::Culture::* func)(GameCore::PolicyTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(GameCore::PolicyTypes)"> func, xp2::Specialization<"GameCore::PolicyTypes">);
    // XP2 declaration 0x2cd8600
    // DWARF: static int32 BasicLuaMethod<GameCore::CivicTypes>(lua_State * L, GameCore::CivicTypes (GameCore::Player::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::CivicTypes (GameCore::Player::Culture::*)() const"> func, xp2::Specialization<"GameCore::CivicTypes">);
    // XP2 declaration 0x2cd8650
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Culture::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cd86a0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::GovernmentTypes>(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::GovernmentTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::GovernmentTypes)"> func, xp2::Specialization<"bool, GameCore::GovernmentTypes">);
    // XP2 declaration 0x2cd8710
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Player::Culture::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2cd8760
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Player::Culture::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)(bool)"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2cd87c0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Culture::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
    // XP2 declaration 0x2cd8830
    // DWARF: static int32 BasicLuaMethod(lua_State * L, void (GameCore::Player::Culture::* func)());
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Culture::*)()"> func);
    // XP2 declaration 0x2ceabb0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Player::Culture::* func)(GameCore::BuildingTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Culture::*)(GameCore::BuildingTypes) const"> func, xp2::Specialization<"int, GameCore::BuildingTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">> {
protected:
    // XP2 declaration 0x2cd9210
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes">);
    // XP2 declaration 0x2cd9290
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Player::Diplomacy::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Diplomacy::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2cd92e0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool">);
    // XP2 declaration 0x2cd93a0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, bool)"> func, xp2::Specialization<"GameCore::PlayerTypes, bool">);
    // XP2 declaration 0x2cd9410
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">);
    // XP2 declaration 0x2cd9480
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::AllianceTypes>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::AllianceTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::AllianceTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::AllianceTypes">);
    // XP2 declaration 0x2cd9500
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x2cd9560
    // DWARF: static int32 BasicLuaMethod<GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes>(lua_State * L, GameCore::DiplomaticVisibilityTypes (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::DiplomaticVisibilityTypes (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes">);
    // XP2 declaration 0x2cd95d0
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes)"> func, xp2::Specialization<"GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes">);
    // XP2 declaration 0x2cd9650
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources>(lua_State * L, bool (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources">);
    // XP2 declaration 0x2cd96d0
    // DWARF: static int32 BasicLuaMethod(lua_State * L, void (GameCore::Player::Diplomacy::* func)());
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)()"> func);
    // XP2 declaration 0x2cd9710
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes, unsigned int, bool>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, unsigned int, bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Diplomacy::*)(GameCore::PlayerTypes, unsigned int, bool)"> func, xp2::Specialization<"GameCore::PlayerTypes, unsigned int, bool">);
    // XP2 declaration 0x2ceb9a0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Diplomacy::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Diplomacy::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerEras, GameCore::Player::Eras">> {
protected:
    // XP2 declaration 0x2cd9d40
    // DWARF: static int32 BasicLuaMethod<GameCore::EraTypes>(lua_State * L, GameCore::EraTypes (GameCore::Player::Eras::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::EraTypes (GameCore::Player::Eras::*)() const"> func, xp2::Specialization<"GameCore::EraTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors">> {
protected:
    // XP2 declaration 0x2cd9f20
    // DWARF: static int32 BasicLuaMethod<const int>(lua_State * L, const int (GameCore::Player::Governors::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, const xp2::Type<"int (GameCore::Player::Governors::*)() const"> func, xp2::Specialization<"const int">);
    // XP2 declaration 0x2cda060
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Player::Governors::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Governors::*)(int)"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints">> {
protected:
    // XP2 declaration 0x2cda3a0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::GreatPersonClassTypes>(lua_State * L, FixedPointT<8> (GameCore::Player::GreatPeoplePoints::* func)(GameCore::GreatPersonClassTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::GreatPersonClassTypes">);
    // XP2 declaration 0x2cda430
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::GreatPersonClassTypes>(lua_State * L, FixedPointT<8> (GameCore::Player::GreatPeoplePoints::* func)(GameCore::GreatPersonClassTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::GreatPeoplePoints::*)(GameCore::GreatPersonClassTypes)"> func, xp2::Specialization<"FixedPointT<8>, GameCore::GreatPersonClassTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence">> {
protected:
    // XP2 declaration 0x2cda8c0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Player::Influence::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Influence::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2cda910
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Influence::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Influence::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x2cda970
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Influence::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Influence::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cda9c0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Player::Influence::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Influence::*)(int)"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cdaa30
    // DWARF: static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Player::Influence::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::PlayerTypes (GameCore::Player::Influence::*)() const"> func, xp2::Specialization<"GameCore::PlayerTypes">);
    // XP2 declaration 0x2cdaa80
    // DWARF: static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Player::Influence::* func)(GameCore::PlayerTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Influence::*)(GameCore::PlayerTypes) const"> func, xp2::Specialization<"int, GameCore::PlayerTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerManager, GameCore::Player::Manager">> {
protected:
    // XP2 declaration 0x2cdbbb0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Manager::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Manager::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerReligion, GameCore::Player::Religion">> {
protected:
    // XP2 declaration 0x2cdc0a0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Religion::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x2cdc100
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, void (GameCore::Player::Religion::* func)(FixedPointT<8>));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Religion::*)(FixedPointT<8>)"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x2cdc180
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Player::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Religion::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2cdc1d0
    // DWARF: static int32 BasicLuaMethod<GameCore::BeliefTypes>(lua_State * L, GameCore::BeliefTypes (GameCore::Player::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::BeliefTypes (GameCore::Player::Religion::*)() const"> func, xp2::Specialization<"GameCore::BeliefTypes">);
    // XP2 declaration 0x2cdc220
    // DWARF: static int32 BasicLuaMethod<bool, bool>(lua_State * L, bool (GameCore::Player::Religion::* func)(bool) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Religion::*)(bool) const"> func, xp2::Specialization<"bool, bool">);
    // XP2 declaration 0x2cdc290
    // DWARF: static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::Player::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::Player::Religion::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerStats, GameCore::Player::Stats">> {
protected:
    // XP2 declaration 0x2cdcb00
    // DWARF: static int32 BasicLuaMethod<int, GameCore::ReligionTypes>(lua_State * L, int (GameCore::Player::Stats::* func)(GameCore::ReligionTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Stats::*)(GameCore::ReligionTypes) const"> func, xp2::Specialization<"int, GameCore::ReligionTypes">);
    // XP2 declaration 0x2cdcb80
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Stats::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Stats::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cdcbd0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Player::Stats::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Stats::*)(int)"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2cebbf0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, void (GameCore::Player::Stats::* func)(FixedPointT<8>));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Stats::*)(FixedPointT<8>)"> func, xp2::Specialization<"FixedPointT<8>">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTechs, GameCore::Player::Techs">> {
protected:
    // XP2 declaration 0x2cdd410
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Techs::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Techs::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x2cdd470
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Player::Techs::* func)(GameCore::TechTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Techs::*)(GameCore::TechTypes)"> func, xp2::Specialization<"bool, GameCore::TechTypes">);
    // XP2 declaration 0x2cdd4f0
    // DWARF: static int32 BasicLuaMethod<GameCore::TechTypes>(lua_State * L, GameCore::TechTypes (GameCore::Player::Techs::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::TechTypes (GameCore::Player::Techs::*)() const"> func, xp2::Specialization<"GameCore::TechTypes">);
    // XP2 declaration 0x2cdd540
    // DWARF: static int32 BasicLuaMethod<int, GameCore::TechTypes>(lua_State * L, int (GameCore::Player::Techs::* func)(GameCore::TechTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"int, GameCore::TechTypes">);
    // XP2 declaration 0x2cdd5b0
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8>, GameCore::TechTypes>(lua_State * L, FixedPointT<8> (GameCore::Player::Techs::* func)(GameCore::TechTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"FixedPointT<8>, GameCore::TechTypes">);
    // XP2 declaration 0x2cdd630
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Player::Techs::* func)(GameCore::TechTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Techs::*)(GameCore::TechTypes) const"> func, xp2::Specialization<"bool, GameCore::TechTypes">);
    // XP2 declaration 0x2cdd6a0
    // DWARF: static int32 BasicLuaMethod<GameCore::TechTypes, bool>(lua_State * L, void (GameCore::Player::Techs::* func)(GameCore::TechTypes, bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Techs::*)(GameCore::TechTypes, bool)"> func, xp2::Specialization<"GameCore::TechTypes, bool">);
    // XP2 declaration 0x2cdd710
    // DWARF: static int32 BasicLuaMethod<GameCore::TechTypes, GameCore::BoostSource>(lua_State * L, void (GameCore::Player::Techs::* func)(GameCore::TechTypes, GameCore::BoostSource));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Techs::*)(GameCore::TechTypes, GameCore::BoostSource)"> func, xp2::Specialization<"GameCore::TechTypes, GameCore::BoostSource">);
    // XP2 declaration 0x2cdd780
    // DWARF: static int32 BasicLuaMethod<GameCore::TechTypes>(lua_State * L, void (GameCore::Player::Techs::* func)(GameCore::TechTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Techs::*)(GameCore::TechTypes)"> func, xp2::Specialization<"GameCore::TechTypes">);
    // XP2 declaration 0x2cdd7e0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::TechTypes, FixedPointT<8> >(lua_State * L, bool (GameCore::Player::Techs::* func)(GameCore::TechTypes, FixedPointT<8>));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Techs::*)(GameCore::TechTypes, FixedPointT<8>)"> func, xp2::Specialization<"bool, GameCore::TechTypes, FixedPointT<8>">);
    // XP2 declaration 0x2cdd870
    // DWARF: static int32 BasicLuaMethod<bool, FixedPointT<8> >(lua_State * L, bool (GameCore::Player::Techs::* func)(FixedPointT<8>));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Techs::*)(FixedPointT<8>)"> func, xp2::Specialization<"bool, FixedPointT<8>">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTrade, GameCore::Player::Trade">> {
protected:
    // XP2 declaration 0x2cdda20
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Trade::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Trade::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury">> {
protected:
    // XP2 declaration 0x2cddf20
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Treasury::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"FixedPointT<8> (GameCore::Player::Treasury::*)() const"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x2cddf80
    // DWARF: static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, void (GameCore::Player::Treasury::* func)(FixedPointT<8>));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Treasury::*)(FixedPointT<8>)"> func, xp2::Specialization<"FixedPointT<8>">);
    // XP2 declaration 0x2cde000
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Treasury::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Treasury::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerUnits, GameCore::Player::Units">> {
protected:
    // XP2 declaration 0x2cde5d0
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::UnitTypes>(lua_State * L, bool (GameCore::Player::Units::* func)(GameCore::UnitTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Player::Units::*)(GameCore::UnitTypes) const"> func, xp2::Specialization<"bool, GameCore::UnitTypes">);
    // XP2 declaration 0x2cde650
    // DWARF: static int32 BasicLuaMethod<GameCore::UnitTypes, bool>(lua_State * L, void (GameCore::Player::Units::* func)(GameCore::UnitTypes, bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Units::*)(GameCore::UnitTypes, bool)"> func, xp2::Specialization<"GameCore::UnitTypes, bool">);
    // XP2 declaration 0x2cde6c0
    // DWARF: static int32 BasicLuaMethod<int, GameCore::UnitTypes>(lua_State * L, int (GameCore::Player::Units::* func)(GameCore::UnitTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Player::Units::*)(GameCore::UnitTypes)"> func, xp2::Specialization<"int, GameCore::UnitTypes">);
    // XP2 declaration 0x2cde730
    // DWARF: static int32 BasicLuaMethod(lua_State * L, void (GameCore::Player::Units::* func)());
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Player::Units::*)()"> func);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IQuestsManager, GameCore::Quests::Manager">> {
protected:
    // XP2 declaration 0x2cdf670
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes>(lua_State * L, bool (GameCore::Quests::Manager::* func)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Quests::Manager::*)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const"> func, xp2::Specialization<"bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IUnit, GameCore::Unit::Instance">> {
protected:
    // XP2 declaration 0x2ce3890
    // DWARF: static int32 BasicLuaMethod<bool, FixedPointT<8> >(lua_State * L, bool (GameCore::Unit::Instance::* func)(FixedPointT<8>));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::Instance::*)(FixedPointT<8>)"> func, xp2::Specialization<"bool, FixedPointT<8>">);
    // XP2 declaration 0x2ce3920
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Unit::Instance::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Instance::*)(int)"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2ce3980
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Unit::Instance::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::Instance::*)() const"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IUnitExperience, GameCore::Unit::Experience">> {
protected:
    // XP2 declaration 0x2ce4400
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Unit::Experience::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Unit::Experience::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2ce4450
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Unit::Experience::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Experience::*)(int)"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2ce44c0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Unit::Experience::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Experience::*)(bool)"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2ce4530
    // DWARF: static int32 BasicLuaMethod<bool, GameCore::UnitPromotionTypes>(lua_State * L, bool (GameCore::Unit::Experience::* func)(GameCore::UnitPromotionTypes) const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::Experience::*)(GameCore::UnitPromotionTypes) const"> func, xp2::Specialization<"bool, GameCore::UnitPromotionTypes">);
    // XP2 declaration 0x2ce45b0
    // DWARF: static int32 BasicLuaMethod<GameCore::UnitPromotionTypes>(lua_State * L, void (GameCore::Unit::Experience::* func)(GameCore::UnitPromotionTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Experience::*)(GameCore::UnitPromotionTypes)"> func, xp2::Specialization<"GameCore::UnitPromotionTypes">);
    // XP2 declaration 0x2ce4610
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Unit::Experience::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::Experience::*)() const"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson">> {
protected:
    // XP2 declaration 0x2ce48c0
    // DWARF: static int32 BasicLuaMethod<GameCore::GreatPersonIndividualTypes>(lua_State * L, GameCore::GreatPersonIndividualTypes (GameCore::Unit::GreatPerson::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatPersonIndividualTypes (GameCore::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"GameCore::GreatPersonIndividualTypes">);
    // XP2 declaration 0x2ce4910
    // DWARF: static int32 BasicLuaMethod<GameCore::GreatPersonClassTypes>(lua_State * L, GameCore::GreatPersonClassTypes (GameCore::Unit::GreatPerson::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::GreatPersonClassTypes (GameCore::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"GameCore::GreatPersonClassTypes">);
    // XP2 declaration 0x2ce4960
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Unit::GreatPerson::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Unit::GreatPerson::*)() const"> func, xp2::Specialization<"int">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IUnitReligion, GameCore::Unit::Religion">> {
protected:
    // XP2 declaration 0x2ce61e0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Unit::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Unit::Religion::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2ce6230
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Unit::Religion::* func)(int));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Religion::*)(int)"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2ce62b0
    // DWARF: static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::Unit::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::ReligionTypes (GameCore::Unit::Religion::*)() const"> func, xp2::Specialization<"GameCore::ReligionTypes">);
    // XP2 declaration 0x2ce6300
    // DWARF: static int32 BasicLuaMethod<GameCore::YieldTypes>(lua_State * L, GameCore::YieldTypes (GameCore::Unit::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::YieldTypes (GameCore::Unit::Religion::*)() const"> func, xp2::Specialization<"GameCore::YieldTypes">);
    // XP2 declaration 0x2ce6370
    // DWARF: static int32 BasicLuaMethod<GameCore::YieldTypes>(lua_State * L, void (GameCore::Unit::Religion::* func)(GameCore::YieldTypes));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Religion::*)(GameCore::YieldTypes)"> func, xp2::Specialization<"GameCore::YieldTypes">);
    // XP2 declaration 0x2ce6410
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Unit::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::Religion::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2ce6470
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Unit::Religion::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Religion::*)(bool)"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2ce64d0
    // DWARF: static int32 BasicLuaMethod<GameCore::RelicSource>(lua_State * L, GameCore::RelicSource (GameCore::Unit::Religion::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"GameCore::RelicSource (GameCore::Unit::Religion::*)() const"> func, xp2::Specialization<"GameCore::RelicSource">);
    // XP2 declaration 0x2ce6530
    // DWARF: static int32 BasicLuaMethod<GameCore::RelicSource>(lua_State * L, void (GameCore::Unit::Religion::* func)(GameCore::RelicSource));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::Unit::Religion::*)(GameCore::RelicSource)"> func, xp2::Specialization<"GameCore::RelicSource">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand">> {
protected:
    // XP2 declaration 0x2ce66c0
    // DWARF: static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Unit::RockBand::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"int (GameCore::Unit::RockBand::*)() const"> func, xp2::Specialization<"int">);
    // XP2 declaration 0x2ce6800
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Unit::RockBand::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::Unit::RockBand::*)() const"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager">> {
protected:
    // XP2 declaration 0x2d42110
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::WorldBuilder::Manager::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::WorldBuilder::Manager::*)() const"> func, xp2::Specialization<"bool">);
    // XP2 declaration 0x2d42150
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::WorldBuilder::Manager::* func)(bool));
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"void (GameCore::WorldBuilder::Manager::*)(bool)"> func, xp2::Specialization<"bool">);
};

template<> class MethodWrapper<xp2::Type<"GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager">> {
protected:
    // XP2 declaration 0x2d421c0
    // DWARF: static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::WorldBuilder::Manager::* func)() const);
    static int32_t BasicLuaMethod(xp2::Type<"lua_State"> * L, xp2::Type<"bool (GameCore::WorldBuilder::Manager::*)() const"> func, xp2::Specialization<"bool">);
};

} // namespace xp2::GameCore::Lua
