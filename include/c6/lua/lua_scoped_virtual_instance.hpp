#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiCityBuild, GameCore::Cache::AI::CityBuild> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IAiCityBuild */
    /* template argument InstanceType = GameCore::Cache::AI::CityBuild */
public:
    // XP2 declaration 0x2773570
    static void Push(lua_State * L, GameCore::Cache::AI::CityBuild * pkType);
    // XP2 declaration 0x276d560
    static GameCore::Cache::AI::CityBuild * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x276d540
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IAiCityBuild, std::__1::default_delete<GameCore::Cache::Lua::IAiCityBuild> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiDiplomacy, GameCore::Cache::AI::Diplomatic> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IAiDiplomacy */
    /* template argument InstanceType = GameCore::Cache::AI::Diplomatic */
public:
    // XP2 declaration 0x279c360
    static void Push(lua_State * L, GameCore::Cache::AI::Diplomatic * pkType);
    // XP2 declaration 0x276e3d0
    static GameCore::Cache::AI::Diplomatic * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x276e550
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x276e360
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IAiDiplomacy, std::__1::default_delete<GameCore::Cache::Lua::IAiDiplomacy> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IAiGrandStrategic */
    /* template argument InstanceType = GameCore::Cache::AI::GrandStrategic */
public:
    // XP2 declaration 0x279c5d0
    static void Push(lua_State * L, GameCore::Cache::AI::GrandStrategic * pkType);
    // XP2 declaration 0x276edf0
    static GameCore::Cache::AI::GrandStrategic * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x276ede0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IAiGrandStrategic, std::__1::default_delete<GameCore::Cache::Lua::IAiGrandStrategic> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IBarbarians, GameCore::Cache::Barbarian::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IBarbarians */
    /* template argument InstanceType = GameCore::Cache::Barbarian::Manager */
public:
    // XP2 declaration 0x27899d0
    static void Push(lua_State * L, GameCore::Cache::Barbarian::Manager * pkType);
    // XP2 declaration 0x276f640
    static GameCore::Cache::Barbarian::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x276fa90
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x276f580
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IBarbarians, std::__1::default_delete<GameCore::Cache::Lua::IBarbarians> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICity */
    /* template argument InstanceType = GameCore::Cache::City::Instance */
public:
    // XP2 declaration 0x2770c70
    static void Push(lua_State * L, GameCore::Cache::City::Instance * pkType);
    // XP2 declaration 0x2771e20
    static GameCore::Cache::City::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2771d40
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICity, std::__1::default_delete<GameCore::Cache::Lua::ICity> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildQueue, GameCore::Cache::City::BuildQueue> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityBuildQueue */
    /* template argument InstanceType = GameCore::Cache::City::BuildQueue */
public:
    // XP2 declaration 0x2772180
    static void Push(lua_State * L, GameCore::Cache::City::BuildQueue * pkType);
    // XP2 declaration 0x27753c0
    static GameCore::Cache::City::BuildQueue * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27753b0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityBuildQueue, std::__1::default_delete<GameCore::Cache::Lua::ICityBuildQueue> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityBuildings, GameCore::Cache::City::Buildings> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityBuildings */
    /* template argument InstanceType = GameCore::Cache::City::Buildings */
public:
    // XP2 declaration 0x2771f00
    static void Push(lua_State * L, GameCore::Cache::City::Buildings * pkType);
    // XP2 declaration 0x2776140
    static GameCore::Cache::City::Buildings * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2776290
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2776080
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityBuildings, std::__1::default_delete<GameCore::Cache::Lua::ICityBuildings> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCitizens, GameCore::Cache::City::Citizens> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityCitizens */
    /* template argument InstanceType = GameCore::Cache::City::Citizens */
public:
    // XP2 declaration 0x2772400
    static void Push(lua_State * L, GameCore::Cache::City::Citizens * pkType);
    // XP2 declaration 0x2776930
    static GameCore::Cache::City::Citizens * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2776a80
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2776900
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityCitizens, std::__1::default_delete<GameCore::Cache::Lua::ICityCitizens> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulturalIdentity, GameCore::Cache::City::CulturalIdentity> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityCulturalIdentity */
    /* template argument InstanceType = GameCore::Cache::City::CulturalIdentity */
