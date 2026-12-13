#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameNationalParks
namespace GameCore::Exports {
class GameNationalParks : public GameCore::Interfaces::IGameNationalParks1 {
public:
    // XP2 declaration 0x2c88740
    GameNationalParks(GameCore::Game::NationalParks * pkGameNationalParks);
    // XP2 declaration 0x2c88780
    GameNationalParks(GameCore::Cache::Game::NationalParks * pkGameNationalParks);
    // XP2 declaration 0x2c887c0
    ~GameNationalParks();
    // XP2 declaration 0x2c887d0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c88840
    virtual uint GetCount() const;  // virtual slot 2
    // XP2 declaration 0x2c88870
    virtual void GetAtIndex(uint uiIndex, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const;  // virtual slot 3
    // XP2 declaration 0x2c888c0
    virtual bool GetAtLocation(const GameCore::PlotCoord & kLocation, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const;  // virtual slot 4
    // XP2 declaration 0x2c88950
    virtual bool FindParkID(GameCore::NationalParkID kID, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const;  // virtual slot 5
    // XP2 declaration 0x2c889e0
    virtual bool HasParkAtLocation(const GameCore::PlotCoord & kLocation) const;  // virtual slot 6
protected:
    GameCore::Game::NationalParks * m_pkGameNationalParks;  // offset 0x8
    const GameCore::Cache::Game::NationalParks * m_pkCacheGameNationalParks;  // offset 0x10
    // XP2 declaration 0x2c88830
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c88a80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88a90
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88720
    static void operator delete(void * p);
    // XP2 declaration 0x2c88730
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
