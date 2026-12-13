#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ICityPower, GameCore::Cache::City::Power> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityPower */
    /* template argument InstanceType = GameCore::Cache::City::Power */
protected:
    // XP2 declaration 0x277ebf0
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::City::Power::* func)() const);
    // XP2 declaration 0x277ed00
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::City::Power::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Power::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::City::Power::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameEconomicManager */
    /* template argument InstanceType = GameCore::Cache::Game::Economic::Manager */
protected:
    // XP2 declaration 0x278c510
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Game::Economic::Manager::* func)(GameCore::PlayerTypes) const);
    // XP2 declaration 0x278c470
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::ResourceTypes>(lua_State * L, bool (GameCore::Cache::Game::Economic::Manager::* func)(GameCore::PlayerTypes, GameCore::ResourceTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Economic::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Economic::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameFalloutManager */
    /* template argument InstanceType = GameCore::Cache::Game::Fallout::Manager */
protected:
    // XP2 declaration 0x2786a60
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::Fallout::Manager::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Fallout::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Fallout::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameGossipManager */
    /* template argument InstanceType = GameCore::Cache::Game::Gossip::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Gossip::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Gossip::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameHistoryManager */
    /* template argument InstanceType = GameCore::Cache::Game::History::Manager */
protected:
    // XP2 declaration 0x2792b80
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Game::History::Manager::* func)() const);
    // XP2 declaration 0x2792af0
    static int32 BasicLuaMethod<GameCore::MomentTypes, int>(lua_State * L, GameCore::MomentTypes (GameCore::Cache::Game::History::Manager::* func)(int) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::History::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::History::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameNationalParks */
    /* template argument InstanceType = GameCore::Cache::Game::NationalParks */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::NationalParks::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::NationalParks::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IGameTechs, GameCore::Cache::Game::Techs> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameTechs */
    /* template argument InstanceType = GameCore::Cache::Game::Techs */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Techs::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Game::Techs::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayer */
    /* template argument InstanceType = GameCore::Lua::PlayerReference */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Lua::PlayerReference::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Lua::PlayerReference::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerManager, GameCore::Cache::Player::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerManager */
    /* template argument InstanceType = GameCore::Cache::Player::Manager */
protected:
    // XP2 declaration 0x27a6520
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Manager::* func)() const);
    // XP2 declaration 0x27a65b0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Manager::* func)(GameCore::PlayerTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerResources */
    /* template argument InstanceType = GameCore::Cache::Player::Resources */
protected:
    // XP2 declaration 0x27a7a40
    static int32 BasicLuaMethod<bool, GameCore::ResourceTypes>(lua_State * L, bool (GameCore::Cache::Player::Resources::* func)(GameCore::ResourceTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Resources::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Resources::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerStats */
    /* template argument InstanceType = GameCore::Cache::Player::Stats */
protected:
    // XP2 declaration 0x27a7ed0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Stats::* func)() const);
    // XP2 declaration 0x27a8090
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Stats::* func)() const);
    // XP2 declaration 0x27a80f0
    static int32 BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Stats::* func)() const);
    // XP2 declaration 0x27a8000
    static int32 BasicLuaMethod<int, GameCore::ProjectTypes>(lua_State * L, int (GameCore::Cache::Player::Stats::* func)(GameCore::ProjectTypes) const);
    // XP2 declaration 0x27a8170
    static int32 BasicLuaMethod<int, GameCore::BuildingTypes>(lua_State * L, int (GameCore::Cache::Player::Stats::* func)(GameCore::BuildingTypes) const);
    // XP2 declaration 0x28142c0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes>(lua_State * L, bool (GameCore::Cache::Player::Stats::* func)(GameCore::PlayerTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Stats::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Stats::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerTechs */
    /* template argument InstanceType = GameCore::Cache::Player::Techs */
