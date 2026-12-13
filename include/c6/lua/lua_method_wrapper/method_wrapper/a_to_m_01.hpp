#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IAiCityBuild */
    /* template argument InstanceType = GameCore::Cache::AI::CityBuild */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::AI::CityBuild::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::AI::CityBuild::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IAiDiplomacy */
    /* template argument InstanceType = GameCore::Cache::AI::Diplomatic */
protected:
    // XP2 declaration 0x276e4e0
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x276e650
    static int32 BasicLuaMethod<GameCore::AI::DiplomaticThreat, GameCore::PlayerTypes>(lua_State * L, GameCore::AI::DiplomaticThreat (GameCore::Cache::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x276e6d0
    static int32 BasicLuaMethod<GameCore::AI::DiplomaticTrust, GameCore::PlayerTypes>(lua_State * L, GameCore::AI::DiplomaticTrust (GameCore::Cache::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x276e750
    static int32 BasicLuaMethod<const char *, GameCore::PlayerTypes>(lua_State * L, const char *(GameCore::Cache::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::AI::Diplomatic::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::AI::Diplomatic::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IAiGrandStrategic */
    /* template argument InstanceType = GameCore::Cache::AI::GrandStrategic */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::AI::GrandStrategic::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::AI::GrandStrategic::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IBarbarians */
    /* template argument InstanceType = GameCore::Cache::Barbarian::Manager */
protected:
    // XP2 declaration 0x276fab0
    static int32 BasicLuaMethod<GameCore::BarbarianTribeTypes, int>(lua_State * L, GameCore::BarbarianTribeTypes (GameCore::Cache::Barbarian::Manager::* func)(int) const);
    // XP2 declaration 0x276fb30
    static int32 BasicLuaMethod<GameCore::BarbarianNameTypes, int>(lua_State * L, GameCore::BarbarianNameTypes (GameCore::Cache::Barbarian::Manager::* func)(int) const);
    // XP2 declaration 0x276fbb0
    static int32 BasicLuaMethod<int, int>(lua_State * L, int (GameCore::Cache::Barbarian::Manager::* func)(int) const);
    // XP2 declaration 0x276fca0
    static int32 BasicLuaMethod<GameCore::PlayerTypes, int>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Barbarian::Manager::* func)(int) const);
    // XP2 declaration 0x276fdc0
    static int32 BasicLuaMethod<bool, GameCore::UnitTypes>(lua_State * L, bool (GameCore::Cache::Barbarian::Manager::* func)(GameCore::UnitTypes) const);
    // XP2 declaration 0x276fa10
    static int32 BasicLuaMethod<int, int, int>(lua_State * L, int (GameCore::Cache::Barbarian::Manager::* func)(int, int) const);
    // XP2 declaration 0x276fc20
    static int32 BasicLuaMethod<int, int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Barbarian::Manager::* func)(int, GameCore::PlayerTypes) const);
    // XP2 declaration 0x276fd20
    static int32 BasicLuaMethod<int, int, GameCore::PlayerTypes, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Barbarian::Manager::* func)(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Barbarian::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Barbarian::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICities */
    /* template argument InstanceType = GameCore::Cache::Map::CityContainer */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Map::CityContainer::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Map::CityContainer::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICity */
    /* template argument InstanceType = GameCore::Cache::City::Instance */
protected:
    // XP2 declaration 0x2773970
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::City::Instance::* func)() const);
    // XP2 declaration 0x27739e0
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Cache::City::Instance::* func)() const);
    // XP2 declaration 0x2773a50
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::City::Instance::* func)() const);
    // XP2 declaration 0x2773ad0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::City::Instance::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityBuildQueue */
    /* template argument InstanceType = GameCore::Cache::City::BuildQueue */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::BuildQueue::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::BuildQueue::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityBuildings */
    /* template argument InstanceType = GameCore::Cache::City::Buildings */