public:
    // XP2 declaration 0x280db50
    static void Push(lua_State * L, GameCore::Cache::City::CulturalIdentity * pkType);
    // XP2 declaration 0x2779430
    static GameCore::Cache::City::CulturalIdentity * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2779390
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityCulturalIdentity, std::__1::default_delete<GameCore::Cache::Lua::ICityCulturalIdentity> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityCulture, GameCore::Cache::City::Culture> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityCulture */
    /* template argument InstanceType = GameCore::Cache::City::Culture */
public:
    // XP2 declaration 0x2772df0
    static void Push(lua_State * L, GameCore::Cache::City::Culture * pkType);
    // XP2 declaration 0x2779ee0
    static GameCore::Cache::City::Culture * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2779e70
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityCulture, std::__1::default_delete<GameCore::Cache::Lua::ICityCulture> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityDistricts, GameCore::Cache::City::Districts> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityDistricts */
    /* template argument InstanceType = GameCore::Cache::City::Districts */
public:
    // XP2 declaration 0x2772680
    static void Push(lua_State * L, GameCore::Cache::City::Districts * pkType);
    // XP2 declaration 0x277a620
    static GameCore::Cache::City::Districts * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x277aa40
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x277a5c0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityDistricts, std::__1::default_delete<GameCore::Cache::Lua::ICityDistricts> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGold, GameCore::Cache::City::Gold> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityGold */
    /* template argument InstanceType = GameCore::Cache::City::Gold */
public:
    // XP2 declaration 0x27728f0
    static void Push(lua_State * L, GameCore::Cache::City::Gold * pkType);
    // XP2 declaration 0x277af80
    static GameCore::Cache::City::Gold * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x277af70
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityGold, std::__1::default_delete<GameCore::Cache::Lua::ICityGold> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityGrowth */
    /* template argument InstanceType = GameCore::Cache::City::Growth */
public:
    // XP2 declaration 0x2772b70
    static void Push(lua_State * L, GameCore::Cache::City::Growth * pkType);
    // XP2 declaration 0x277ba20
    static GameCore::Cache::City::Growth * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x277b7c0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityGrowth, std::__1::default_delete<GameCore::Cache::Lua::ICityGrowth> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityReligion, GameCore::Cache::City::Religion> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityReligion */
    /* template argument InstanceType = GameCore::Cache::City::Religion */
public:
    // XP2 declaration 0x2773070
    static void Push(lua_State * L, GameCore::Cache::City::Religion * pkType);
    // XP2 declaration 0x277f520
    static GameCore::Cache::City::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x277f7c0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x277f4b0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityReligion, std::__1::default_delete<GameCore::Cache::Lua::ICityReligion> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityTrade, GameCore::Cache::City::Trade> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ICityTrade */
    /* template argument InstanceType = GameCore::Cache::City::Trade */
public:
    // XP2 declaration 0x27732f0
    static void Push(lua_State * L, GameCore::Cache::City::Trade * pkType);
    // XP2 declaration 0x277feb0
    static GameCore::Cache::City::Trade * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2780040
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x277fe80
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ICityTrade, std::__1::default_delete<GameCore::Cache::Lua::ICityTrade> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IDistrict */
    /* template argument InstanceType = GameCore::Cache::District::Instance */
public:
    // XP2 declaration 0x277a710
    static void Push(lua_State * L, GameCore::Cache::District::Instance * pkType);
    // XP2 declaration 0x277c820
    static GameCore::Cache::District::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27821d0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2781d60
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IDistrict, std::__1::default_delete<GameCore::Cache::Lua::IDistrict> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameDiplomacy */
    /* template argument InstanceType = GameCore::Cache::Game::DiplomaticRelations */
public:
    // XP2 declaration 0x278a150
    static void Push(lua_State * L, GameCore::Cache::Game::DiplomaticRelations * pkType);
    // XP2 declaration 0x278bb60
    static GameCore::Cache::Game::DiplomaticRelations * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x278bb50
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGameDiplomacy, std::__1::default_delete<GameCore::Cache::Lua::IGameDiplomacy> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameEconomicManager */
    /* template argument InstanceType = GameCore::Cache::Game::Economic::Manager */
public:
    // XP2 declaration 0x2789750
    static void Push(lua_State * L, GameCore::Cache::Game::Economic::Manager * pkType);
    // XP2 declaration 0x278c390
    static GameCore::Cache::Game::Economic::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x278c4f0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x278c320
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGameEconomicManager, std::__1::default_delete<GameCore::Cache::Lua::IGameEconomicManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameFalloutManager, GameCore::Cache::Game::Fallout::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameFalloutManager */
    /* template argument InstanceType = GameCore::Cache::Game::Fallout::Manager */
    enum  { INSTANCE_INDEX = 1, PARAM_START_INDEX = 2, };