protected:
    // XP2 declaration 0x27a8b80
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Techs::* func)() const);
    // XP2 declaration 0x27a8c00
    static int32 BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Techs::* func)() const);
    // XP2 declaration 0x27a8d00
    static int32 BasicLuaMethod<GameCore::TechTypes>(lua_State * L, GameCore::TechTypes (GameCore::Cache::Player::Techs::* func)() const);
    // XP2 declaration 0x27a8c80
    static int32 BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Cache::Player::Techs::* func)(GameCore::TechTypes) const);
    // XP2 declaration 0x27a8d60
    static int32 BasicLuaMethod<int, GameCore::TechTypes>(lua_State * L, int (GameCore::Cache::Player::Techs::* func)(GameCore::TechTypes) const);
    // XP2 declaration 0x27a8dd0
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::TechTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Techs::* func)(GameCore::TechTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Techs::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Techs::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerTreasury */
    /* template argument InstanceType = GameCore::Cache::Player::Treasury */
protected:
    // XP2 declaration 0x27a97b0
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Cache::Player::Treasury::* func)() const);
    // XP2 declaration 0x27a9810
    static int32 BasicLuaMethod<std::__1::basic_string<char> >(lua_State * L, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > (GameCore::Cache::Player::Treasury::* func)() const);
    // XP2 declaration 0x27a9890
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Player::Treasury::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Treasury::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Treasury::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerUnits */
    /* template argument InstanceType = GameCore::Cache::Player::Units */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Units::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::Units::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerVisibility */
    /* template argument InstanceType = GameCore::Lua::PlayerReference */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Lua::PlayerReference::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Lua::PlayerReference::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerVisibilityManager, GameCore::Cache::Map::Player::Visibility::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerVisibilityManager */
    /* template argument InstanceType = GameCore::Cache::Map::Player::Visibility::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Map::Player::Visibility::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Map::Player::Visibility::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerWMDs */
    /* template argument InstanceType = GameCore::Cache::Player::WMDs */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::WMDs::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Player::WMDs::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IQuestsManager */
    /* template argument InstanceType = GameCore::Cache::Quests::Manager */
protected:
    // XP2 declaration 0x27ab280
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes>(lua_State * L, bool (GameCore::Cache::Quests::Manager::* func)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Quests::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Quests::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ITradeManager */
    /* template argument InstanceType = GameCore::Cache::Trade::Manager */
protected:
    // XP2 declaration 0x27acc00
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::YieldTypes) const);
    // XP2 declaration 0x27ac8b0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes>(lua_State * L, bool (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ResourceTypes) const);
    // XP2 declaration 0x27ac980
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes) const);
    // XP2 declaration 0x27acb30
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::ReligionTypes) const);
    // XP2 declaration 0x27aca50
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes>(lua_State * L, FixedPointT<8> (GameCore::Cache::Trade::Manager::* func)(GameCore::PlayerTypes, int, GameCore::PlayerTypes, int, GameCore::YieldTypes, GameCore::ResourceTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Trade::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Trade::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IUnitManager, GameCore::Cache::Unit::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitManager */
    /* template argument InstanceType = GameCore::Cache::Unit::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitRockBand */
    /* template argument InstanceType = GameCore::Cache::Unit::RockBand */
protected:
    // XP2 declaration 0x27b4850
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Cache::Unit::RockBand::* func)() const);
    // XP2 declaration 0x27b48a0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Cache::Unit::RockBand::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::RockBand::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Unit::RockBand::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IUnits, GameCore::Cache::Map::UnitContainer> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnits */
    /* template argument InstanceType = GameCore::Cache::Map::UnitContainer */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Map::UnitContainer::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Map::UnitContainer::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Cache::Lua::IWorldCongress, GameCore::Cache::Congress::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IWorldCongress */
    /* template argument InstanceType = GameCore::Cache::Congress::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Congress::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Cache::Congress::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IAiMilitary, GameCore::AI::Military> {
private:
    /* template argument Derived = GameCore::Lua::IAiMilitary */
    /* template argument InstanceType = GameCore::AI::Military */
