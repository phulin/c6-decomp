#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/MethodWrapper.hpp"

namespace xp2::GameCore::Lua {

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild">> {
protected:
    // XP2 declaration 0x276d540
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x276d560
    // DWARF: static GameCore::Cache::AI::CityBuild * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::AI::CityBuild * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2773570
    // DWARF: static void Push(lua_State * L, GameCore::Cache::AI::CityBuild * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::AI::CityBuild * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IAiCityBuild, std::__1::default_delete<GameCore::Cache::Lua::IAiCityBuild> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic">> {
protected:
    // XP2 declaration 0x276e360
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x276e3d0
    // DWARF: static GameCore::Cache::AI::Diplomatic * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::AI::Diplomatic * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x276e550
    static const int GetStartingArgIndex();
    // XP2 declaration 0x279c360
    // DWARF: static void Push(lua_State * L, GameCore::Cache::AI::Diplomatic * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::AI::Diplomatic * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IAiDiplomacy, std::__1::default_delete<GameCore::Cache::Lua::IAiDiplomacy> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic">> {
protected:
    // XP2 declaration 0x276ede0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x276edf0
    // DWARF: static GameCore::Cache::AI::GrandStrategic * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::AI::GrandStrategic * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x279c5d0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::AI::GrandStrategic * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::AI::GrandStrategic * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IAiGrandStrategic, std::__1::default_delete<GameCore::Cache::Lua::IAiGrandStrategic> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager">> {
protected:
    // XP2 declaration 0x276f580
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x276f640
    // DWARF: static GameCore::Cache::Barbarian::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Barbarian::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x276fa90
    static const int GetStartingArgIndex();
    // XP2 declaration 0x27899d0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Barbarian::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Barbarian::Manager * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IBarbarians, std::__1::default_delete<GameCore::Cache::Lua::IBarbarians> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance">> {
public:
    // XP2 declaration 0x2770c70
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::Instance * pkType);
protected:
    // XP2 declaration 0x2771d40
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2771e20
    // DWARF: static GameCore::Cache::City::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICity, std::__1::default_delete<GameCore::Cache::Lua::ICity> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue">> {
public:
    // XP2 declaration 0x2772180
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::BuildQueue * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::BuildQueue * pkType);
protected:
    // XP2 declaration 0x27753b0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27753c0
    // DWARF: static GameCore::Cache::City::BuildQueue * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::BuildQueue * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityBuildQueue, std::__1::default_delete<GameCore::Cache::Lua::ICityBuildQueue> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings">> {
public:
    // XP2 declaration 0x2771f00
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::Buildings * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::Buildings * pkType);
protected:
    // XP2 declaration 0x2776080
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2776140
    // DWARF: static GameCore::Cache::City::Buildings * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::Buildings * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2776290
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityBuildings, std::__1::default_delete<GameCore::Cache::Lua::ICityBuildings> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens">> {
public:
    // XP2 declaration 0x2772400
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::Citizens * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::Citizens * pkType);
protected:
    // XP2 declaration 0x2776900
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2776930
    // DWARF: static GameCore::Cache::City::Citizens * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::Citizens * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2776a80
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityCitizens, std::__1::default_delete<GameCore::Cache::Lua::ICityCitizens> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity">> {
protected:
    // XP2 declaration 0x2779390
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2779430
    // DWARF: static GameCore::Cache::City::CulturalIdentity * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::CulturalIdentity * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x280db50
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::CulturalIdentity * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::CulturalIdentity * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityCulturalIdentity, std::__1::default_delete<GameCore::Cache::Lua::ICityCulturalIdentity> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture">> {
public:
    // XP2 declaration 0x2772df0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::Culture * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::Culture * pkType);
protected:
    // XP2 declaration 0x2779e70
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2779ee0
    // DWARF: static GameCore::Cache::City::Culture * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::Culture * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityCulture, std::__1::default_delete<GameCore::Cache::Lua::ICityCulture> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts">> {