public:
    // XP2 declaration 0x2789250
    static void Push(lua_State * L, GameCore::Cache::Game::Fallout::Manager * pkType);
    // XP2 declaration 0x2786960
    static GameCore::Cache::Game::Fallout::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2786940
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGameFalloutManager, std::__1::default_delete<GameCore::Cache::Lua::IGameFalloutManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGossipManager, GameCore::Cache::Game::Gossip::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameGossipManager */
    /* template argument InstanceType = GameCore::Cache::Game::Gossip::Manager */
public:
    // XP2 declaration 0x2788fd0
    static void Push(lua_State * L, GameCore::Cache::Game::Gossip::Manager * pkType);
    // XP2 declaration 0x278ee90
    static GameCore::Cache::Game::Gossip::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x278ee80
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGameGossipManager, std::__1::default_delete<GameCore::Cache::Lua::IGameGossipManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameGreatPeople */
    /* template argument InstanceType = GameCore::Cache::Game::GreatPeople */
public:
    // XP2 declaration 0x2788ad0
    static void Push(lua_State * L, GameCore::Cache::Game::GreatPeople * pkType);
    // XP2 declaration 0x278f780
    static GameCore::Cache::Game::GreatPeople * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x278f900
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x278f710
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGameGreatPeople, std::__1::default_delete<GameCore::Cache::Lua::IGameGreatPeople> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameHeroesManager */
    /* template argument InstanceType = GameCore::Cache::Game::HeroesManager */
public:
    // XP2 declaration 0x27894d0
    static void Push(lua_State * L, GameCore::Cache::Game::HeroesManager * pkType);
    // XP2 declaration 0x278fde0
    static GameCore::Cache::Game::HeroesManager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x278ff30
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x278fda0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGameHeroesManager, std::__1::default_delete<GameCore::Cache::Lua::IGameHeroesManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHistoryManager, GameCore::Cache::Game::History::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameHistoryManager */
    /* template argument InstanceType = GameCore::Cache::Game::History::Manager */
public:
    // XP2 declaration 0x280e2f0
    static void Push(lua_State * L, GameCore::Cache::Game::History::Manager * pkType);
    // XP2 declaration 0x2792020
    static GameCore::Cache::Game::History::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2792b60
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2791ff0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGameHistoryManager, std::__1::default_delete<GameCore::Cache::Lua::IGameHistoryManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameNationalParks, GameCore::Cache::Game::NationalParks> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameNationalParks */
    /* template argument InstanceType = GameCore::Cache::Game::NationalParks */
public:
    // XP2 declaration 0x2789c50
    static void Push(lua_State * L, GameCore::Cache::Game::NationalParks * pkType);
    // XP2 declaration 0x2795f50
    static GameCore::Cache::Game::NationalParks * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2795f40
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGameNationalParks, std::__1::default_delete<GameCore::Cache::Lua::IGameNationalParks> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameReligion, GameCore::Cache::Game::Religion> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGameReligion */
    /* template argument InstanceType = GameCore::Cache::Game::Religion */
public:
    // XP2 declaration 0x2789ed0
    static void Push(lua_State * L, GameCore::Cache::Game::Religion * pkType);
    // XP2 declaration 0x2796600
    static GameCore::Cache::Game::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2796780
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2796580
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGameReligion, std::__1::default_delete<GameCore::Cache::Lua::IGameReligion> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGovernor, GameCore::Cache::Governor::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IGovernor */
    /* template argument InstanceType = GameCore::Cache::Governor::Instance */
public:
    // XP2 declaration 0x27a45a0
    static void Push(lua_State * L, GameCore::Cache::Governor::Instance * pkType);
    // XP2 declaration 0x2797380
    static GameCore::Cache::Governor::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27972d0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IGovernor, std::__1::default_delete<GameCore::Cache::Lua::IGovernor> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IInfluenceMap, GameCore::Cache::AI::InfluenceMap> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IInfluenceMap */
    /* template argument InstanceType = GameCore::Cache::AI::InfluenceMap */