protected:
    // XP2 declaration 0x2776220
    static int32 BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State * L, bool (GameCore::Cache::City::Buildings::* func)(GameCore::BuildingTypes) const);
    // XP2 declaration 0x27762b0
    static int32 BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::City::Buildings::* func)(GameCore::BuildingTypes) const);
    // XP2 declaration 0x2776440
    static int32 BasicLuaMethod<GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex>(lua_State * L, GameCore::GreatWorkTypes (GameCore::Cache::City::Buildings::* func)(GameCore::GreatWorkListIndex) const);
    // XP2 declaration 0x27764d0
    static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::GreatWorkListIndex>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::City::Buildings::* func)(GameCore::GreatWorkListIndex) const);
    // XP2 declaration 0x2776540
    static int32 BasicLuaMethod<int, GameCore::GreatWorkListIndex>(lua_State * L, int (GameCore::Cache::City::Buildings::* func)(GameCore::GreatWorkListIndex) const);
    // XP2 declaration 0x27765b0
    static int32 BasicLuaMethod<const char *, GameCore::GreatWorkListIndex>(lua_State * L, const char *(GameCore::Cache::City::Buildings::* func)(GameCore::GreatWorkListIndex) const);
    // XP2 declaration 0x2776320
    static int32 BasicLuaMethod<GameCore::GreatWorkListIndex, GameCore::BuildingTypes, int>(lua_State * L, GameCore::GreatWorkListIndex (GameCore::Cache::City::Buildings::* func)(GameCore::BuildingTypes, int) const);
    // XP2 declaration 0x27763b0
    static int32 BasicLuaMethod<GameCore::GreatWorkSlotTypes, GameCore::BuildingTypes, int>(lua_State * L, GameCore::GreatWorkSlotTypes (GameCore::Cache::City::Buildings::* func)(GameCore::BuildingTypes, int) const);
    // XP2 declaration 0x2776620
    static int32 BasicLuaMethod<int, GameCore::YieldTypes, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::City::Buildings::* func)(GameCore::YieldTypes, GameCore::BuildingTypes) const);
    // XP2 declaration 0x27766b0
    static int32 BasicLuaMethod<int, bool, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::City::Buildings::* func)(bool, GameCore::BuildingTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Buildings::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Buildings::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityCitizens */
    /* template argument InstanceType = GameCore::Cache::City::Citizens */
protected:
    // XP2 declaration 0x2776a10
    static int32 BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State * L, bool (GameCore::Cache::City::Citizens::* func)(GameCore::YieldTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Citizens::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Citizens::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityCulturalIdentity */
    /* template argument InstanceType = GameCore::Cache::City::CulturalIdentity */
protected:
    // XP2 declaration 0x2779890
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::CulturalIdentity::* func)() const);
    // XP2 declaration 0x2779950
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::City::CulturalIdentity::* func)() const);
    // XP2 declaration 0x27799b0
    static int32 BasicLuaMethod<const GameCore::IdentityConversionOutcome>(lua_State * L, const GameCore::IdentityConversionOutcome (GameCore::Cache::City::CulturalIdentity::* func)() const);
    // XP2 declaration 0x2779a10
    static int32 BasicLuaMethod<const int>(lua_State * L, const int (GameCore::Cache::City::CulturalIdentity::* func)() const);
    // XP2 declaration 0x2779a80
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::City::CulturalIdentity::* func)() const);
    // XP2 declaration 0x2779ad0
    static int32 BasicLuaMethod<GameCore::LoyaltyLevels>(lua_State * L, GameCore::LoyaltyLevels (GameCore::Cache::City::CulturalIdentity::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::CulturalIdentity::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::CulturalIdentity::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityCulture */
    /* template argument InstanceType = GameCore::Cache::City::Culture */
protected:
    // XP2 declaration 0x2779fc0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::City::Culture::* func)() const);
    // XP2 declaration 0x277a010
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Culture::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Culture::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Culture::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityDistricts */
    /* template argument InstanceType = GameCore::Cache::City::Districts */
protected:
    // XP2 declaration 0x277aa60
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::City::Districts::* func)() const);
    // XP2 declaration 0x277aab0
    static int32 BasicLuaMethod<bool, GameCore::DistrictTypes>(lua_State * L, bool (GameCore::Cache::City::Districts::* func)(GameCore::DistrictTypes) const);
    // XP2 declaration 0x277a9a0
    static int32 BasicLuaMethod<bool, GameCore::DistrictTypes, bool, bool>(lua_State * L, bool (GameCore::Cache::City::Districts::* func)(GameCore::DistrictTypes, bool, bool) const);
    // XP2 declaration 0x277ab20
    static int32 BasicLuaMethod<int, bool, bool, bool, bool>(lua_State * L, int (GameCore::Cache::City::Districts::* func)(bool, bool, bool, bool) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Districts::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Districts::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityGold */
    /* template argument InstanceType = GameCore::Cache::City::Gold */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Gold::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Gold::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityGrowth */
    /* template argument InstanceType = GameCore::Cache::City::Growth */
protected:
    // XP2 declaration 0x277bb00
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::City::Growth::* func)() const);
    // XP2 declaration 0x277bb50
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Growth::* func)() const);
    // XP2 declaration 0x277bbb0
    static int32 BasicLuaMethod<GameCore::HappinessTypes>(lua_State * L, GameCore::HappinessTypes (GameCore::Cache::City::Growth::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Growth::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Growth::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityManager, GameCore::Cache::City::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityManager */
    /* template argument InstanceType = GameCore::Cache::City::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityReligion */
    /* template argument InstanceType = GameCore::Cache::City::Religion */
protected:
    // XP2 declaration 0x277f620
    static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::Cache::City::Religion::* func)() const);
    // XP2 declaration 0x277f680
    static int32 BasicLuaMethod<GameCore::BeliefTypes>(lua_State * L, GameCore::BeliefTypes (GameCore::Cache::City::Religion::* func)() const);
    // XP2 declaration 0x277f6e0
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Religion::* func)() const);
    // XP2 declaration 0x277f7e0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::City::Religion::* func)() const);
    // XP2 declaration 0x277f740
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::ReligionTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Religion::* func)(GameCore::ReligionTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Religion::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Religion::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityTrade */
    /* template argument InstanceType = GameCore::Cache::City::Trade */
protected:
    // XP2 declaration 0x277ffd0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::City::Trade::* func)(GameCore::PlayerTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Trade::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Trade::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IDealManager, GameCore::Cache::Diplomacy::Deal::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IDealManager */
    /* template argument InstanceType = GameCore::Cache::Diplomacy::Deal::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Diplomacy::Deal::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Diplomacy::Deal::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IDiplomacyManager, GameCore::Cache::Diplomacy::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IDiplomacyManager */
    /* template argument InstanceType = GameCore::Cache::Diplomacy::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Diplomacy::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Diplomacy::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IDistrict */
    /* template argument InstanceType = GameCore::Cache::District::Instance */
protected:
    // XP2 declaration 0x2781fa0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::District::Instance::* func)() const);
    // XP2 declaration 0x2782010
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Cache::District::Instance::* func)() const);
    // XP2 declaration 0x2782060
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::District::Instance::* func)() const);
    // XP2 declaration 0x27820b0
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::District::Instance::* func)() const);
    // XP2 declaration 0x2782100
    static int32 BasicLuaMethod<GameCore::DistrictTypes>(lua_State * L, GameCore::DistrictTypes (GameCore::Cache::District::Instance::* func)() const);
    // XP2 declaration 0x27821f0
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::District::Instance::* func)() const);
    // XP2 declaration 0x2782160
    static int32 BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State * L, int (GameCore::Cache::District::Instance::* func)(GameCore::DefenseTypes) const);
    // XP2 declaration 0x2782250
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::YieldTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::District::Instance::* func)(GameCore::YieldTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::District::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::District::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IEmergencyManager */
    /* template argument InstanceType = GameCore::Cache::Emergency::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Emergency::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Emergency::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGame */
    /* template argument InstanceType = GameCore::Cache::Game::Instance */
protected:
    // XP2 declaration 0x278ace0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::Instance::* func)() const);
    // XP2 declaration 0x278ad40
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Game::Instance::* func)() const);
    // XP2 declaration 0x278ae50
    static int32 BasicLuaMethod<GameCore::TurnPhaseTypes>(lua_State * L, GameCore::TurnPhaseTypes (GameCore::Cache::Game::Instance::* func)() const);
    // XP2 declaration 0x278aea0
    static int32 BasicLuaMethod<const char *>(lua_State * L, const char *(GameCore::Cache::Game::Instance::* func)() const);
    // XP2 declaration 0x278aee0
    static int32 BasicLuaMethod<GameCore::TurnSegmentTypes>(lua_State * L, GameCore::TurnSegmentTypes (GameCore::Cache::Game::Instance::* func)() const);
    // XP2 declaration 0x278ad80
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Instance::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x278af30
    static int32 BasicLuaMethod<GameCore::GreatWorkTypes, GameCore::GreatWorkListIndex>(lua_State * L, GameCore::GreatWorkTypes (GameCore::Cache::Game::Instance::* func)(GameCore::GreatWorkListIndex) const);
    // XP2 declaration 0x278adf0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Instance::* func)(GameCore::PlayerTypes));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameCulture, GameCore::Cache::Game::Culture> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameCulture */
    /* template argument InstanceType = GameCore::Cache::Game::Culture */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Culture::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Culture::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameDiplomacy */
    /* template argument InstanceType = GameCore::Cache::Game::DiplomaticRelations */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::DiplomaticRelations::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::DiplomaticRelations::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameEras */
    /* template argument InstanceType = GameCore::Cache::Game::Eras */
protected:
    // XP2 declaration 0x278e9e0
    static int32 BasicLuaMethod<GameCore::EraTypes>(lua_State * L, GameCore::EraTypes (GameCore::Cache::Game::Eras::* func)() const);
    // XP2 declaration 0x278ea40
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::Eras::* func)() const);
    // XP2 declaration 0x278ea90
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Eras::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x278eb10
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Game::Eras::* func)(GameCore::PlayerTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Eras::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Eras::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameGreatPeople */
    /* template argument InstanceType = GameCore::Cache::Game::GreatPeople */
protected:
    // XP2 declaration 0x278f880
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State * L, int (GameCore::Cache::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const);
    // XP2 declaration 0x278f920
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State * L, bool (GameCore::Cache::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const);
    // XP2 declaration 0x278f9a0
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State * L, int (GameCore::Cache::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const);
    // XP2 declaration 0x278fa40
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State * L, bool (GameCore::Cache::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::GreatPeople::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::GreatPeople::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameHeroesManager */
    /* template argument InstanceType = GameCore::Cache::Game::HeroesManager */
protected:
    // XP2 declaration 0x278fec0
    static int32 BasicLuaMethod<GameCore::HeroClassTypes, GameCore::UnitTypes>(lua_State * L, GameCore::HeroClassTypes (GameCore::Cache::Game::HeroesManager::* func)(GameCore::UnitTypes) const);
    // XP2 declaration 0x278ffe0
    static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::HeroClassTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Game::HeroesManager::* func)(GameCore::HeroClassTypes));
    // XP2 declaration 0x278ff50
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::HeroClassTypes>(lua_State * L, bool (GameCore::Cache::Game::HeroesManager::* func)(GameCore::PlayerTypes, GameCore::HeroClassTypes));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::HeroesManager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::HeroesManager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameReligion */
    /* template argument InstanceType = GameCore::Cache::Game::Religion */