public:
    // XP2 declaration 0x2772680
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::Districts * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::Districts * pkType);
protected:
    // XP2 declaration 0x277a5c0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277a620
    // DWARF: static GameCore::Cache::City::Districts * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::Districts * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x277aa40
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityDistricts, std::__1::default_delete<GameCore::Cache::Lua::ICityDistricts> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold">> {
public:
    // XP2 declaration 0x27728f0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::Gold * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::Gold * pkType);
protected:
    // XP2 declaration 0x277af70
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277af80
    // DWARF: static GameCore::Cache::City::Gold * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::Gold * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityGold, std::__1::default_delete<GameCore::Cache::Lua::ICityGold> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth">> {
public:
    // XP2 declaration 0x2772b70
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::Growth * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::Growth * pkType);
protected:
    // XP2 declaration 0x277b7c0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277ba20
    // DWARF: static GameCore::Cache::City::Growth * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::Growth * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityGrowth, std::__1::default_delete<GameCore::Cache::Lua::ICityGrowth> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion">> {
public:
    // XP2 declaration 0x2773070
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::Religion * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::Religion * pkType);
protected:
    // XP2 declaration 0x277f4b0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277f520
    // DWARF: static GameCore::Cache::City::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::Religion * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x277f7c0
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityReligion, std::__1::default_delete<GameCore::Cache::Lua::ICityReligion> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade">> {
public:
    // XP2 declaration 0x27732f0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::City::Trade * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::City::Trade * pkType);
protected:
    // XP2 declaration 0x277fe80
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277feb0
    // DWARF: static GameCore::Cache::City::Trade * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::City::Trade * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2780040
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ICityTrade, std::__1::default_delete<GameCore::Cache::Lua::ICityTrade> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance">> {
public:
    // XP2 declaration 0x277a710
    // DWARF: static void Push(lua_State * L, GameCore::Cache::District::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::District::Instance * pkType);
    // XP2 declaration 0x277c820
    // DWARF: static GameCore::Cache::District::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::District::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
protected:
    // XP2 declaration 0x2781d60
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27821d0
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IDistrict, std::__1::default_delete<GameCore::Cache::Lua::IDistrict> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations">> {
public:
    // XP2 declaration 0x278a150
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::DiplomaticRelations * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::DiplomaticRelations * pkType);
protected:
    // XP2 declaration 0x278bb50
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278bb60
    // DWARF: static GameCore::Cache::Game::DiplomaticRelations * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::DiplomaticRelations * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGameDiplomacy, std::__1::default_delete<GameCore::Cache::Lua::IGameDiplomacy> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager">> {
public:
    // XP2 declaration 0x2789750
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::Economic::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::Economic::Manager * pkType);
protected:
    // XP2 declaration 0x278c320
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278c390
    // DWARF: static GameCore::Cache::Game::Economic::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::Economic::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x278c4f0
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGameEconomicManager, std::__1::default_delete<GameCore::Cache::Lua::IGameEconomicManager> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager">> {
protected:
    // XP2 declaration 0x2786940
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2786960
    // DWARF: static GameCore::Cache::Game::Fallout::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::Fallout::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2789250
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::Fallout::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::Fallout::Manager * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGameFalloutManager, std::__1::default_delete<GameCore::Cache::Lua::IGameFalloutManager> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager">> {
public:
    // XP2 declaration 0x2788fd0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::Gossip::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::Gossip::Manager * pkType);
protected:
    // XP2 declaration 0x278ee80
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278ee90
    // DWARF: static GameCore::Cache::Game::Gossip::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::Gossip::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGameGossipManager, std::__1::default_delete<GameCore::Cache::Lua::IGameGossipManager> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople">> {
public:
    // XP2 declaration 0x2788ad0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::GreatPeople * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::GreatPeople * pkType);
protected:
    // XP2 declaration 0x278f710
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278f780
    // DWARF: static GameCore::Cache::Game::GreatPeople * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::GreatPeople * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x278f900
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGameGreatPeople, std::__1::default_delete<GameCore::Cache::Lua::IGameGreatPeople> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager">> {
public:
    // XP2 declaration 0x27894d0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::HeroesManager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::HeroesManager * pkType);
