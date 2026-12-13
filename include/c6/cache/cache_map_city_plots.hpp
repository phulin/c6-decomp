#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Map::CityPlots
namespace GameCore::Cache::Map {
class CityPlots {
private:
    enum Values { EMPTY_CITY_ATTRIBUTES = 0, };
public:
    // XP2 declaration 0x27bb230
    CityPlots(GameCore::Cache::Map::Instance * pkParent);
    // XP2 declaration 0x27bb270
    ~CityPlots();
    // XP2 declaration 0x27bb280
    bool Initialize();
    // No separate body
    bool IsInitialized() const;
    // XP2 declaration 0x27bb300
    void Uninitialize();
    // XP2 declaration 0x27bb370
    const GameCore::Cache::City::Instance * GetWorkingCity(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27bb3f0
    GameCore::Player::CityID GetWorkingCityID(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27bb440
    const GameCore::Cache::City::Instance * GetPurchasedByCity(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27bb4c0
    GameCore::Player::CityID GetPurchasedByCityID(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x27bb510
    uint GetPurchasedPlots(const GameCore::Player::CityID & kID, GameCore::Cache::Map::CityPlotArray & kOutput) const;
    // XP2 declaration 0x27bb5b0
    static const GameCore::Cache::Map::Plot::CityAttributes & GetAttributes(uint uiIndex);
    // XP2 declaration 0x27bb5f0
    static GameCore::Cache::Map::Plot::CityAttributes & EditAttributes(uint uiIndex);
    // XP2 declaration 0x27bb630
    static uint AllocateAttributes();
    // XP2 declaration 0x27bb640
    static void DeallocateAttributes(uint uiIndex);
protected:
    bool m_Initialized;  // offset 0x0
    GameCore::Player::CityID m_kEmpty;  // offset 0x8
    GameCore::Cache::Map::Instance * m_pkParent;  // offset 0x10
};
}
#endif // XP2 scaffold
