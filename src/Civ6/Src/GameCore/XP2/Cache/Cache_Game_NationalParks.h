#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class NationalParks; }
namespace GameCore::Game { class ParkData; }
namespace GameCore { class NationalParkID; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameNationalParks_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Game {

class NationalParks {
public:
    struct Values;
private:
    using ParkData = GameCore::GameNationalParks::Reflection::ParkData1;
    using ParkList = eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1, eastl::allocator>;
public:
    struct Values {
        GameCore::Cache::Game::NationalParks::ParkList m_kParks;
    };
protected:
    GameCore::Cache::Game::NationalParks::Values m_kValues;
public:
    // XP2 declaration 0x27641f0
    NationalParks();
    // XP2 declaration 0x2764200
    ~NationalParks();
    // XP2 declaration 0x2764210
    void Initialize(const GameCore::Game::NationalParks * pkGameNationalParks, bool bInitailizeChildObjects);
    // XP2 declaration 0x2764290
    void Uninitialize();
    // XP2 declaration 0x27642a0
    void Update(const GameCore::Game::NationalParks * pkGameNationalParks, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2764320
    void Update(const GameCore::Cache::Game::NationalParks::ParkList & vParkList);
    // XP2 declaration 0x2764450
    bool IsNationalPark(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2764480
    Localization::String GetNationalParkName(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x27644e0
    uint GetCount() const;
    // XP2 declaration 0x27644f0
    const GameCore::Cache::Game::NationalParks::ParkData * GetAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2764520
    const GameCore::Cache::Game::NationalParks::ParkData * GetAtLocation(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2764550
    const GameCore::Cache::Game::NationalParks::ParkData * FindParkID(GameCore::NationalParkID kID) const;
    // XP2 declaration 0x27645c0
    eastl::vector<int, eastl::allocator> GetPossibleParks(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2764220
    static void Fill(const GameCore::Game::NationalParks * pkGameNationalParks, GameCore::Cache::Game::NationalParks::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2764330
    static void Fill(const GameCore::Game::ParkData * pkPark, GameCore::Cache::Game::NationalParks::ParkData & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27642d0
    static void Check(const GameCore::Game::NationalParks * pkGameNationalParks, const GameCore::Cache::Game::NationalParks::Values & kValues);
protected:
    // XP2 declaration 0x2764390
    const GameCore::Cache::Game::NationalParks::ParkData * FindPark(GameCore::PlotCoord kLocation) const;
};

} // namespace GameCore::Cache::Game