protected:
    // XP2 declaration 0x278fda0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278fde0
    // DWARF: static GameCore::Cache::Game::HeroesManager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::HeroesManager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x278ff30
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGameHeroesManager, std::__1::default_delete<GameCore::Cache::Lua::IGameHeroesManager> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager">> {
protected:
    // XP2 declaration 0x2791ff0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2792020
    // DWARF: static GameCore::Cache::Game::History::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::History::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2792b60
    static const int GetStartingArgIndex();
    // XP2 declaration 0x280e2f0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::History::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::History::Manager * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGameHistoryManager, std::__1::default_delete<GameCore::Cache::Lua::IGameHistoryManager> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks">> {
public:
    // XP2 declaration 0x2789c50
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::NationalParks * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::NationalParks * pkType);
protected:
    // XP2 declaration 0x2795f40
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2795f50
    // DWARF: static GameCore::Cache::Game::NationalParks * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::NationalParks * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGameNationalParks, std::__1::default_delete<GameCore::Cache::Lua::IGameNationalParks> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion">> {
public:
    // XP2 declaration 0x2789ed0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Game::Religion * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Game::Religion * pkType);
protected:
    // XP2 declaration 0x2796580
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2796600
    // DWARF: static GameCore::Cache::Game::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Game::Religion * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2796780
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGameReligion, std::__1::default_delete<GameCore::Cache::Lua::IGameReligion> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance">> {
protected:
    // XP2 declaration 0x27972d0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2797380
    // DWARF: static GameCore::Cache::Governor::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Governor::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a45a0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Governor::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Governor::Instance * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IGovernor, std::__1::default_delete<GameCore::Cache::Lua::IGovernor> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap">> {
protected:
    // XP2 declaration 0x2797810
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2797820
    // DWARF: static GameCore::Cache::AI::InfluenceMap * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::AI::InfluenceMap * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x279d950
    // DWARF: static void Push(lua_State * L, GameCore::Cache::AI::InfluenceMap * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::AI::InfluenceMap * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IInfluenceMap, std::__1::default_delete<GameCore::Cache::Lua::IInfluenceMap> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots">> {
public:
    // XP2 declaration 0x27990f0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Map::CityPlots * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Map::CityPlots * pkType);
protected:
    // XP2 declaration 0x2799e30
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2799e40
    // DWARF: static GameCore::Cache::Map::CityPlots * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Map::CityPlots * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IMapCityPlots, std::__1::default_delete<GameCore::Cache::Lua::IMapCityPlots> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector">> {
public:
    // XP2 declaration 0x27993f0
    // DWARF: static void Push(lua_State * L, GameCore::Map::ComponentIDFixedVector * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Map::ComponentIDFixedVector * pkType);
protected:
    // XP2 declaration 0x279a240
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x279a250
    // DWARF: static GameCore::Map::ComponentIDFixedVector * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Map::ComponentIDFixedVector * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IMapPlotUnitList, std::__1::default_delete<GameCore::Cache::Lua::IMapPlotUnitList> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference">> {
protected:
    // XP2 declaration 0x279b590
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x279b5d0
    // DWARF: static void Push(lua_State * L, GameCore::Lua::PlayerReference * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Lua::PlayerReference * pkType);
    // XP2 declaration 0x279b840
    // DWARF: static GameCore::Lua::PlayerReference * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Lua::PlayerReference * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayer, std::__1::default_delete<GameCore::Cache::Lua::IPlayer> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities">> {
public:
    // XP2 declaration 0x279cf90
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Cities * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Cities * pkType);
protected:
    // XP2 declaration 0x279f180
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x279f190
    // DWARF: static GameCore::Cache::Player::Cities * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Cities * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerCities, std::__1::default_delete<GameCore::Cache::Lua::IPlayerCities> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture">> {