protected:
    // XP2 declaration 0x2796910
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::Religion::* func)() const);
    // XP2 declaration 0x2796710
    static int32 BasicLuaMethod<bool, GameCore::ReligionTypes>(lua_State * L, bool (GameCore::Cache::Game::Religion::* func)(GameCore::ReligionTypes) const);
    // XP2 declaration 0x2796810
    static int32 BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State * L, bool (GameCore::Cache::Game::Religion::* func)(GameCore::BeliefTypes) const);
    // XP2 declaration 0x2796790
    static int32 BasicLuaMethod<bool, GameCore::ReligionTypes, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Religion::* func)(GameCore::ReligionTypes, GameCore::PlayerTypes) const);
    // XP2 declaration 0x2796890
    static int32 BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State * L, bool (GameCore::Cache::Game::Religion::* func)(GameCore::BeliefTypes, GameCore::ReligionTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Religion::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Religion::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGovernor */
    /* template argument InstanceType = GameCore::Cache::Governor::Instance */
protected:
    // XP2 declaration 0x27974a0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Governor::Instance::* func)() const);
    // XP2 declaration 0x2797500
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Governor::Instance::* func)() const);
    // XP2 declaration 0x2797560
    static int32 BasicLuaMethod<const char *>(lua_State * L, const char *(GameCore::Cache::Governor::Instance::* func)() const);
    // XP2 declaration 0x27975c0
    static int32 BasicLuaMethod<GameCore::GovernorTypes>(lua_State * L, GameCore::GovernorTypes (GameCore::Cache::Governor::Instance::* func)() const);
    // XP2 declaration 0x2797650
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Governor::Instance::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Governor::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Governor::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IInfluenceMap */
    /* template argument InstanceType = GameCore::Cache::AI::InfluenceMap */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::AI::InfluenceMap::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::AI::InfluenceMap::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IMap, GameCore::Cache::Map::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IMap */
    /* template argument InstanceType = GameCore::Cache::Map::Instance */
protected:
    // XP2 declaration 0x27996c0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Map::Instance::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Map::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Map::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IMapCityPlots */
    /* template argument InstanceType = GameCore::Cache::Map::CityPlots */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Map::CityPlots::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Map::CityPlots::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IMapPlotUnitList */
    /* template argument InstanceType = GameCore::Map::ComponentIDFixedVector */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::ComponentIDFixedVector::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::ComponentIDFixedVector::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerCities */
    /* template argument InstanceType = GameCore::Cache::Player::Cities */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Cities::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Cities::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerCulture */
    /* template argument InstanceType = GameCore::Cache::Player::Culture */
protected:
    // XP2 declaration 0x27a10c0
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Culture::* func)() const);
    // XP2 declaration 0x27a1120
    static int32 BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Culture::* func)() const);
    // XP2 declaration 0x27a11c0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)() const);
    // XP2 declaration 0x27a1290
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Player::Culture::* func)() const);
    // XP2 declaration 0x27a1630
    static int32 BasicLuaMethod<GameCore::CivicTypes>(lua_State * L, GameCore::CivicTypes (GameCore::Cache::Player::Culture::* func)() const);
    // XP2 declaration 0x27a1850
    static int32 BasicLuaMethod<GameCore::BuildingTypes>(lua_State * L, GameCore::BuildingTypes (GameCore::Cache::Player::Culture::* func)() const);
    // XP2 declaration 0x27a1210
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x27a12f0
    static int32 BasicLuaMethod<int, GameCore::GovernmentTypes>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(GameCore::GovernmentTypes) const);
    // XP2 declaration 0x27a1370
    static int32 BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State * L, bool (GameCore::Cache::Player::Culture::* func)(GameCore::CivicTypes) const);
    // XP2 declaration 0x27a13f0
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::CivicTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Culture::* func)(GameCore::CivicTypes) const);
    // XP2 declaration 0x27a14c0
    static int32 BasicLuaMethod<int, GameCore::CivicTypes>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(GameCore::CivicTypes) const);
    // XP2 declaration 0x27a1570
    static int32 BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Cache::Player::Culture::* func)(GameCore::TechTypes) const);
    // XP2 declaration 0x27a16f0
    static int32 BasicLuaMethod<int, GameCore::GovernmentBonusTypes>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(GameCore::GovernmentBonusTypes) const);
    // XP2 declaration 0x27a1770
    static int32 BasicLuaMethod<int, int>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(int) const);
    // XP2 declaration 0x27a17e0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Culture::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x280f250
    static int32 BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::Player::Culture::* func)(GameCore::BuildingTypes) const);
    // XP2 declaration 0x2813820
    static int32 BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State * L, bool (GameCore::Cache::Player::Culture::* func)(GameCore::BuildingTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Culture::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Culture::*)());
    // XP2 declaration 0x27a1690
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Cache::Player::Culture::* func)(bool));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerDiplomacy */
    /* template argument InstanceType = GameCore::Cache::Player::Diplomacy */
protected:
    // XP2 declaration 0x27a30b0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Player::Diplomacy::* func)() const);
    // XP2 declaration 0x27a31f0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Diplomacy::* func)() const);
    // XP2 declaration 0x27a3100
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x27a3180
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x27a3240
    static int32 BasicLuaMethod<GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes>(lua_State * L, GameCore::DiplomaticVisibilityTypes (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x27a3350
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::PlayerTypes) const);
    // XP2 declaration 0x27a33d0
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Cache::Player::Diplomacy::* func)());
    // XP2 declaration 0x27a3420
    static int32 BasicLuaMethod<GameCore::TechTypes, GameCore::PlayerTypes>(lua_State * L, GameCore::TechTypes (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes));
    // XP2 declaration 0x27a32c0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources>(lua_State * L, bool (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources));
    // XP2 declaration 0x27a34a0
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::TechTypes>(lua_State * L, int (GameCore::Cache::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::TechTypes));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Diplomacy::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Diplomacy::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerDistricts */
    /* template argument InstanceType = GameCore::Cache::Player::Districts */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Districts::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Districts::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerGovernors */
    /* template argument InstanceType = GameCore::Cache::Player::Governors */
protected:
    // XP2 declaration 0x27a4890
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Governors::* func)() const);
    // XP2 declaration 0x27a48f0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Player::Governors::* func)() const);
    // XP2 declaration 0x27a4970
    static int32 BasicLuaMethod<const int>(lua_State * L, const int (GameCore::Cache::Player::Governors::* func)() const);
    // XP2 declaration 0x27a4a40
    static int32 BasicLuaMethod<GameCore::HashID>(lua_State * L, GameCore::HashID (GameCore::Cache::Player::Governors::* func)() const);
    // XP2 declaration 0x27a4ac0
    static int32 BasicLuaMethod<bool, GameCore::HashID>(lua_State * L, bool (GameCore::Cache::Player::Governors::* func)(GameCore::HashID) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Governors::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Governors::*)());
    // XP2 declaration 0x27a49d0
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Cache::Player::Governors::* func)(bool));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerGreatPeoplePoints */
    /* template argument InstanceType = GameCore::Cache::Player::GreatPeoplePoints */