protected:
    // XP2 declaration 0x2c9ff70
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::AI::Military::* func)() const);
    // XP2 declaration 0x2c9fc70
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS>(lua_State * L, bool (GameCore::AI::Military::* func)(GameCore::PlayerTypes, bool, int, GameCore::AI::Operation::OPERATION_POINTS) const);
    // XP2 declaration 0x2ca00e0
    static int32 BasicLuaMethod<unsigned int, const char *, GameCore::PlayerTypes>(lua_State * L, unsigned int (GameCore::AI::Military::* func)(const char *, GameCore::PlayerTypes));
    // XP2 declaration 0x2ca0020
    static int32 BasicLuaMethod<unsigned int, const char *, GameCore::PlayerTypes, int, int>(lua_State * L, unsigned int (GameCore::AI::Military::* func)(const char *, GameCore::PlayerTypes, int, int));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::AI::Military::*)() const);
    // XP2 declaration 0x2ca02d0
    static int32 BasicLuaMethod(lua_State * L, void (GameCore::AI::Military::* func)());
    // XP2 declaration 0x2c9fea0
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::AI::Military::* func)(bool));
    // XP2 declaration 0x2c9ffc0
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, void (GameCore::AI::Military::* func)(GameCore::PlayerTypes));
    // XP2 declaration 0x2ca0200
    static int32 BasicLuaMethod<unsigned int>(lua_State * L, void (GameCore::AI::Military::* func)(unsigned int));
    // XP2 declaration 0x2c9fe30
    static int32 BasicLuaMethod<GameCore::PlayerTypes, bool>(lua_State * L, void (GameCore::AI::Military::* func)(GameCore::PlayerTypes, bool));
    // XP2 declaration 0x2ca0260
    static int32 BasicLuaMethod<unsigned int, unsigned int>(lua_State * L, void (GameCore::AI::Military::* func)(unsigned int, unsigned int));
    // XP2 declaration 0x2ca0160
    static int32 BasicLuaMethod<unsigned int, int, int>(lua_State * L, void (GameCore::AI::Military::* func)(unsigned int, int, int));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IAiReligious, GameCore::AI::Religious>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IAiReligious, GameCore::AI::Religious> {
private:
    /* template argument Derived = GameCore::Lua::IAiReligious */
    /* template argument InstanceType = GameCore::AI::Religious */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::AI::Religious::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::AI::Religious::*)());
    // XP2 declaration 0x2ca0380
    static int32 BasicLuaMethod<GameCore::ReligionTypes>(lua_State * L, void (GameCore::AI::Religious::* func)(GameCore::ReligionTypes));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IAutoplayManager, GameCore::Game::Autoplay::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IAutoplayManager */
    /* template argument InstanceType = GameCore::Game::Autoplay::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Autoplay::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Autoplay::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IBarbarianTribes */
    /* template argument InstanceType = GameCore::Barbarian::Manager */