public:
    // XP2 declaration 0x279be80
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Culture * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Culture * pkType);
protected:
    // XP2 declaration 0x27a0c10
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a0e80
    // DWARF: static GameCore::Cache::Player::Culture * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Culture * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a1280
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerCulture, std::__1::default_delete<GameCore::Cache::Lua::IPlayerCulture> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">> {
public:
    // XP2 declaration 0x279c0f0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Diplomacy * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Diplomacy * pkType);
protected:
    // XP2 declaration 0x27a2e00
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a2fb0
    // DWARF: static GameCore::Cache::Player::Diplomacy * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Diplomacy * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a3170
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerDiplomacy, std::__1::default_delete<GameCore::Cache::Lua::IPlayerDiplomacy> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts">> {
public:
    // XP2 declaration 0x279d200
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Districts * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Districts * pkType);
protected:
    // XP2 declaration 0x27a37b0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a37c0
    // DWARF: static GameCore::Cache::Player::Districts * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Districts * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerDistricts, std::__1::default_delete<GameCore::Cache::Lua::IPlayerDistricts> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors">> {
protected:
    // XP2 declaration 0x27a4420
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a44c0
    // DWARF: static GameCore::Cache::Player::Governors * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Governors * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a4a30
    static const int GetStartingArgIndex();
    // XP2 declaration 0x280ee00
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Governors * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Governors * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerGovernors, std::__1::default_delete<GameCore::Cache::Lua::IPlayerGovernors> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints">> {
public:
    // XP2 declaration 0x279d470
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::GreatPeoplePoints * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::GreatPeoplePoints * pkType);
protected:
    // XP2 declaration 0x27a4cc0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a4d70
    static const int GetStartingArgIndex();
    // XP2 declaration 0x27a4d80
    // DWARF: static GameCore::Cache::Player::GreatPeoplePoints * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::GreatPeoplePoints * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, std::__1::default_delete<GameCore::Cache::Lua::IPlayerGreatPeoplePoints> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements">> {
public:
    // XP2 declaration 0x279e0a0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Improvements * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Improvements * pkType);
protected:
    // XP2 declaration 0x27a5020
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a5030
    // DWARF: static GameCore::Cache::Player::Improvements * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Improvements * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerImprovements, std::__1::default_delete<GameCore::Cache::Lua::IPlayerImprovements> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence">> {
public:
    // XP2 declaration 0x279d6e0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Influence * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Influence * pkType);
protected:
    // XP2 declaration 0x27a54a0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a5610
    // DWARF: static GameCore::Cache::Player::Influence * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Influence * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a5760
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerInfluence, std::__1::default_delete<GameCore::Cache::Lua::IPlayerInfluence> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion">> {
public:
    // XP2 declaration 0x279c840
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Religion * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Religion * pkType);
protected:
    // XP2 declaration 0x27a6a40
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a6af0
    // DWARF: static GameCore::Cache::Player::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Religion * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerReligion, std::__1::default_delete<GameCore::Cache::Lua::IPlayerReligion> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources">> {
public:
    // XP2 declaration 0x279bc10
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Resources * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Resources * pkType);
protected:
    // XP2 declaration 0x27a7720
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a7740
    // DWARF: static GameCore::Cache::Player::Resources * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Resources * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a7ab0
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerResources, std::__1::default_delete<GameCore::Cache::Lua::IPlayerResources> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats">> {
public:
    // XP2 declaration 0x279e310
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Stats * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Stats * pkType);
protected:
    // XP2 declaration 0x27a7e30
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a7f20
    // DWARF: static GameCore::Cache::Player::Stats * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Stats * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a8070
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerStats, std::__1::default_delete<GameCore::Cache::Lua::IPlayerStats> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs">> {
public:
    // XP2 declaration 0x279b9a0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Techs * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Techs * pkType);
protected:
    // XP2 declaration 0x27a8960
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a8a20
    // DWARF: static GameCore::Cache::Player::Techs * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Techs * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a8cf0
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerTechs, std::__1::default_delete<GameCore::Cache::Lua::IPlayerTechs> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade">> {
public:
    // XP2 declaration 0x279cab0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Trade * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Trade * pkType);