protected:
    // XP2 declaration 0x27a4cf0
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::GreatPersonClassTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::GreatPeoplePoints::* func)(GameCore::GreatPersonClassTypes) const);
    // XP2 declaration 0x280f660
    static int32 BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State * L, bool (GameCore::Cache::Player::GreatPeoplePoints::* func)(GameCore::YieldTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::GreatPeoplePoints::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::GreatPeoplePoints::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerImprovements */
    /* template argument InstanceType = GameCore::Cache::Player::Improvements */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Improvements::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Improvements::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerInfluence */
    /* template argument InstanceType = GameCore::Cache::Player::Influence */
protected:
    // XP2 declaration 0x27a55c0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Player::Influence::* func)() const);
    // XP2 declaration 0x27a5770
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Influence::* func)() const);
    // XP2 declaration 0x27a57d0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Influence::* func)() const);
    // XP2 declaration 0x27a58f0
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Player::Influence::* func)() const);
    // XP2 declaration 0x27a56f0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Influence::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x27a5820
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Cache::Player::Influence::* func)(GameCore::PlayerTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Influence::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Influence::*)());
    // XP2 declaration 0x27a5890
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Cache::Player::Influence::* func)(bool));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerReligion */
    /* template argument InstanceType = GameCore::Cache::Player::Religion */
protected:
    // XP2 declaration 0x27a6bd0
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Religion::* func)() const);
    // XP2 declaration 0x27a6c30
    static int32 BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Religion::* func)() const);
    // XP2 declaration 0x27a6cb0
    static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::Cache::Player::Religion::* func)() const);
    // XP2 declaration 0x27a6d00
    static int32 BasicLuaMethod<GameCore::BeliefTypes>(lua_State * L, GameCore::BeliefTypes (GameCore::Cache::Player::Religion::* func)() const);
    // XP2 declaration 0x27a6d50
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Player::Religion::* func)() const);
    // XP2 declaration 0x27a6da0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Religion::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Religion::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Religion::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerTrade */
    /* template argument InstanceType = GameCore::Cache::Player::Trade */
protected:
    // XP2 declaration 0x27a9140
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Trade::* func)() const);
    // XP2 declaration 0x27a9270
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::YieldTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Trade::* func)(GameCore::YieldTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Trade::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Trade::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnit */
    /* template argument InstanceType = GameCore::Cache::Unit::Instance */
protected:
    // XP2 declaration 0x27aef40
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27aefb0
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27af000
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27af050
    static int32 BasicLuaMethod<GameCore::UnitTypes>(lua_State * L, GameCore::UnitTypes (GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27af0d0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27af270
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27af3c0
    static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27af430
    static int32 BasicLuaMethod<GameCore::HeroClassTypes>(lua_State * L, GameCore::HeroClassTypes (GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27af480
    static int32 BasicLuaMethod<const char *>(lua_State * L, const char *(GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27af4e0
    static int32 BasicLuaMethod<GameCore::MilitaryFormationTypes>(lua_State * L, GameCore::MilitaryFormationTypes (GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27af550
    static int32 BasicLuaMethod<GameCore::FormationClassTypes>(lua_State * L, GameCore::FormationClassTypes (GameCore::Cache::Unit::Instance::* func)() const);
    // XP2 declaration 0x27af5f0
    static int32 BasicLuaMethod<GameCore::UnitOperationTypes>(lua_State * L, GameCore::UnitOperationTypes (GameCore::Cache::Unit::Instance::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitAbility */
    /* template argument InstanceType = GameCore::Cache::Unit::Ability */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Ability::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Ability::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitArchaeology */
    /* template argument InstanceType = GameCore::Cache::Unit::Archaeology */
protected:
    // XP2 declaration 0x27b0350
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Unit::Archaeology::* func)() const);
    // XP2 declaration 0x27b03b0
    static int32 BasicLuaMethod<GameCore::GreatWorkListIndex>(lua_State * L, GameCore::GreatWorkListIndex (GameCore::Cache::Unit::Archaeology::* func)() const);
    // XP2 declaration 0x27b0410
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Cache::Unit::Archaeology::* func)() const);
    // XP2 declaration 0x27b0470
    static int32 BasicLuaMethod<GameCore::BuildingTypes>(lua_State * L, GameCore::BuildingTypes (GameCore::Cache::Unit::Archaeology::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Archaeology::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Archaeology::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitExperience */
    /* template argument InstanceType = GameCore::Cache::Unit::Experience */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Experience::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Experience::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitGreatPerson */
    /* template argument InstanceType = GameCore::Cache::Unit::GreatPerson */
protected:
    // XP2 declaration 0x27b10b0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Unit::GreatPerson::* func)() const);
    // XP2 declaration 0x27b1100
    static int32 BasicLuaMethod<GameCore::GreatPersonIndividualTypes>(lua_State * L, GameCore::GreatPersonIndividualTypes (GameCore::Cache::Unit::GreatPerson::* func)() const);
    // XP2 declaration 0x27b1160
    static int32 BasicLuaMethod<GameCore::GreatPersonClassTypes>(lua_State * L, GameCore::GreatPersonClassTypes (GameCore::Cache::Unit::GreatPerson::* func)() const);
    // XP2 declaration 0x27b11c0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Unit::GreatPerson::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::GreatPerson::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::GreatPerson::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitTrade */
    /* template argument InstanceType = GameCore::Cache::Unit::Trade */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Trade::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Trade::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic> {
private:
    /* template argument Derived = GameCore::Lua::IAiDiplomacy */
    /* template argument InstanceType = GameCore::AI::Diplomatic */
protected:
    // XP2 declaration 0x2c9f8f0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::AI::Diplomatic::* func)() const);
    // XP2 declaration 0x2c9f810
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x2c9f880
    static int32 BasicLuaMethod<const char *, GameCore::PlayerTypes>(lua_State * L, const char *(GameCore::AI::Diplomatic::* func)(GameCore::PlayerTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::AI::Diplomatic::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::AI::Diplomatic::*)());
    // XP2 declaration 0x2c9f940
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::AI::Diplomatic::* func)(bool));
    // XP2 declaration 0x2c9f790
    static int32 BasicLuaMethod<GameCore::PlayerTypes, int>(lua_State * L, void (GameCore::AI::Diplomatic::* func)(GameCore::PlayerTypes, int));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ICities, GameCore::Map::CityContainer>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ICities, GameCore::Map::CityContainer> {
private:
    /* template argument Derived = GameCore::Lua::ICities */
    /* template argument InstanceType = GameCore::Map::CityContainer */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::CityContainer::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::CityContainer::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance> {
private:
    /* template argument Derived = GameCore::Lua::ICity */
    /* template argument InstanceType = GameCore::City::Instance */
protected:
    // XP2 declaration 0x2ca2f60
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::City::Instance::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Instance::*)());
    // XP2 declaration 0x2ca2fb0
    static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::City::Instance::* func)(int));
    // XP2 declaration 0x2ca3020
    static int32 BasicLuaMethod<const char *>(lua_State * L, void (GameCore::City::Instance::* func)(const char *));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ICityBuildQueue, GameCore::City::BuildQueue> {
private:
    /* template argument Derived = GameCore::Lua::ICityBuildQueue */
    /* template argument InstanceType = GameCore::City::BuildQueue */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::BuildQueue::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::BuildQueue::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ICityBuildings, GameCore::City::Buildings> {
private:
    /* template argument Derived = GameCore::Lua::ICityBuildings */
    /* template argument InstanceType = GameCore::City::Buildings */
protected:
    // XP2 declaration 0x2ca4240
    static int32 BasicLuaMethod<bool, GameCore::BuildingTypes>(lua_State * L, bool (GameCore::City::Buildings::* func)(GameCore::BuildingTypes) const);
    // XP2 declaration 0x2ca42c0
    static int32 BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::City::Buildings::* func)(GameCore::BuildingTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Buildings::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Buildings::*)());
    // XP2 declaration 0x2ca4330
    static int32 BasicLuaMethod<GameCore::BuildingTypes>(lua_State * L, void (GameCore::City::Buildings::* func)(GameCore::BuildingTypes));
    // XP2 declaration 0x2ca4390
    static int32 BasicLuaMethod<GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes>(lua_State * L, void (GameCore::City::Buildings::* func)(GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ICityCitizens, GameCore::City::Citizens>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ICityCitizens, GameCore::City::Citizens> {
private:
    /* template argument Derived = GameCore::Lua::ICityCitizens */
    /* template argument InstanceType = GameCore::City::Citizens */
protected:
    // XP2 declaration 0x2ca4550
    static int32 BasicLuaMethod<bool, GameCore::YieldTypes>(lua_State * L, bool (GameCore::City::Citizens::* func)(GameCore::YieldTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Citizens::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Citizens::*)());
    // XP2 declaration 0x2ca46b0
    static int32 BasicLuaMethod<GameCore::YieldTypes, bool>(lua_State * L, void (GameCore::City::Citizens::* func)(GameCore::YieldTypes, bool));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ICityDistricts, GameCore::City::Districts>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ICityDistricts, GameCore::City::Districts> {
private:
    /* template argument Derived = GameCore::Lua::ICityDistricts */
    /* template argument InstanceType = GameCore::City::Districts */
protected:
    // XP2 declaration 0x2ca5020
    static int32 BasicLuaMethod<int, GameCore::DistrictTypes>(lua_State * L, int (GameCore::City::Districts::* func)(GameCore::DistrictTypes) const);
    // XP2 declaration 0x2ca5170
    static int32 BasicLuaMethod<int, GameCore::DistrictTypes, bool, bool>(lua_State * L, int (GameCore::City::Districts::* func)(GameCore::DistrictTypes, bool, bool) const);
    // XP2 declaration 0x2ca5210
    static int32 BasicLuaMethod<bool, GameCore::DistrictTypes, bool, bool>(lua_State * L, bool (GameCore::City::Districts::* func)(GameCore::DistrictTypes, bool, bool) const);
    // XP2 declaration 0x2ca50a0
    static int32 BasicLuaMethod<int, bool, bool, bool, bool, bool>(lua_State * L, int (GameCore::City::Districts::* func)(bool, bool, bool, bool, bool) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Districts::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Districts::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth> {
private:
    /* template argument Derived = GameCore::Lua::ICityGrowth */
    /* template argument InstanceType = GameCore::City::Growth */
protected:
    // XP2 declaration 0x2ca5600
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::City::Growth::* func)() const);
    // XP2 declaration 0x2ca5730
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::City::Growth::* func)() const);
    // XP2 declaration 0x2ca5790
    static int32 BasicLuaMethod<GameCore::HappinessTypes>(lua_State * L, GameCore::HappinessTypes (GameCore::City::Growth::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Growth::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Growth::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ICityReligion, GameCore::City::Religion>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ICityReligion, GameCore::City::Religion> {
private:
    /* template argument Derived = GameCore::Lua::ICityReligion */
    /* template argument InstanceType = GameCore::City::Religion */
protected:
    // XP2 declaration 0x2ca6450
    static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::City::Religion::* func)() const);
    // XP2 declaration 0x2ca64a0
    static int32 BasicLuaMethod<GameCore::BeliefTypes>(lua_State * L, GameCore::BeliefTypes (GameCore::City::Religion::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Religion::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Religion::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IDeal */
    /* template argument InstanceType = GameCore::Diplomacy::Deal::Instance */
protected:
    // XP2 declaration 0x2ca9b70
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Diplomacy::Deal::Instance::* func)() const);
    // XP2 declaration 0x2ca9a30
    static int32 BasicLuaMethod<bool, unsigned int>(lua_State * L, bool (GameCore::Diplomacy::Deal::Instance::* func)(unsigned int));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Diplomacy::Deal::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Diplomacy::Deal::Instance::*)());
    // XP2 declaration 0x2ca9ab0
    static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Diplomacy::Deal::Instance::* func)(int));
    // XP2 declaration 0x2ca9b10
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, void (GameCore::Diplomacy::Deal::Instance::* func)(unsigned int));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IDealItem */
    /* template argument InstanceType = GameCore::Diplomacy::Deal::Item::Instance */
protected:
    // XP2 declaration 0x2caad90
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Diplomacy::Deal::Item::Instance::* func)() const);
    // XP2 declaration 0x2caade0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Diplomacy::Deal::Item::Instance::* func)() const);
    // XP2 declaration 0x2caaea0
    static int32 BasicLuaMethod<GameCore::Diplomacy::Deal::Item::Types>(lua_State * L, GameCore::Diplomacy::Deal::Item::Types (GameCore::Diplomacy::Deal::Item::Instance::* func)() const);
    // XP2 declaration 0x2caaf00
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Diplomacy::Deal::Item::Instance::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Diplomacy::Deal::Item::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Diplomacy::Deal::Item::Instance::*)());
    // XP2 declaration 0x2caae30
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, void (GameCore::Diplomacy::Deal::Item::Instance::* func)(unsigned int));
    // XP2 declaration 0x2caaf50
    static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Diplomacy::Deal::Item::Instance::* func)(int));
    // XP2 declaration 0x2caafb0
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Diplomacy::Deal::Item::Instance::* func)(bool));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IDistrict, GameCore::District::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IDistrict */
    /* template argument InstanceType = GameCore::District::Instance */
