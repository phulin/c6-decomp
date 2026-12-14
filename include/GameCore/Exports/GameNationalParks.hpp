#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IGameNationalParks1.hpp"

namespace GameCore::Exports {

class GameNationalParks : public GameCore::Interfaces::IGameNationalParks1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    GameNationalParks(GameCore::Game::NationalParks * pkGameNationalParks);
    GameNationalParks(GameCore::Cache::Game::NationalParks * pkGameNationalParks);
    ~GameNationalParks();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c88840
    unsigned int GetCount() const override;
    // XP2 declaration 0x2c88870
    void GetAtIndex(unsigned int uiIndex, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const override;
    // XP2 declaration 0x2c888c0
    bool GetAtLocation(const GameCore::PlotCoord & kLocation, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const override;
    // XP2 declaration 0x2c88950
    bool FindParkID(GameCore::NationalParkID kID, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const override;
    // XP2 declaration 0x2c889e0
    bool HasParkAtLocation(const GameCore::PlotCoord & kLocation) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Game::NationalParks * m_pkGameNationalParks;  // 0x8
    const GameCore::Cache::Game::NationalParks * m_pkCacheGameNationalParks;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