protected:
    // XP2 declaration 0x2ca0910
    static int32 BasicLuaMethod<int, GameCore::BarbarianTribeTypes, int>(lua_State * L, int (GameCore::Barbarian::Manager::* func)(GameCore::BarbarianTribeTypes, int));
    // XP2 declaration 0x2ca0aa0
    static int32 BasicLuaMethod<int, GameCore::BarbarianNameTypes, int>(lua_State * L, int (GameCore::Barbarian::Manager::* func)(GameCore::BarbarianNameTypes, int));
    // XP2 declaration 0x2ca0c00
    static int32 BasicLuaMethod<bool, int, const char *, GameCore::PlayerTypes, unsigned int>(lua_State * L, bool (GameCore::Barbarian::Manager::* func)(int, const char *, GameCore::PlayerTypes, unsigned int));
    // XP2 declaration 0x2ca0b30
    static int32 BasicLuaMethod<bool, int, const char *, int, int, int>(lua_State * L, bool (GameCore::Barbarian::Manager::* func)(int, const char *, int, int, int));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Barbarian::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Barbarian::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager> {
private:
    /* template argument Derived = GameCore::Lua::ICityManager */
    /* template argument InstanceType = GameCore::City::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::City::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ICombatManager, GameCore::Combat::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ICombatManager, GameCore::Combat::Manager> {
private:
    /* template argument Derived = GameCore::Lua::ICombatManager */
    /* template argument InstanceType = GameCore::Combat::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Combat::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Combat::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IDealManager, GameCore::Diplomacy::Deal::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IDealManager */
    /* template argument InstanceType = GameCore::Diplomacy::Deal::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Diplomacy::Deal::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Diplomacy::Deal::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameCapabilities, GameCore::Game::Capabilities::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IGameCapabilities */
    /* template argument InstanceType = GameCore::Game::Capabilities::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Capabilities::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Capabilities::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameClimate, GameCore::Game::Climate::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IGameClimate */
    /* template argument InstanceType = GameCore::Game::Climate::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Climate::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Climate::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IGameFalloutManager */
    /* template argument InstanceType = GameCore::Game::Fallout::Manager */
protected:
    // XP2 declaration 0x2ceb0c0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Game::Fallout::Manager::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Fallout::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::Fallout::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IGameRandomEvents, GameCore::Game::RandomEvents> {
private:
    /* template argument Derived = GameCore::Lua::IGameRandomEvents */
    /* template argument InstanceType = GameCore::Game::RandomEvents */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::RandomEvents::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Game::RandomEvents::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapFeature, GameCore::Map::Plot::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IMapFeature */
    /* template argument InstanceType = GameCore::Map::Plot::Instance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Plot::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Plot::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapFeatureManager, GameCore::Map::Feature::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IMapFeatureManager */
    /* template argument InstanceType = GameCore::Map::Feature::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Feature::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Feature::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapPlot, GameCore::Map::Plot::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IMapPlot */
    /* template argument InstanceType = GameCore::Map::Plot::Instance */
protected:
    // XP2 declaration 0x2cc9c60
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Map::Plot::Instance::* func)() const);
    // XP2 declaration 0x2cc9d60
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Map::Plot::Instance::* func)() const);
    // XP2 declaration 0x2cc9db0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)() const);
    // XP2 declaration 0x2cc9f40
    static int32 BasicLuaMethod<GameCore::FlowDirectionTypes>(lua_State * L, GameCore::FlowDirectionTypes (GameCore::Map::Plot::Instance::* func)() const);
    // XP2 declaration 0x2cca010
    static int32 BasicLuaMethod<GameCore::RouteTypes>(lua_State * L, GameCore::RouteTypes (GameCore::Map::Plot::Instance::* func)() const);
    // XP2 declaration 0x2cca070
    static int32 BasicLuaMethod<GameCore::ImprovementTypes>(lua_State * L, GameCore::ImprovementTypes (GameCore::Map::Plot::Instance::* func)() const);
    // XP2 declaration 0x2cc9ec0
    static int32 BasicLuaMethod<bool, GameCore::DirectionTypes>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(GameCore::DirectionTypes) const);
    // XP2 declaration 0x2cc9fa0
    static int32 BasicLuaMethod<bool, int>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(int) const);
    // XP2 declaration 0x2cc9cb0
    static int32 BasicLuaMethod<bool, int, int>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(int, int) const);
    // XP2 declaration 0x2cca0d0
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, bool>(lua_State * L, bool (GameCore::Map::Plot::Instance::* func)(GameCore::PlayerTypes, bool) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Plot::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Plot::Instance::*)());
    // XP2 declaration 0x2cc98c0
    static int32 BasicLuaMethod<GameCore::PlayerTypes, unsigned int>(lua_State * L, void (GameCore::Map::Plot::Instance::* func)(GameCore::PlayerTypes, unsigned int));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapRiverManager, GameCore::Map::River::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IMapRiverManager */
    /* template argument InstanceType = GameCore::Map::River::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::River::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::River::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapRoutes, GameCore::Map::Route::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IMapRoutes */
    /* template argument InstanceType = GameCore::Map::Route::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Route::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Route::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapStartPositioner, GameCore::Map::StartPositioner> {
private:
    /* template argument Derived = GameCore::Lua::IMapStartPositioner */
    /* template argument InstanceType = GameCore::Map::StartPositioner */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::StartPositioner::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::StartPositioner::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapTerrainManager, GameCore::Map::Terrain::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IMapTerrainManager */
    /* template argument InstanceType = GameCore::Map::Terrain::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Terrain::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Terrain::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IMapTerritory, GameCore::Map::Territory::Instance> {
private:
    /* template argument Derived = GameCore::Lua::IMapTerritory */
    /* template argument InstanceType = GameCore::Map::Territory::Instance */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Territory::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Territory::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance> {
private:
    /* template argument Derived = GameCore::Lua::INotificationInstance */
    /* template argument InstanceType = GameCore::Reporting::Notification::Instance */
protected:
    // XP2 declaration 0x2cd0370
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Reporting::Notification::Instance::* func)() const);
    // XP2 declaration 0x2cd03c0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Reporting::Notification::Instance::* func)() const);
    // XP2 declaration 0x2cd0430
    static int32 BasicLuaMethod<GameCore::EndTurnBlockingTypes>(lua_State * L, GameCore::EndTurnBlockingTypes (GameCore::Reporting::Notification::Instance::* func)() const);
    // XP2 declaration 0x2cd04a0
    static int32 BasicLuaMethod<GameCore::Notifications::Group::Types>(lua_State * L, GameCore::Notifications::Group::Types (GameCore::Reporting::Notification::Instance::* func)() const);
    // XP2 declaration 0x2cd0510
    static int32 BasicLuaMethod<GameCore::PlayerTypes>(lua_State * L, GameCore::PlayerTypes (GameCore::Reporting::Notification::Instance::* func)() const);
    // XP2 declaration 0x2cd0570
    static int32 BasicLuaMethod<GameCore::Notifications::Severity::Types>(lua_State * L, GameCore::Notifications::Severity::Types (GameCore::Reporting::Notification::Instance::* func)() const);
    // XP2 declaration 0x2cd05e0
    static int32 BasicLuaMethod<GameCore::Notifications::Types>(lua_State * L, GameCore::Notifications::Types (GameCore::Reporting::Notification::Instance::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Reporting::Notification::Instance::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Reporting::Notification::Instance::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::INotificationManager, GameCore::Reporting::Notification::Manager> {
private:
    /* template argument Derived = GameCore::Lua::INotificationManager */
    /* template argument InstanceType = GameCore::Reporting::Notification::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Reporting::Notification::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Reporting::Notification::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference> {
private:
    /* template argument Derived = GameCore::Lua::IPlayer */
    /* template argument InstanceType = GameCore::Lua::PlayerReference */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Lua::PlayerReference::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Lua::PlayerReference::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerManager, GameCore::Player::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerManager */
    /* template argument InstanceType = GameCore::Player::Manager */
protected:
    // XP2 declaration 0x2cdbbb0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Manager::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerResources */
    /* template argument InstanceType = GameCore::Player::Resources */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Resources::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Resources::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerStats */
    /* template argument InstanceType = GameCore::Player::Stats */
protected:
    // XP2 declaration 0x2cdcb80
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Stats::* func)() const);
    // XP2 declaration 0x2cdcb00
    static int32 BasicLuaMethod<int, GameCore::ReligionTypes>(lua_State * L, int (GameCore::Player::Stats::* func)(GameCore::ReligionTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Stats::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Stats::*)());
    // XP2 declaration 0x2cdcbd0
    static int32 BasicLuaMethod<int>(lua_State * L, void (GameCore::Player::Stats::* func)(int));
    // XP2 declaration 0x2cebbf0
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, void (GameCore::Player::Stats::* func)(FixedPointT<8>));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerTechs, GameCore::Player::Techs> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerTechs */
    /* template argument InstanceType = GameCore::Player::Techs */
