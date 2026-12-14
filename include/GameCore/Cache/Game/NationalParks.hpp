#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/GameNationalParks/Reflection/ParkData1.hpp"

#include <EASTL/vector.h>

namespace GameCore::Cache::Game {

class NationalParks {
public:
    using ParkData = GameCore::GameNationalParks::Reflection::ParkData1;
    using ParkList = eastl::vector<GameCore::GameNationalParks::Reflection::ParkData1>;

    class Values {
    public:
        // XP2 declaration 0x27645f0
        Values();
        // XP2 declaration 0x2764600
        ~Values();
    private:
        ParkList m_kParks;  // 0x0
    };

    // XP2 declaration 0x27641f0
    NationalParks();
    // XP2 declaration 0x2764200
    ~NationalParks();
    // XP2 declaration 0x2764210
    void Initialize(const GameCore::Game::NationalParks * pkGameNationalParks, bool bInitailizeChildObjects);
    // XP2 declaration 0x2764220
    // DWARF: static void Fill(const GameCore::Game::NationalParks * pkGameNationalParks, GameCore::Cache::Game::NationalParks::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::NationalParks * pkGameNationalParks, Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2764290
    void Uninitialize();
    // XP2 declaration 0x27642a0
    void Update(const GameCore::Game::NationalParks * pkGameNationalParks, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27642d0
    // DWARF: static void Check(const GameCore::Game::NationalParks * pkGameNationalParks, const GameCore::Cache::Game::NationalParks::Values & kValues);
    static void Check(const GameCore::Game::NationalParks * pkGameNationalParks, const Values & kValues);
    // XP2 declaration 0x2764320
    // DWARF: void Update(const GameCore::Cache::Game::NationalParks::ParkList & vParkList);
    void Update(const ParkList & vParkList);
    // XP2 declaration 0x2764330
    // DWARF: static void Fill(const GameCore::Game::ParkData * pkPark, GameCore::Cache::Game::NationalParks::ParkData & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::ParkData * pkPark, ParkData & kValues, bool bUpdateChildObjects);
protected:
    // XP2 declaration 0x2764390
    // DWARF: const GameCore::Cache::Game::NationalParks::ParkData * FindPark(GameCore::PlotCoord kLocation) const;
    const ParkData * FindPark(GameCore::PlotCoord kLocation) const;
public:
    // XP2 declaration 0x2764450
    bool IsNationalPark(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2764480
    // DWARF: Localization::String GetNationalParkName(GameCore::PlotCoord kLocation) const;
    Localization::String GetNationalParkName(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x27644e0
    unsigned int GetCount() const;
    // XP2 declaration 0x27644f0
    // DWARF: const GameCore::Cache::Game::NationalParks::ParkData * GetAtIndex(uint uiIndex) const;
    const ParkData * GetAtIndex(unsigned int uiIndex) const;
    // XP2 declaration 0x2764520
    // DWARF: const GameCore::Cache::Game::NationalParks::ParkData * GetAtLocation(GameCore::PlotCoord kLocation) const;
    const ParkData * GetAtLocation(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2764550
    // DWARF: const GameCore::Cache::Game::NationalParks::ParkData * FindParkID(GameCore::NationalParkID kID) const;
    const ParkData * FindParkID(GameCore::NationalParkID kID) const;
    // XP2 declaration 0x27645c0
    // DWARF: eastl::vector<int, eastl::allocator> GetPossibleParks(GameCore::PlayerTypes ePlayer) const;
    eastl::vector<int> GetPossibleParks(GameCore::PlayerTypes ePlayer) const;
private:
    Values m_kValues;  // 0x0
};

} // namespace GameCore::Cache::Game