public:
    // XP2 declaration 0x279d950
    static void Push(lua_State * L, GameCore::Cache::AI::InfluenceMap * pkType);
    // XP2 declaration 0x2797820
    static GameCore::Cache::AI::InfluenceMap * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2797810
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IInfluenceMap, std::__1::default_delete<GameCore::Cache::Lua::IInfluenceMap> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapCityPlots, GameCore::Cache::Map::CityPlots> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IMapCityPlots */
    /* template argument InstanceType = GameCore::Cache::Map::CityPlots */
public:
    // XP2 declaration 0x27990f0
    static void Push(lua_State * L, GameCore::Cache::Map::CityPlots * pkType);
    // XP2 declaration 0x2799e40
    static GameCore::Cache::Map::CityPlots * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2799e30
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IMapCityPlots, std::__1::default_delete<GameCore::Cache::Lua::IMapCityPlots> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IMapPlotUnitList, GameCore::Map::ComponentIDFixedVector> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IMapPlotUnitList */
    /* template argument InstanceType = GameCore::Map::ComponentIDFixedVector */
public:
    // XP2 declaration 0x27993f0
    static void Push(lua_State * L, GameCore::Map::ComponentIDFixedVector * pkType);
    // XP2 declaration 0x279a250
    static GameCore::Map::ComponentIDFixedVector * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x279a240
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IMapPlotUnitList, std::__1::default_delete<GameCore::Cache::Lua::IMapPlotUnitList> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayer, GameCore::Lua::PlayerReference> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayer */
    /* template argument InstanceType = GameCore::Lua::PlayerReference */
public:
    // XP2 declaration 0x279b5d0
    static void Push(lua_State * L, GameCore::Lua::PlayerReference * pkType);
    // XP2 declaration 0x279b840
    static GameCore::Lua::PlayerReference * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x279b590
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayer, std::__1::default_delete<GameCore::Cache::Lua::IPlayer> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCities, GameCore::Cache::Player::Cities> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerCities */
    /* template argument InstanceType = GameCore::Cache::Player::Cities */
public:
    // XP2 declaration 0x279cf90
    static void Push(lua_State * L, GameCore::Cache::Player::Cities * pkType);
    // XP2 declaration 0x279f190
    static GameCore::Cache::Player::Cities * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x279f180
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerCities, std::__1::default_delete<GameCore::Cache::Lua::IPlayerCities> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerCulture */
    /* template argument InstanceType = GameCore::Cache::Player::Culture */
public:
    // XP2 declaration 0x279be80
    static void Push(lua_State * L, GameCore::Cache::Player::Culture * pkType);
    // XP2 declaration 0x27a0e80
    static GameCore::Cache::Player::Culture * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a1280
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a0c10
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerCulture, std::__1::default_delete<GameCore::Cache::Lua::IPlayerCulture> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerDiplomacy */
    /* template argument InstanceType = GameCore::Cache::Player::Diplomacy */
public:
    // XP2 declaration 0x279c0f0
    static void Push(lua_State * L, GameCore::Cache::Player::Diplomacy * pkType);
    // XP2 declaration 0x27a2fb0
    static GameCore::Cache::Player::Diplomacy * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a3170
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a2e00
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerDiplomacy, std::__1::default_delete<GameCore::Cache::Lua::IPlayerDiplomacy> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerDistricts, GameCore::Cache::Player::Districts> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerDistricts */
    /* template argument InstanceType = GameCore::Cache::Player::Districts */
public:
    // XP2 declaration 0x279d200
    static void Push(lua_State * L, GameCore::Cache::Player::Districts * pkType);
    // XP2 declaration 0x27a37c0
    static GameCore::Cache::Player::Districts * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a37b0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerDistricts, std::__1::default_delete<GameCore::Cache::Lua::IPlayerDistricts> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGovernors, GameCore::Cache::Player::Governors> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerGovernors */
    /* template argument InstanceType = GameCore::Cache::Player::Governors */
public:
    // XP2 declaration 0x280ee00
    static void Push(lua_State * L, GameCore::Cache::Player::Governors * pkType);
    // XP2 declaration 0x27a44c0
    static GameCore::Cache::Player::Governors * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a4a30
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a4420
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerGovernors, std::__1::default_delete<GameCore::Cache::Lua::IPlayerGovernors> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, GameCore::Cache::Player::GreatPeoplePoints> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerGreatPeoplePoints */
    /* template argument InstanceType = GameCore::Cache::Player::GreatPeoplePoints */
