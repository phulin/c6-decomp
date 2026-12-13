#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Cities
namespace GameCore::Cache::Player {
class Cities {
private:
    using CityList = ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>;
public:
    // XP2 declaration 0x27c8fe0
    Cities(GameCore::Cache::Player::Instance * pkParent);
    // XP2 declaration 0x27c8ff0
    ~Cities();
    // XP2 declaration 0x27c9000
    void Initialize(const GameCore::Player::Cities * pkPlayerCities, bool bInitailizeChildObjects);
    // XP2 declaration 0x27c90a0
    void Uninitialize();
    // XP2 declaration 0x27c90b0
    void Update(const GameCore::Player::Cities * pkPlayerCities, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27c91c0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27c9240
    void Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27c9280
    void Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27c92c0
    void Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27c9300
    GameCore::Cache::City::Instance * Find(GameCore::IDType id) const;
    // XP2 declaration 0x27c9990
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Begin() const;
    // XP2 declaration 0x27c9980
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator End() const;
    // XP2 declaration 0x2c8d7c0
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator cbegin() const;
    // XP2 declaration 0x2c8d7d0
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator cend() const;
    // XP2 declaration 0x2c8d780
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator begin() const;
    // XP2 declaration 0x2c8d790
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator end() const;
    // XP2 declaration 0x27c6dc0
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator begin();
    // XP2 declaration 0x27c6dd0
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator end();
    // XP2 declaration 0x279f270
    const GameCore::Cache::Player::Cities::CityList & GetList() const;
    // XP2 declaration 0x27c9310
    GameCore::Cache::City::Instance * GetCapitalCity() const;
    // XP2 declaration 0x27c93a0
    GameCore::Cache::City::Instance * GetNextCapturedCity() const;
    // XP2 declaration 0x27c93e0
    GameCore::Cache::City::Instance * GetNextRebelledCity() const;
    // XP2 declaration 0x27c9420
    GameCore::Cache::City::Instance * GetFirstRangedAttackCity() const;
    // XP2 declaration 0x27c9460
    const GameCore::Cache::City::Instance * FindClosest(const GameCore::PlotCoord kFromLocation, int * piDistance) const;
    // XP2 declaration 0x27c9590
    bool IsCityWithinRange(const GameCore::PlotCoord kFromLocation, int iRange) const;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;  // offset 0x0
    GameCore::Cache::Player::Cities::CityList m_kCities;  // offset 0x8
};
}
#endif // XP2 scaffold