protected:
    // XP2 declaration 0x2cdd410
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Techs::* func)() const);
    // XP2 declaration 0x2cdd4f0
    static int32 BasicLuaMethod<GameCore::TechTypes>(lua_State * L, GameCore::TechTypes (GameCore::Player::Techs::* func)() const);
    // XP2 declaration 0x2cdd540
    static int32 BasicLuaMethod<int, GameCore::TechTypes>(lua_State * L, int (GameCore::Player::Techs::* func)(GameCore::TechTypes) const);
    // XP2 declaration 0x2cdd5b0
    static int32 BasicLuaMethod<FixedPointT<8>, GameCore::TechTypes>(lua_State * L, FixedPointT<8> (GameCore::Player::Techs::* func)(GameCore::TechTypes) const);
    // XP2 declaration 0x2cdd630
    static int32 BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Player::Techs::* func)(GameCore::TechTypes) const);
    // XP2 declaration 0x2cdd470
    static int32 BasicLuaMethod<bool, GameCore::TechTypes>(lua_State * L, bool (GameCore::Player::Techs::* func)(GameCore::TechTypes));
    // XP2 declaration 0x2cdd870
    static int32 BasicLuaMethod<bool, FixedPointT<8> >(lua_State * L, bool (GameCore::Player::Techs::* func)(FixedPointT<8>));
    // XP2 declaration 0x2cdd7e0
    static int32 BasicLuaMethod<bool, GameCore::TechTypes, FixedPointT<8> >(lua_State * L, bool (GameCore::Player::Techs::* func)(GameCore::TechTypes, FixedPointT<8>));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Techs::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Techs::*)());
    // XP2 declaration 0x2cdd780
    static int32 BasicLuaMethod<GameCore::TechTypes>(lua_State * L, void (GameCore::Player::Techs::* func)(GameCore::TechTypes));
    // XP2 declaration 0x2cdd6a0
    static int32 BasicLuaMethod<GameCore::TechTypes, bool>(lua_State * L, void (GameCore::Player::Techs::* func)(GameCore::TechTypes, bool));
    // XP2 declaration 0x2cdd710
    static int32 BasicLuaMethod<GameCore::TechTypes, GameCore::BoostSource>(lua_State * L, void (GameCore::Player::Techs::* func)(GameCore::TechTypes, GameCore::BoostSource));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerTreasury, GameCore::Player::Treasury> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerTreasury */
    /* template argument InstanceType = GameCore::Player::Treasury */