public:
    // XP2 declaration 0x279d470
    static void Push(lua_State * L, GameCore::Cache::Player::GreatPeoplePoints * pkType);
    // XP2 declaration 0x27a4d80
    static GameCore::Cache::Player::GreatPeoplePoints * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a4d70
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a4cc0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerGreatPeoplePoints, std::__1::default_delete<GameCore::Cache::Lua::IPlayerGreatPeoplePoints> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerImprovements, GameCore::Cache::Player::Improvements> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerImprovements */
    /* template argument InstanceType = GameCore::Cache::Player::Improvements */
public:
    // XP2 declaration 0x279e0a0
    static void Push(lua_State * L, GameCore::Cache::Player::Improvements * pkType);
    // XP2 declaration 0x27a5030
    static GameCore::Cache::Player::Improvements * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a5020
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerImprovements, std::__1::default_delete<GameCore::Cache::Lua::IPlayerImprovements> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerInfluence, GameCore::Cache::Player::Influence> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerInfluence */
    /* template argument InstanceType = GameCore::Cache::Player::Influence */
public:
    // XP2 declaration 0x279d6e0
    static void Push(lua_State * L, GameCore::Cache::Player::Influence * pkType);
    // XP2 declaration 0x27a5610
    static GameCore::Cache::Player::Influence * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a5760
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a54a0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerInfluence, std::__1::default_delete<GameCore::Cache::Lua::IPlayerInfluence> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerReligion, GameCore::Cache::Player::Religion> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerReligion */
    /* template argument InstanceType = GameCore::Cache::Player::Religion */
public:
    // XP2 declaration 0x279c840
    static void Push(lua_State * L, GameCore::Cache::Player::Religion * pkType);
    // XP2 declaration 0x27a6af0
    static GameCore::Cache::Player::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a6a40
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerReligion, std::__1::default_delete<GameCore::Cache::Lua::IPlayerReligion> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerResources, GameCore::Cache::Player::Resources> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerResources */
    /* template argument InstanceType = GameCore::Cache::Player::Resources */
public:
    // XP2 declaration 0x279bc10
    static void Push(lua_State * L, GameCore::Cache::Player::Resources * pkType);
    // XP2 declaration 0x27a7740
    static GameCore::Cache::Player::Resources * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a7ab0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a7720
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerResources, std::__1::default_delete<GameCore::Cache::Lua::IPlayerResources> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerStats, GameCore::Cache::Player::Stats> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerStats */
    /* template argument InstanceType = GameCore::Cache::Player::Stats */
public:
    // XP2 declaration 0x279e310
    static void Push(lua_State * L, GameCore::Cache::Player::Stats * pkType);
    // XP2 declaration 0x27a7f20
    static GameCore::Cache::Player::Stats * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a8070
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a7e30
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerStats, std::__1::default_delete<GameCore::Cache::Lua::IPlayerStats> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTechs, GameCore::Cache::Player::Techs> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerTechs */
    /* template argument InstanceType = GameCore::Cache::Player::Techs */
public:
    // XP2 declaration 0x279b9a0
    static void Push(lua_State * L, GameCore::Cache::Player::Techs * pkType);
    // XP2 declaration 0x27a8a20
    static GameCore::Cache::Player::Techs * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a8cf0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a8960
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerTechs, std::__1::default_delete<GameCore::Cache::Lua::IPlayerTechs> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTrade, GameCore::Cache::Player::Trade> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerTrade */
    /* template argument InstanceType = GameCore::Cache::Player::Trade */
public:
    // XP2 declaration 0x279cab0
    static void Push(lua_State * L, GameCore::Cache::Player::Trade * pkType);
    // XP2 declaration 0x27a9190
    static GameCore::Cache::Player::Trade * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27a92f0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a90e0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerTrade, std::__1::default_delete<GameCore::Cache::Lua::IPlayerTrade> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerTreasury, GameCore::Cache::Player::Treasury> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerTreasury */
    /* template argument InstanceType = GameCore::Cache::Player::Treasury */
public:
    // XP2 declaration 0x279cd20
    static void Push(lua_State * L, GameCore::Cache::Player::Treasury * pkType);
    // XP2 declaration 0x27a96d0
    static GameCore::Cache::Player::Treasury * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a9620
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerTreasury, std::__1::default_delete<GameCore::Cache::Lua::IPlayerTreasury> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerUnits, GameCore::Cache::Player::Units> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerUnits */
    /* template argument InstanceType = GameCore::Cache::Player::Units */