protected:
    // XP2 declaration 0x27a90e0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a9190
    // DWARF: static GameCore::Cache::Player::Trade * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Trade * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a92f0
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerTrade, std::__1::default_delete<GameCore::Cache::Lua::IPlayerTrade> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury">> {
public:
    // XP2 declaration 0x279cd20
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Treasury * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Treasury * pkType);
protected:
    // XP2 declaration 0x27a9620
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a96d0
    // DWARF: static GameCore::Cache::Player::Treasury * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Treasury * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerTreasury, std::__1::default_delete<GameCore::Cache::Lua::IPlayerTreasury> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units">> {
public:
    // XP2 declaration 0x279dbc0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::Units * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::Units * pkType);
protected:
    // XP2 declaration 0x27a9d90
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27a9da0
    // DWARF: static GameCore::Cache::Player::Units * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::Units * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerUnits, std::__1::default_delete<GameCore::Cache::Lua::IPlayerUnits> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference">> {
protected:
    // XP2 declaration 0x27aa4d0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27aa4f0
    // DWARF: static void Push(lua_State * L, GameCore::Lua::PlayerReference * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Lua::PlayerReference * pkType);
    // XP2 declaration 0x27aa760
    // DWARF: static GameCore::Lua::PlayerReference * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Lua::PlayerReference * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerVisibility, std::__1::default_delete<GameCore::Cache::Lua::IPlayerVisibility> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs">> {
public:
    // XP2 declaration 0x279de30
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Player::WMDs * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Player::WMDs * pkType);
protected:
    // XP2 declaration 0x27aad30
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27aad40
    // DWARF: static GameCore::Cache::Player::WMDs * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Player::WMDs * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerWMDs, std::__1::default_delete<GameCore::Cache::Lua::IPlayerWMDs> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager">> {
public:
    // XP2 declaration 0x2788d50
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Quests::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Quests::Manager * pkType);
protected:
    // XP2 declaration 0x27ab180
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27ab1a0
    // DWARF: static GameCore::Cache::Quests::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Quests::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27ab320
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IQuestsManager, std::__1::default_delete<GameCore::Cache::Lua::IQuestsManager> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager">> {
public:
    // XP2 declaration 0x2788850
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Trade::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Trade::Manager * pkType);
protected:
    // XP2 declaration 0x27ac5b0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27ac690
    // DWARF: static GameCore::Cache::Trade::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Trade::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27ac970
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::ITradeManager, std::__1::default_delete<GameCore::Cache::Lua::ITradeManager> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance">> {
public:
    // XP2 declaration 0x276f720
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Unit::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Unit::Instance * pkType);
    // XP2 declaration 0x278a5c0
    // DWARF: static GameCore::Cache::Unit::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Unit::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
protected:
    // XP2 declaration 0x27ade30
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IUnit, std::__1::default_delete<GameCore::Cache::Lua::IUnit> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability">> {
public:
    // XP2 declaration 0x27ae6b0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Unit::Ability * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Unit::Ability * pkType);
protected:
    // XP2 declaration 0x27af8f0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27af900
    // DWARF: static GameCore::Cache::Unit::Ability * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Unit::Ability * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IUnitAbility, std::__1::default_delete<GameCore::Cache::Lua::IUnitAbility> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology">> {
public:
    // XP2 declaration 0x27ae1b0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Unit::Archaeology * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Unit::Archaeology * pkType);
protected:
    // XP2 declaration 0x27b0150
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b01a0
    // DWARF: static GameCore::Cache::Unit::Archaeology * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Unit::Archaeology * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IUnitArchaeology, std::__1::default_delete<GameCore::Cache::Lua::IUnitArchaeology> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience">> {
public:
    // XP2 declaration 0x27ae430
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Unit::Experience * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Unit::Experience * pkType);
protected:
    // XP2 declaration 0x27b08e0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b08f0
    // DWARF: static GameCore::Cache::Unit::Experience * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Unit::Experience * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IUnitExperience, std::__1::default_delete<GameCore::Cache::Lua::IUnitExperience> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson">> {