protected:
    // XP2 declaration 0x2cac020
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::District::Instance::* func)() const);
    // XP2 declaration 0x2cac070
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::District::Instance::* func)() const);
    // XP2 declaration 0x2cac0c0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::District::Instance::* func)() const);
    // XP2 declaration 0x2cac110
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::District::Instance::* func)() const);
    // XP2 declaration 0x2cac160
    static int32 BasicLuaMethod<GameCore::DistrictTypes>(lua_State * L, GameCore::DistrictTypes (GameCore::District::Instance::* func)() const);
    // XP2 declaration 0x2cac1b0
    static int32 BasicLuaMethod<int, GameCore::DefenseTypes>(lua_State * L, int (GameCore::District::Instance::* func)(GameCore::DefenseTypes) const);
    // XP2 declaration 0x2cac330
    static int32 BasicLuaMethod<int, GameCore::YieldTypes>(lua_State * L, int (GameCore::District::Instance::* func)(GameCore::YieldTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::District::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::District::Instance::*)());
    // XP2 declaration 0x2cac230
    static int32 BasicLuaMethod<GameCore::DefenseTypes, int>(lua_State * L, void (GameCore::District::Instance::* func)(GameCore::DefenseTypes, int));
    // XP2 declaration 0x2cac2a0
    static int32 BasicLuaMethod<GameCore::DefenseTypes, int, GameCore::PlayerTypes>(lua_State * L, void (GameCore::District::Instance::* func)(GameCore::DefenseTypes, int, GameCore::PlayerTypes));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IFreeCities, GameCore::FreeCities::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IFreeCities */
    /* template argument InstanceType = GameCore::FreeCities::Instance */