public:
    // XP2 declaration 0x279dbc0
    static void Push(lua_State * L, GameCore::Cache::Player::Units * pkType);
    // XP2 declaration 0x27a9da0
    static GameCore::Cache::Player::Units * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27a9d90
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerUnits, std::__1::default_delete<GameCore::Cache::Lua::IPlayerUnits> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerVisibility */
    /* template argument InstanceType = GameCore::Lua::PlayerReference */
public:
    // XP2 declaration 0x27aa4f0
    static void Push(lua_State * L, GameCore::Lua::PlayerReference * pkType);
    // XP2 declaration 0x27aa760
    static GameCore::Lua::PlayerReference * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27aa4d0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerVisibility, std::__1::default_delete<GameCore::Cache::Lua::IPlayerVisibility> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerWMDs, GameCore::Cache::Player::WMDs> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IPlayerWMDs */
    /* template argument InstanceType = GameCore::Cache::Player::WMDs */
public:
    // XP2 declaration 0x279de30
    static void Push(lua_State * L, GameCore::Cache::Player::WMDs * pkType);
    // XP2 declaration 0x27aad40
    static GameCore::Cache::Player::WMDs * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27aad30
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IPlayerWMDs, std::__1::default_delete<GameCore::Cache::Lua::IPlayerWMDs> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IQuestsManager, GameCore::Cache::Quests::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IQuestsManager */
    /* template argument InstanceType = GameCore::Cache::Quests::Manager */