public:
    // XP2 declaration 0x27ae930
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Unit::GreatPerson * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Unit::GreatPerson * pkType);
protected:
    // XP2 declaration 0x27b0f70
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b0fd0
    // DWARF: static GameCore::Cache::Unit::GreatPerson * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Unit::GreatPerson * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IUnitGreatPerson, std::__1::default_delete<GameCore::Cache::Lua::IUnitGreatPerson> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade">> {
public:
    // XP2 declaration 0x27aebb0
    // DWARF: static void Push(lua_State * L, GameCore::Cache::Unit::Trade * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Cache::Unit::Trade * pkType);
protected:
    // XP2 declaration 0x27b4a80
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b4a90
    // DWARF: static GameCore::Cache::Unit::Trade * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Cache::Unit::Trade * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Cache::Lua::IUnitTrade, std::__1::default_delete<GameCore::Cache::Lua::IUnitTrade> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::ICity, GameCore::City::Instance">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::ICity, GameCore::City::Instance">> {
public:
    // XP2 declaration 0x2ca1070
    // DWARF: static void Push(lua_State * L, GameCore::City::Instance * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::City::Instance * pkType);
    // XP2 declaration 0x2ca12f0
    // DWARF: static GameCore::City::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::City::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
protected:
    // XP2 declaration 0x2ca2140
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ca3010
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::ICity, std::__1::default_delete<GameCore::Lua::ICity> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations">> {
public:
    // XP2 declaration 0x2cb4000
    // DWARF: static void Push(lua_State * L, GameCore::Game::DiplomaticRelations * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Game::DiplomaticRelations * pkType);
protected:
    // XP2 declaration 0x2cb79a0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cb7a40
    static const int GetStartingArgIndex();
    // XP2 declaration 0x2cb7a50
    // DWARF: static GameCore::Game::DiplomaticRelations * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Game::DiplomaticRelations * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IGameDiplomacy, std::__1::default_delete<GameCore::Lua::IGameDiplomacy> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IGameEras, GameCore::Game::Eras">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IGameEras, GameCore::Game::Eras">> {
protected:
    // XP2 declaration 0x2cbd1d0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cbd260
    // DWARF: static GameCore::Game::Eras * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Game::Eras * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cea4f0
    // DWARF: static void Push(lua_State * L, GameCore::Game::Eras * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Game::Eras * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IGameEras, std::__1::default_delete<GameCore::Lua::IGameEras> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager">> {
protected:
    // XP2 declaration 0x2cb1b40
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cb1b50
    // DWARF: static GameCore::Game::Fallout::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Game::Fallout::Manager * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cb4960
    // DWARF: static void Push(lua_State * L, GameCore::Game::Fallout::Manager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Game::Fallout::Manager * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IGameFalloutManager, std::__1::default_delete<GameCore::Lua::IGameFalloutManager> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager">> {
public:
    // XP2 declaration 0x2cb4bd0
    // DWARF: static void Push(lua_State * L, GameCore::Game::HeroesManager * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Game::HeroesManager * pkType);
protected:
    // XP2 declaration 0x2cbe0b0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IGameHeroesManager, std::__1::default_delete<GameCore::Lua::IGameHeroesManager> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IGameReligion, GameCore::Game::Religion">> {
public:
    // XP2 declaration 0x2cb4e40
    // DWARF: static void Push(lua_State * L, GameCore::Game::Religion * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Game::Religion * pkType);
protected:
    // XP2 declaration 0x2cbf1d0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cbf280
    // DWARF: static GameCore::Game::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Game::Religion * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cbf3d0
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IGameReligion, std::__1::default_delete<GameCore::Lua::IGameReligion> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference">> {
protected:
    // XP2 declaration 0x2cd32c0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd32d0
    // DWARF: static GameCore::Lua::PlayerReference * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Lua::PlayerReference * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cd33c0
    // DWARF: static void Push(lua_State * L, GameCore::Lua::PlayerReference * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Lua::PlayerReference * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IPlayer, std::__1::default_delete<GameCore::Lua::IPlayer> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerCulture, GameCore::Player::Culture">> {
