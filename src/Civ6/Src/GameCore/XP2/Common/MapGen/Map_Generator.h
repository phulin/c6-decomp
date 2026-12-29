#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class InitialItemsOverrides; }
namespace GameCore::Map { class InitializationParameters; }
namespace GameCore { class Random; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_IOPath.h"

namespace GameCore::Map {

class Generator {
    lua_State * m_pkLuaState;
    static GameCore::Random ms_kRandom;
public:
    // XP2 declaration 0x2d018a0
    Generator(const ::Types::IOPath * szMapScriptName);
    // XP2 declaration 0x2d01900
    ~Generator();
    // XP2 declaration 0x2d01930
    bool IsValid();
    // XP2 declaration 0x2d01940
    bool GetMapInitData(GameCore::Map::InitializationParameters & kData, GameCore::MapSizeTypes eMapSize);
    // XP2 declaration 0x2d01c30
    bool GenerateRandomMap();
    // XP2 declaration 0x2d01da0
    bool AssignStartingPositions();
    // XP2 declaration 0x2d01f10
    bool GetGameInitialItemsOverrides(GameCore::Game::InitialItemsOverrides & kOverrides);
    // XP2 declaration 0x29fb8d0
    static GameCore::Random & GetRandom();
private:
    Generator(const GameCore::Map::Generator &);
    GameCore::Map::Generator & operator=(const GameCore::Map::Generator &);
};

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x29fb8d0
inline GameCore::Random & Generator::GetRandom() {
    return ms_kRandom;
}

} // namespace GameCore::Map