protected:
    // XP2 declaration 0x2cddf20
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, FixedPointT<8> (GameCore::Player::Treasury::* func)() const);
    // XP2 declaration 0x2cde000
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Player::Treasury::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Treasury::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Treasury::*)());
    // XP2 declaration 0x2cddf80
    static int32 BasicLuaMethod<FixedPointT<8> >(lua_State * L, void (GameCore::Player::Treasury::* func)(FixedPointT<8>));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerUnits, GameCore::Player::Units> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerUnits */
    /* template argument InstanceType = GameCore::Player::Units */
protected:
    // XP2 declaration 0x2cde5d0
    static int32 BasicLuaMethod<bool, GameCore::UnitTypes>(lua_State * L, bool (GameCore::Player::Units::* func)(GameCore::UnitTypes) const);
    // XP2 declaration 0x2cde6c0
    static int32 BasicLuaMethod<int, GameCore::UnitTypes>(lua_State * L, int (GameCore::Player::Units::* func)(GameCore::UnitTypes));
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::Units::*)() const);
    // XP2 declaration 0x2cde730
    static int32 BasicLuaMethod(lua_State * L, void (GameCore::Player::Units::* func)());
    // XP2 declaration 0x2cde650
    static int32 BasicLuaMethod<GameCore::UnitTypes, bool>(lua_State * L, void (GameCore::Player::Units::* func)(GameCore::UnitTypes, bool));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerVisibility */
    /* template argument InstanceType = GameCore::Lua::PlayerReference */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Lua::PlayerReference::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Lua::PlayerReference::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerVisibilityManager, GameCore::Map::Player::Visibility::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerVisibilityManager */
    /* template argument InstanceType = GameCore::Map::Player::Visibility::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Player::Visibility::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::Player::Visibility::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IPlayerWMDs, GameCore::Player::WMDs> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerWMDs */
    /* template argument InstanceType = GameCore::Player::WMDs */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::WMDs::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Player::WMDs::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IQuestsManager, GameCore::Quests::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IQuestsManager */
    /* template argument InstanceType = GameCore::Quests::Manager */