public:
    // XP2 declaration 0x2cd46e0
    // DWARF: static void Push(lua_State * L, GameCore::Player::Culture * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Culture * pkType);
protected:
    // XP2 declaration 0x2cd7c80
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd7e40
    // DWARF: static GameCore::Player::Culture * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Culture * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cd8000
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IPlayerCulture, std::__1::default_delete<GameCore::Lua::IPlayerCulture> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy">> {
public:
    // XP2 declaration 0x2cd4950
    // DWARF: static void Push(lua_State * L, GameCore::Player::Diplomacy * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Diplomacy * pkType);
protected:
    // XP2 declaration 0x2cd8fb0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd9130
    // DWARF: static GameCore::Player::Diplomacy * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Diplomacy * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cd9280
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IPlayerDiplomacy, std::__1::default_delete<GameCore::Lua::IPlayerDiplomacy> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts">> {
public:
    // XP2 declaration 0x2cd38a0
    // DWARF: static void Push(lua_State * L, GameCore::Player::Districts * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Districts * pkType);
protected:
    // XP2 declaration 0x2cd9a30
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd9a40
    // DWARF: static GameCore::Player::Districts * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Districts * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IPlayerDistricts, std::__1::default_delete<GameCore::Lua::IPlayerDistricts> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors">> {
protected:
    // XP2 declaration 0x2cd9ec0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cd9f70
    // DWARF: static GameCore::Player::Governors * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Governors * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cda0c0
    static const int GetStartingArgIndex();
    // XP2 declaration 0x2cea860
    // DWARF: static void Push(lua_State * L, GameCore::Player::Governors * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Governors * pkType);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IPlayerGovernors, std::__1::default_delete<GameCore::Lua::IPlayerGovernors> >"> ms_pkInitializer;
};

// Native base: public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>
template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerResources, GameCore::Player::Resources">> {
public:
    // XP2 declaration 0x2cd5060
    // DWARF: static void Push(lua_State * L, GameCore::Player::Resources * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Resources * pkType);
protected:
    // XP2 declaration 0x2cdc4b0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdc4c0
    // DWARF: static GameCore::Player::Resources * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Resources * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IPlayerResources, std::__1::default_delete<GameCore::Lua::IPlayerResources> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerStats, GameCore::Player::Stats">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerStats, GameCore::Player::Stats">> {
public:
    // XP2 declaration 0x2cd4220
    // DWARF: static void Push(lua_State * L, GameCore::Player::Stats * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Stats * pkType);
protected:
    // XP2 declaration 0x2cdc9c0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdca20
    // DWARF: static GameCore::Player::Stats * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Stats * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cdcb70
    static const int GetStartingArgIndex();
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IPlayerStats, std::__1::default_delete<GameCore::Lua::IPlayerStats> >"> ms_pkInitializer;
};

template<> class ScopedVirtualInstance<xp2::Type<"GameCore::Lua::IPlayerTrade, GameCore::Player::Trade">> : public GameCore::Lua::MethodWrapper<xp2::Type<"GameCore::Lua::IPlayerTrade, GameCore::Player::Trade">> {
public:
    // XP2 declaration 0x2cd3fb0
    // DWARF: static void Push(lua_State * L, GameCore::Player::Trade * pkType);
    static void Push(xp2::Type<"lua_State"> * L, GameCore::Player::Trade * pkType);
protected:
    // XP2 declaration 0x2cdd9f0
    // DWARF: static void DefaultHandleMissingInstance(lua_State * L);
    static void DefaultHandleMissingInstance(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cdda70
    // DWARF: static GameCore::Player::Trade * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    static GameCore::Player::Trade * GetInstance(xp2::Type<"lua_State"> * L, int idx, bool bErrorOnFail);
private:
    xp2::Type<"std::__1::unique_ptr<GameCore::Lua::IPlayerTrade, std::__1::default_delete<GameCore::Lua::IPlayerTrade> >"> ms_pkInitializer;
};

} // namespace xp2::GameCore::Lua