protected:
    // XP2 declaration 0x2cb2640
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::FreeCities::Instance::* func)() const);
    // XP2 declaration 0x2cb26c0
    static int32 BasicLuaMethod<const int>(lua_State * L, const int (GameCore::FreeCities::Instance::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::FreeCities::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::FreeCities::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGame, GameCore::Game::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IGame */
    /* template argument InstanceType = GameCore::Game::Instance */
protected:
    // XP2 declaration 0x2cb5220
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Game::Instance::* func)() const);
    // XP2 declaration 0x2cb52c0
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Game::Instance::* func)() const);
    // XP2 declaration 0x2cb5360
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, unsigned int (GameCore::Game::Instance::* func)() const);
    // XP2 declaration 0x2cb5480
    static int32 BasicLuaMethod<const char *>(lua_State * L, const char *(GameCore::Game::Instance::* func)() const);
    // XP2 declaration 0x2cb54c0
    static int32 BasicLuaMethod<GameCore::TurnSegmentTypes>(lua_State * L, GameCore::TurnSegmentTypes (GameCore::Game::Instance::* func)() const);
    // XP2 declaration 0x2cb5300
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Game::Instance::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x2cb5420
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Game::Instance::* func)(GameCore::PlayerTypes));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Instance::*)());
    // XP2 declaration 0x2cb5260
    static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Game::Instance::* func)(int));
    // XP2 declaration 0x2cb53b0
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, void (GameCore::Game::Instance::* func)(unsigned int));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameConfiguration, GameCore::Configuration::Game::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IGameConfiguration */
    /* template argument InstanceType = GameCore::Configuration::Game::Instance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Configuration::Game::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Configuration::Game::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations> {
private:
    /* template argument Derived = GameCore::Lua::IGameDiplomacy */
    /* template argument InstanceType = GameCore::Game::DiplomaticRelations */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::DiplomaticRelations::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::DiplomaticRelations::*)());
    // XP2 declaration 0x2cb79c0
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Game::DiplomaticRelations::* func)(bool));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEffects, GameEffects::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameEffects, GameEffects::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IGameEffects */
    /* template argument InstanceType = GameEffects::Instance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameEffects::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameEffects::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras> {
private:
    /* template argument Derived = GameCore::Lua::IGameEras */
    /* template argument InstanceType = GameCore::Game::Eras */