protected:
    // XP2 declaration 0x2cdf670
    static int32 BasicLuaMethod<bool, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes>(lua_State * L, bool (GameCore::Quests::Manager::* func)(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::QuestTypes) const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Quests::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Quests::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ITradeManager, GameCore::Trade::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ITradeManager, GameCore::Trade::Manager> {
private:
    /* template argument Derived = GameCore::Lua::ITradeManager */
    /* template argument InstanceType = GameCore::Trade::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Trade::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Trade::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager> {
private:
    /* template argument Derived = GameCore::Lua::ITunerManager */
    /* template argument InstanceType = GameCore::Tuner::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Tuner::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Tuner::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitManager, GameCore::Unit::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IUnitManager, GameCore::Unit::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IUnitManager */
    /* template argument InstanceType = GameCore::Unit::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand> {
private:
    /* template argument Derived = GameCore::Lua::IUnitRockBand */
    /* template argument InstanceType = GameCore::Unit::RockBand */
protected:
    // XP2 declaration 0x2ce66c0
    static int32 BasicLuaMethod<int>(lua_State * L, int (GameCore::Unit::RockBand::* func)() const);
    // XP2 declaration 0x2ce6800
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::Unit::RockBand::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::RockBand::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Unit::RockBand::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IUnits, GameCore::Map::UnitContainer>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IUnits, GameCore::Map::UnitContainer> {
private:
    /* template argument Derived = GameCore::Lua::IUnits */
    /* template argument InstanceType = GameCore::Map::UnitContainer */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::UnitContainer::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::Map::UnitContainer::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IWorldBuilderCityManager, GameCore::WorldBuilder::City::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IWorldBuilderCityManager */
    /* template argument InstanceType = GameCore::WorldBuilder::City::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::City::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::City::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IWorldBuilderConfigurationManager */
    /* template argument InstanceType = GameCore::WorldBuilder::Configuration::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Configuration::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Configuration::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IWorldBuilderManager, GameCore::WorldBuilder::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IWorldBuilderManager */
    /* template argument InstanceType = GameCore::WorldBuilder::Manager */
protected:
    // XP2 declaration 0x2d42110
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::WorldBuilder::Manager::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Manager::*)());
    // XP2 declaration 0x2d42150
    static int32 BasicLuaMethod<bool>(lua_State * L, void (GameCore::WorldBuilder::Manager::* func)(bool));
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IWorldBuilderManager_Inactive */
    /* template argument InstanceType = GameCore::WorldBuilder::Manager */
protected:
    // XP2 declaration 0x2d421c0
    static int32 BasicLuaMethod<bool>(lua_State * L, bool (GameCore::WorldBuilder::Manager::* func)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IWorldBuilderMapManager, GameCore::WorldBuilder::Map::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IWorldBuilderMapManager */
    /* template argument InstanceType = GameCore::WorldBuilder::Map::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Map::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Map::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IWorldBuilderModManager */
    /* template argument InstanceType = GameCore::WorldBuilder::Mod::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Mod::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Mod::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IWorldBuilderPlayerManager, GameCore::WorldBuilder::Player::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IWorldBuilderPlayerManager */
    /* template argument InstanceType = GameCore::WorldBuilder::Player::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Player::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Player::Manager::*)());
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::MethodWrapper<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager>
namespace GameCore::Lua {
class MethodWrapper<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IWorldBuilderUnitManager */
    /* template argument InstanceType = GameCore::WorldBuilder::Unit::Manager */
protected:
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Unit::Manager::*)() const);
    // No separate body
    static int32 BasicLuaMethod(lua_State *, void (GameCore::WorldBuilder::Unit::Manager::*)());
};
}
#endif // XP2 scaffold