public:
    // XP2 declaration 0x2788d50
    static void Push(lua_State * L, GameCore::Cache::Quests::Manager * pkType);
    // XP2 declaration 0x27ab1a0
    static GameCore::Cache::Quests::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27ab320
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27ab180
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IQuestsManager, std::__1::default_delete<GameCore::Cache::Lua::IQuestsManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager> {
private:
    /* template argument Derived = GameCore::Cache::Lua::ITradeManager */
    /* template argument InstanceType = GameCore::Cache::Trade::Manager */
    enum  { INSTANCE_INDEX = 1, PARAM_START_INDEX = 2, };
public:
    // XP2 declaration 0x2788850
    static void Push(lua_State * L, GameCore::Cache::Trade::Manager * pkType);
    // XP2 declaration 0x27ac690
    static GameCore::Cache::Trade::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x27ac970
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27ac5b0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::ITradeManager, std::__1::default_delete<GameCore::Cache::Lua::ITradeManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnit, GameCore::Cache::Unit::Instance> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnit */
    /* template argument InstanceType = GameCore::Cache::Unit::Instance */
public:
    // XP2 declaration 0x276f720
    static void Push(lua_State * L, GameCore::Cache::Unit::Instance * pkType);
    // XP2 declaration 0x278a5c0
    static GameCore::Cache::Unit::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27ade30
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IUnit, std::__1::default_delete<GameCore::Cache::Lua::IUnit> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitAbility, GameCore::Cache::Unit::Ability> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitAbility */
    /* template argument InstanceType = GameCore::Cache::Unit::Ability */
public:
    // XP2 declaration 0x27ae6b0
    static void Push(lua_State * L, GameCore::Cache::Unit::Ability * pkType);
    // XP2 declaration 0x27af900
    static GameCore::Cache::Unit::Ability * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27af8f0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IUnitAbility, std::__1::default_delete<GameCore::Cache::Lua::IUnitAbility> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitArchaeology, GameCore::Cache::Unit::Archaeology> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitArchaeology */
    /* template argument InstanceType = GameCore::Cache::Unit::Archaeology */
public:
    // XP2 declaration 0x27ae1b0
    static void Push(lua_State * L, GameCore::Cache::Unit::Archaeology * pkType);
    // XP2 declaration 0x27b01a0
    static GameCore::Cache::Unit::Archaeology * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27b0150
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IUnitArchaeology, std::__1::default_delete<GameCore::Cache::Lua::IUnitArchaeology> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitExperience, GameCore::Cache::Unit::Experience> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitExperience */
    /* template argument InstanceType = GameCore::Cache::Unit::Experience */
public:
    // XP2 declaration 0x27ae430
    static void Push(lua_State * L, GameCore::Cache::Unit::Experience * pkType);
    // XP2 declaration 0x27b08f0
    static GameCore::Cache::Unit::Experience * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27b08e0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IUnitExperience, std::__1::default_delete<GameCore::Cache::Lua::IUnitExperience> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitGreatPerson */
    /* template argument InstanceType = GameCore::Cache::Unit::GreatPerson */
public:
    // XP2 declaration 0x27ae930
    static void Push(lua_State * L, GameCore::Cache::Unit::GreatPerson * pkType);
    // XP2 declaration 0x27b0fd0
    static GameCore::Cache::Unit::GreatPerson * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27b0f70
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IUnitGreatPerson, std::__1::default_delete<GameCore::Cache::Lua::IUnitGreatPerson> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade> : public GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IUnitTrade, GameCore::Cache::Unit::Trade> {
private:
    /* template argument Derived = GameCore::Cache::Lua::IUnitTrade */
    /* template argument InstanceType = GameCore::Cache::Unit::Trade */
public:
    // XP2 declaration 0x27aebb0
    static void Push(lua_State * L, GameCore::Cache::Unit::Trade * pkType);
    // XP2 declaration 0x27b4a90
    static GameCore::Cache::Unit::Trade * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x27b4a80
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Cache::Lua::IUnitTrade, std::__1::default_delete<GameCore::Cache::Lua::IUnitTrade> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance> : public GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance> {
private:
    /* template argument Derived = GameCore::Lua::ICity */
    /* template argument InstanceType = GameCore::City::Instance */
public:
    // XP2 declaration 0x2ca1070
    static void Push(lua_State * L, GameCore::City::Instance * pkType);
    // XP2 declaration 0x2ca12f0
    static GameCore::City::Instance * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2ca3010
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2ca2140
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::ICity, std::__1::default_delete<GameCore::Lua::ICity> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations> {
private:
    /* template argument Derived = GameCore::Lua::IGameDiplomacy */
    /* template argument InstanceType = GameCore::Game::DiplomaticRelations */
    enum  { INSTANCE_INDEX = 1, PARAM_START_INDEX = 2, };
public:
    // XP2 declaration 0x2cb4000
    static void Push(lua_State * L, GameCore::Game::DiplomaticRelations * pkType);
    // XP2 declaration 0x2cb7a50
    static GameCore::Game::DiplomaticRelations * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cb7a40
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cb79a0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IGameDiplomacy, std::__1::default_delete<GameCore::Lua::IGameDiplomacy> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IGameEras, GameCore::Game::Eras> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameEras, GameCore::Game::Eras> {
private:
    /* template argument Derived = GameCore::Lua::IGameEras */
    /* template argument InstanceType = GameCore::Game::Eras */
    enum  { INSTANCE_INDEX = 1, PARAM_START_INDEX = 2, };
public:
    // XP2 declaration 0x2cea4f0
    static void Push(lua_State * L, GameCore::Game::Eras * pkType);
    // XP2 declaration 0x2cbd260
    static GameCore::Game::Eras * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cbd1d0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IGameEras, std::__1::default_delete<GameCore::Lua::IGameEras> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameFalloutManager, GameCore::Game::Fallout::Manager> {
private:
    /* template argument Derived = GameCore::Lua::IGameFalloutManager */
    /* template argument InstanceType = GameCore::Game::Fallout::Manager */
    enum  { INSTANCE_INDEX = 1, PARAM_START_INDEX = 2, };
public:
    // XP2 declaration 0x2cb4960
    static void Push(lua_State * L, GameCore::Game::Fallout::Manager * pkType);
    // XP2 declaration 0x2cb1b50
    static GameCore::Game::Fallout::Manager * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cb1b40
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IGameFalloutManager, std::__1::default_delete<GameCore::Lua::IGameFalloutManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameHeroesManager, GameCore::Game::HeroesManager> {
private:
    /* template argument Derived = GameCore::Lua::IGameHeroesManager */
    /* template argument InstanceType = GameCore::Game::HeroesManager */
public:
    // XP2 declaration 0x2cb4bd0
    static void Push(lua_State * L, GameCore::Game::HeroesManager * pkType);
    // No separate body
    static GameCore::Game::HeroesManager * GetInstance(lua_State *, int, bool);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cbe0b0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IGameHeroesManager, std::__1::default_delete<GameCore::Lua::IGameHeroesManager> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IGameReligion, GameCore::Game::Religion> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion> {
private:
    /* template argument Derived = GameCore::Lua::IGameReligion */
    /* template argument InstanceType = GameCore::Game::Religion */
public:
    // XP2 declaration 0x2cb4e40
    static void Push(lua_State * L, GameCore::Game::Religion * pkType);
    // XP2 declaration 0x2cbf280
    static GameCore::Game::Religion * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cbf3d0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cbf1d0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IGameReligion, std::__1::default_delete<GameCore::Lua::IGameReligion> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayer, GameCore::Lua::PlayerReference> {
private:
    /* template argument Derived = GameCore::Lua::IPlayer */
    /* template argument InstanceType = GameCore::Lua::PlayerReference */
public:
    // XP2 declaration 0x2cd33c0
    static void Push(lua_State * L, GameCore::Lua::PlayerReference * pkType);
    // XP2 declaration 0x2cd32d0
    static GameCore::Lua::PlayerReference * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cd32c0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IPlayer, std::__1::default_delete<GameCore::Lua::IPlayer> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerCulture, GameCore::Player::Culture> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerCulture */
    /* template argument InstanceType = GameCore::Player::Culture */
public:
    // XP2 declaration 0x2cd46e0
    static void Push(lua_State * L, GameCore::Player::Culture * pkType);
    // XP2 declaration 0x2cd7e40
    static GameCore::Player::Culture * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cd8000
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cd7c80
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IPlayerCulture, std::__1::default_delete<GameCore::Lua::IPlayerCulture> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerDiplomacy */
    /* template argument InstanceType = GameCore::Player::Diplomacy */
public:
    // XP2 declaration 0x2cd4950
    static void Push(lua_State * L, GameCore::Player::Diplomacy * pkType);
    // XP2 declaration 0x2cd9130
    static GameCore::Player::Diplomacy * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cd9280
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cd8fb0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IPlayerDiplomacy, std::__1::default_delete<GameCore::Lua::IPlayerDiplomacy> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDistricts, GameCore::Player::Districts> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerDistricts */
    /* template argument InstanceType = GameCore::Player::Districts */
public:
    // XP2 declaration 0x2cd38a0
    static void Push(lua_State * L, GameCore::Player::Districts * pkType);
    // XP2 declaration 0x2cd9a40
    static GameCore::Player::Districts * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cd9a30
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IPlayerDistricts, std::__1::default_delete<GameCore::Lua::IPlayerDistricts> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerGovernors, GameCore::Player::Governors> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerGovernors */
    /* template argument InstanceType = GameCore::Player::Governors */
public:
    // XP2 declaration 0x2cea860
    static void Push(lua_State * L, GameCore::Player::Governors * pkType);
    // XP2 declaration 0x2cd9f70
    static GameCore::Player::Governors * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cda0c0
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cd9ec0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IPlayerGovernors, std::__1::default_delete<GameCore::Lua::IPlayerGovernors> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IPlayerResources, GameCore::Player::Resources> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerResources, GameCore::Player::Resources> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerResources */
    /* template argument InstanceType = GameCore::Player::Resources */
public:
    // XP2 declaration 0x2cd5060
    static void Push(lua_State * L, GameCore::Player::Resources * pkType);
    // XP2 declaration 0x2cdc4c0
    static GameCore::Player::Resources * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cdc4b0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IPlayerResources, std::__1::default_delete<GameCore::Lua::IPlayerResources> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IPlayerStats, GameCore::Player::Stats> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerStats, GameCore::Player::Stats> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerStats */
    /* template argument InstanceType = GameCore::Player::Stats */
public:
    // XP2 declaration 0x2cd4220
    static void Push(lua_State * L, GameCore::Player::Stats * pkType);
    // XP2 declaration 0x2cdca20
    static GameCore::Player::Stats * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // XP2 declaration 0x2cdcb70
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cdc9c0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IPlayerStats, std::__1::default_delete<GameCore::Lua::IPlayerStats> > ms_pkInitializer;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>
namespace GameCore::Lua {
class ScopedVirtualInstance<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade> : public GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade> {
private:
    /* template argument Derived = GameCore::Lua::IPlayerTrade */
    /* template argument InstanceType = GameCore::Player::Trade */
public:
    // XP2 declaration 0x2cd3fb0
    static void Push(lua_State * L, GameCore::Player::Trade * pkType);
    // XP2 declaration 0x2cdda70
    static GameCore::Player::Trade * GetInstance(lua_State * L, int idx, bool bErrorOnFail);
    // No separate body
    static const int GetStartingArgIndex();
protected:
    // XP2 declaration 0x2cdd9f0
    static void DefaultHandleMissingInstance(lua_State * L);
    static std::__1::unique_ptr<GameCore::Lua::IPlayerTrade, std::__1::default_delete<GameCore::Lua::IPlayerTrade> > ms_pkInitializer;
};
}
#endif // XP2 scaffold