protected:
    // XP2 declaration 0x2cbd210
    static int32 BasicLuaMethod<GameCore::EraTypes>(lua_State * L, GameCore::EraTypes (GameCore::Game::Eras::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Eras::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Eras::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameGreatPeople, GameCore::Game::GreatPeople> {
private:
    /* template argument Derived = GameCore::Lua::IGameGreatPeople */
    /* template argument InstanceType = GameCore::Game::GreatPeople */
protected:
    // XP2 declaration 0x2cbd9f0
    static int32 BasicLuaMethod<bool, GameCore::GreatPersonClassTypes>(lua_State * L, bool (GameCore::Game::GreatPeople::* func)(GameCore::GreatPersonClassTypes) const);
    // XP2 declaration 0x2cbda70
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State * L, int (GameCore::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const);
    // XP2 declaration 0x2cbdaf0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes>(lua_State * L, bool (GameCore::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes) const);
    // XP2 declaration 0x2cbdb70
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State * L, int (GameCore::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const);
    // XP2 declaration 0x2cbdc10
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes>(lua_State * L, bool (GameCore::Game::GreatPeople::* func)(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::GreatPeople::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::GreatPeople::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager> {
private:
    /* template argument Derived = GameCore::Lua::IGameHeroesManager */
    /* template argument InstanceType = GameCore::Game::HeroesManager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::HeroesManager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::HeroesManager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion> {
private:
    /* template argument Derived = GameCore::Lua::IGameReligion */
    /* template argument InstanceType = GameCore::Game::Religion */
protected:
    // XP2 declaration 0x2cbf360
    static int32 BasicLuaMethod<bool, GameCore::ReligionTypes>(lua_State * L, bool (GameCore::Game::Religion::* func)(GameCore::ReligionTypes) const);
    // XP2 declaration 0x2cbf460
    static int32 BasicLuaMethod<bool, GameCore::BeliefTypes>(lua_State * L, bool (GameCore::Game::Religion::* func)(GameCore::BeliefTypes) const);
    // XP2 declaration 0x2cbf3e0
    static int32 BasicLuaMethod<bool, GameCore::ReligionTypes, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Game::Religion::* func)(GameCore::ReligionTypes, GameCore::PlayerTypes) const);
    // XP2 declaration 0x2cbf4d0
    static int32 BasicLuaMethod<bool, GameCore::BeliefTypes, GameCore::ReligionTypes>(lua_State * L, bool (GameCore::Game::Religion::* func)(GameCore::BeliefTypes, GameCore::ReligionTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Religion::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Religion::*)());
    // XP2 declaration 0x2cbf550
    static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::BeliefTypes>(lua_State * L, void (GameCore::Game::Religion::* func)(GameCore::PlayerTypes, GameCore::BeliefTypes));
    // XP2 declaration 0x2cbf650
    static int32 BasicLuaMethod<GameCore::ReligionTypes, GameCore::BuildingTypes>(lua_State * L, void (GameCore::Game::Religion::* func)(GameCore::ReligionTypes, GameCore::BuildingTypes));
    // XP2 declaration 0x2cbf5c0
    static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::ReligionTypes, const char *>(lua_State * L, void (GameCore::Game::Religion::* func)(GameCore::PlayerTypes, GameCore::ReligionTypes, const char *));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameSummary, GameCore::GameSummary::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IGameSummary */
    /* template argument InstanceType = GameCore::GameSummary::Instance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::GameSummary::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::GameSummary::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IHallofFame, GameCore::GameSummary::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IHallofFame */
    /* template argument InstanceType = GameCore::GameSummary::Instance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::GameSummary::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::GameSummary::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMap, GameCore::Map::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMap, GameCore::Map::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IMap */
    /* template argument InstanceType = GameCore::Map::Instance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapArea, GameCore::Map::Area::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IMapArea */
    /* template argument InstanceType = GameCore::Map::Area::Instance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Area::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Area::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapAreaBuilder, GameCore::Map::Area::Builder> {
private:
    /* template argument Derived = GameCore::Lua::IMapAreaBuilder */
    /* template argument InstanceType = GameCore::Map::Area::Builder */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Area::Builder::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Area::Builder::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapAreaPortal, GameCore::Map::Route::Portal::AreaInstance> {
private:
    /* template argument Derived = GameCore::Lua::IMapAreaPortal */
    /* template argument InstanceType = GameCore::Map::Route::Portal::AreaInstance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Route::Portal::AreaInstance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Route::Portal::AreaInstance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapAreas, GameCore::Map::Area::Container> {
private:
    /* template argument Derived = GameCore::Lua::IMapAreas */
    /* template argument InstanceType = GameCore::Map::Area::Container */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Area::Container::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Area::Container::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapConfiguration, GameCore::Configuration::Map::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IMapConfiguration */
    /* template argument InstanceType = GameCore::Configuration::Map::Instance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Configuration::Map::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Configuration::Map::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapImprovementBuilder, GameCore::Map::Improvement::Builder> {
private:
    /* template argument Derived = GameCore::Lua::IMapImprovementBuilder */
    /* template argument InstanceType = GameCore::Map::Improvement::Builder */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Improvement::Builder::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Improvement::Builder::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector> {
private:
    /* template argument Derived = GameCore::Lua::IMapPlotUnitList */
    /* template argument InstanceType = GameCore::Map::ComponentIDFixedVector */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::ComponentIDFixedVector::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::ComponentIDFixedVector::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapResourceBuilder, GameCore::Map::Resource::Builder> {
private:
    /* template argument Derived = GameCore::Lua::IMapResourceBuilder */
    /* template argument InstanceType = GameCore::Map::Resource::Builder */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Resource::Builder::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Resource::Builder::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapRouteBuilder, GameCore::Map::Route::Builder> {
private:
    /* template argument Derived = GameCore::Lua::IMapRouteBuilder */
    /* template argument InstanceType = GameCore::Map::Route::Builder */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Route::Builder::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Route::Builder::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapTerrainBuilder, GameCore::Map::Terrain::Builder> {
private:
    /* template argument Derived = GameCore::Lua::IMapTerrainBuilder */
    /* template argument InstanceType = GameCore::Map::Terrain::Builder */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Terrain::Builder::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Terrain::Builder::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapTerritories, GameCore::Map::Territory::Container> {
private:
    /* template argument Derived = GameCore::Lua::IMapTerritories */
    /* template argument InstanceType = GameCore::Map::Territory::Container */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Territory::Container::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Territory::Container::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCities, GameCore::Player::Cities>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerCities, GameCore::Player::Cities> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerCities */
    /* template argument InstanceType = GameCore::Player::Cities */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Cities::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Cities::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerConfiguration */
    /* template argument InstanceType = GameCore::Configuration::Player::Instance */
protected:
    // XP2 declaration 0x2cd72b0
    static int32 BasicLuaMethod<GameCore::CivilizationTypes>(lua_State * L, GameCore::CivilizationTypes (GameCore::Configuration::Player::Instance::* func)() const);
    // XP2 declaration 0x2cd7390
    static int32 BasicLuaMethod<const char *>(lua_State * L, const char *(GameCore::Configuration::Player::Instance::* func)() const);
    // XP2 declaration 0x2cd73e0
    static int32 BasicLuaMethod<GameCore::CivilizationLevelTypes>(lua_State * L, GameCore::CivilizationLevelTypes (GameCore::Configuration::Player::Instance::* func)() const);
    // XP2 declaration 0x2cd7440
    static int32 BasicLuaMethod<GameCore::LeaderTypes>(lua_State * L, GameCore::LeaderTypes (GameCore::Configuration::Player::Instance::* func)() const);
    // XP2 declaration 0x2cd74a0
    static int32 BasicLuaMethod<GameCore::HandicapTypes>(lua_State * L, GameCore::HandicapTypes (GameCore::Configuration::Player::Instance::* func)() const);
    // XP2 declaration 0x2cd7500
    static int32 BasicLuaMethod<GameCore::PlayerColorTypes>(lua_State * L, GameCore::PlayerColorTypes (GameCore::Configuration::Player::Instance::* func)() const);
    // XP2 declaration 0x2cd7560
    static int32 BasicLuaMethod<GameCore::SlotStatus>(lua_State * L, GameCore::SlotStatus (GameCore::Configuration::Player::Instance::* func)() const);
    // XP2 declaration 0x2cd7310
    static int32 BasicLuaMethod<const char *, bool>(lua_State * L, const char *(GameCore::Configuration::Player::Instance::* func)(bool) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Configuration::Player::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Configuration::Player::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerCulture */
    /* template argument InstanceType = GameCore::Player::Culture */
protected:
    // XP2 declaration 0x2cd7f20
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Culture::* func)() const);
    // XP2 declaration 0x2cd8600
    static int32 BasicLuaMethod<GameCore::CivicTypes>(lua_State * L, GameCore::CivicTypes (GameCore::Player::Culture::* func)() const);
    // XP2 declaration 0x2cd8650
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Culture::* func)() const);
    // XP2 declaration 0x2cd8710
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Player::Culture::* func)() const);
    // XP2 declaration 0x2cd80c0
    static int32 BasicLuaMethod<int, GameCore::CivicTypes>(lua_State * L, int (GameCore::Player::Culture::* func)(GameCore::CivicTypes) const);
    // XP2 declaration 0x2cd8130
    static int32 BasicLuaMethod<bool, GameCore::CivicTypes>(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::CivicTypes) const);
    // XP2 declaration 0x2cd8280
    static int32 BasicLuaMethod<bool, GameCore::PolicyTypes>(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::PolicyTypes) const);
    // XP2 declaration 0x2cd8300
    static int32 BasicLuaMethod<GameCore::PolicyTypes, int>(lua_State * L, GameCore::PolicyTypes (GameCore::Player::Culture::* func)(int) const);
    // XP2 declaration 0x2cd83f0
    static int32 BasicLuaMethod<bool, GameCore::GovernmentTypes>(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::GovernmentTypes) const);
    // XP2 declaration 0x2cd8460
    static int32 BasicLuaMethod<int, GameCore::GovernmentTypes>(lua_State * L, int (GameCore::Player::Culture::* func)(GameCore::GovernmentTypes) const);
    // XP2 declaration 0x2cd87c0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x2ceabb0
    static int32 BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Player::Culture::* func)(GameCore::BuildingTypes) const);
    // XP2 declaration 0x2cd7f80
    static int32 BasicLuaMethod<bool, FixedPointT<8> >(lua_State * L, bool (GameCore::Player::Culture::* func)(FixedPointT<8>));
    // XP2 declaration 0x2cd8380
    static int32 BasicLuaMethod<bool, int>(lua_State * L, bool (GameCore::Player::Culture::* func)(int));
    // XP2 declaration 0x2cd86a0
    static int32 BasicLuaMethod<bool, GameCore::GovernmentTypes>(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::GovernmentTypes));
    // XP2 declaration 0x2cd8030
    static int32 BasicLuaMethod<bool, GameCore::CivicTypes, FixedPointT<8> >(lua_State * L, bool (GameCore::Player::Culture::* func)(GameCore::CivicTypes, FixedPointT<8>));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Culture::*)() const);
    // XP2 declaration 0x2cd8830
    static int32 BasicLuaMethod(lua_State * L, void (GameCore::Player::Culture::* func)());
    // XP2 declaration 0x2cd8220
    static int32 BasicLuaMethod<GameCore::CivicTypes>(lua_State * L, void (GameCore::Player::Culture::* func)(GameCore::CivicTypes));
    // XP2 declaration 0x2cd8540
    static int32 BasicLuaMethod<GameCore::GovernmentTypes>(lua_State * L, void (GameCore::Player::Culture::* func)(GameCore::GovernmentTypes));
    // XP2 declaration 0x2cd85a0
    static int32 BasicLuaMethod<GameCore::PolicyTypes>(lua_State * L, void (GameCore::Player::Culture::* func)(GameCore::PolicyTypes));
    // XP2 declaration 0x2cd8760
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Player::Culture::* func)(bool));
    // XP2 declaration 0x2cd81a0
    static int32 BasicLuaMethod<GameCore::CivicTypes, GameCore::BoostSource>(lua_State * L, void (GameCore::Player::Culture::* func)(GameCore::CivicTypes, GameCore::BoostSource));
    // XP2 declaration 0x2cd84d0
    static int32 BasicLuaMethod<GameCore::CivicTypes, bool>(lua_State * L, void (GameCore::Player::Culture::* func)(GameCore::CivicTypes, bool));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerDiplomacy */
    /* template argument InstanceType = GameCore::Player::Diplomacy */
protected:
    // XP2 declaration 0x2cd9290
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Player::Diplomacy::* func)() const);
    // XP2 declaration 0x2ceb9a0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Diplomacy::* func)() const);
    // XP2 declaration 0x2cd9210
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x2cd9410
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x2cd9560
    static int32 BasicLuaMethod<GameCore::DiplomaticVisibilityTypes, GameCore::PlayerTypes>(lua_State * L, GameCore::DiplomaticVisibilityTypes (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x2cd9650
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources>(lua_State * L, bool (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Diplomacy::*)() const);
    // XP2 declaration 0x2cd96d0
    static int32 BasicLuaMethod(lua_State * L, void (GameCore::Player::Diplomacy::* func)());
    // XP2 declaration 0x2cd9500
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes));
    // XP2 declaration 0x2cd93a0
    static int32 BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, bool));
    // XP2 declaration 0x2cd9480
    static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::AllianceTypes>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::AllianceTypes));
    // XP2 declaration 0x2cd95d0
    static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes));
    // XP2 declaration 0x2cd9710
    static int32 BasicLuaMethod<GameCore::PlayerTypes, unsigned int, bool>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, unsigned int, bool));
    // XP2 declaration 0x2cd92e0
    static int32 BasicLuaMethod<GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool>(lua_State * L, void (GameCore::Player::Diplomacy::* func)(GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerDistricts */
    /* template argument InstanceType = GameCore::Player::Districts */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Districts::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Districts::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerEras, GameCore::Player::Eras>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerEras, GameCore::Player::Eras> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerEras */
    /* template argument InstanceType = GameCore::Player::Eras */
protected:
    // XP2 declaration 0x2cd9d40
    static int32 BasicLuaMethod<GameCore::EraTypes>(lua_State * L, GameCore::EraTypes (GameCore::Player::Eras::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Eras::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Eras::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerGovernors */
    /* template argument InstanceType = GameCore::Player::Governors */
protected:
    // XP2 declaration 0x2cd9f20
    static int32 BasicLuaMethod<const int>(lua_State * L, const int (GameCore::Player::Governors::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Governors::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Governors::*)());
    // XP2 declaration 0x2cda060
    static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Player::Governors::* func)(int));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerGreatPeoplePoints, GameCore::Player::GreatPeoplePoints> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerGreatPeoplePoints */
    /* template argument InstanceType = GameCore::Player::GreatPeoplePoints */
protected:
    // XP2 declaration 0x2cda3a0
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::GreatPersonClassTypes>(lua_State * L, FixedPointT<8> (GameCore::Player::GreatPeoplePoints::* func)(GameCore::GreatPersonClassTypes) const);
    // XP2 declaration 0x2cda430
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::GreatPersonClassTypes>(lua_State * L, FixedPointT<8> (GameCore::Player::GreatPeoplePoints::* func)(GameCore::GreatPersonClassTypes));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::GreatPeoplePoints::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::GreatPeoplePoints::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerInfluence, GameCore::Player::Influence> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerInfluence */
    /* template argument InstanceType = GameCore::Player::Influence */
protected:
    // XP2 declaration 0x2cda8c0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Player::Influence::* func)() const);
    // XP2 declaration 0x2cda910
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Influence::* func)() const);
    // XP2 declaration 0x2cda970
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Influence::* func)() const);
    // XP2 declaration 0x2cdaa30
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Player::Influence::* func)() const);
    // XP2 declaration 0x2cdaa80
    static int32 BasicLuaMethod<int, GameCore::PlayerTypes>(lua_State * L, int (GameCore::Player::Influence::* func)(GameCore::PlayerTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Influence::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Influence::*)());
    // XP2 declaration 0x2cda9c0
    static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Player::Influence::* func)(int));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerReligion, GameCore::Player::Religion> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerReligion */
    /* template argument InstanceType = GameCore::Player::Religion */
protected:
    // XP2 declaration 0x2cdc0a0
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Religion::* func)() const);
    // XP2 declaration 0x2cdc180
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Player::Religion::* func)() const);
    // XP2 declaration 0x2cdc1d0
    static int32 BasicLuaMethod<GameCore::BeliefTypes>(lua_State * L, GameCore::BeliefTypes (GameCore::Player::Religion::* func)() const);
    // XP2 declaration 0x2cdc290
    static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::Player::Religion::* func)() const);
    // XP2 declaration 0x2cdc220
    static int32 BasicLuaMethod<bool, bool>(lua_State * L, bool (GameCore::Player::Religion::* func)(bool) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Religion::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Religion::*)());
    // XP2 declaration 0x2cdc100
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, void (GameCore::Player::Religion::* func)(FixedPointT<8>));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerTrade */
    /* template argument InstanceType = GameCore::Player::Trade */
protected:
    // XP2 declaration 0x2cdda20
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Trade::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Trade::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Trade::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IUnit, GameCore::Unit::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IUnit, GameCore::Unit::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IUnit */
    /* template argument InstanceType = GameCore::Unit::Instance */
protected:
    // XP2 declaration 0x2ce3980
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Unit::Instance::* func)() const);
    // XP2 declaration 0x2ce3890
    static int32 BasicLuaMethod<bool, FixedPointT<8> >(lua_State * L, bool (GameCore::Unit::Instance::* func)(FixedPointT<8>));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::Instance::*)());
    // XP2 declaration 0x2ce3920
    static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Unit::Instance::* func)(int));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IUnitAbility */
    /* template argument InstanceType = GameCore::Unit::Instance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IUnitExperience, GameCore::Unit::Experience> {
private:
    /* template argument Derived = GameCore::Lua::IUnitExperience */
    /* template argument InstanceType = GameCore::Unit::Experience */
protected:
    // XP2 declaration 0x2ce4400
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Unit::Experience::* func)() const);
    // XP2 declaration 0x2ce4610
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Unit::Experience::* func)() const);
    // XP2 declaration 0x2ce4530
    static int32 BasicLuaMethod<bool, GameCore::UnitPromotionTypes>(lua_State * L, bool (GameCore::Unit::Experience::* func)(GameCore::UnitPromotionTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::Experience::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::Experience::*)());
    // XP2 declaration 0x2ce4450
    static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Unit::Experience::* func)(int));
    // XP2 declaration 0x2ce44c0
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Unit::Experience::* func)(bool));
    // XP2 declaration 0x2ce45b0
    static int32 BasicLuaMethod<GameCore::UnitPromotionTypes>(lua_State * L, void (GameCore::Unit::Experience::* func)(GameCore::UnitPromotionTypes));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IUnitGreatPerson, GameCore::Unit::GreatPerson> {
private:
    /* template argument Derived = GameCore::Lua::IUnitGreatPerson */
    /* template argument InstanceType = GameCore::Unit::GreatPerson */
protected:
    // XP2 declaration 0x2ce48c0
    static int32 BasicLuaMethod<GameCore::GreatPersonIndividualTypes>(lua_State * L, GameCore::GreatPersonIndividualTypes (GameCore::Unit::GreatPerson::* func)() const);
    // XP2 declaration 0x2ce4910
    static int32 BasicLuaMethod<GameCore::GreatPersonClassTypes>(lua_State * L, GameCore::GreatPersonClassTypes (GameCore::Unit::GreatPerson::* func)() const);
    // XP2 declaration 0x2ce4960
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Unit::GreatPerson::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::GreatPerson::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::GreatPerson::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IUnitReligion, GameCore::Unit::Religion> {
private:
    /* template argument Derived = GameCore::Lua::IUnitReligion */
    /* template argument InstanceType = GameCore::Unit::Religion */
protected:
    // XP2 declaration 0x2ce61e0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Unit::Religion::* func)() const);
    // XP2 declaration 0x2ce62b0
    static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, GameCore::ReligionTypes (GameCore::Unit::Religion::* func)() const);
    // XP2 declaration 0x2ce6300
    static int32 BasicLuaMethod<GameCore::YieldTypes>(lua_State * L, GameCore::YieldTypes (GameCore::Unit::Religion::* func)() const);
    // XP2 declaration 0x2ce6410
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Unit::Religion::* func)() const);
    // XP2 declaration 0x2ce64d0
    static int32 BasicLuaMethod<GameCore::RelicSource>(lua_State * L, GameCore::RelicSource (GameCore::Unit::Religion::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::Religion::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::Religion::*)());
    // XP2 declaration 0x2ce6230
    static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Unit::Religion::* func)(int));
    // XP2 declaration 0x2ce6370
    static int32 BasicLuaMethod<GameCore::YieldTypes>(lua_State * L, void (GameCore::Unit::Religion::* func)(GameCore::YieldTypes));
    // XP2 declaration 0x2ce6470
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::Unit::Religion::* func)(bool));
    // XP2 declaration 0x2ce6530
    static int32 BasicLuaMethod<GameCore::RelicSource>(lua_State * L, void (GameCore::Unit::Religion::* func)(GameCore::RelicSource));
};
}
#endif // XP2 scaffold
