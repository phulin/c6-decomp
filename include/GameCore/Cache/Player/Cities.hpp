#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/ReflectedIDContainer.hpp"

namespace GameCore::Cache::Player {

class Cities {
public:
    using CityList = ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>;

    // DWARF: const GameCore::Cache::Player::Cities::CityList & GetList() const;
    const CityList & GetList() const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator begin();
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator begin();
    // DWARF: ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator end();
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator end();
    Cities(GameCore::Cache::Player::Instance * pkParent);
    ~Cities();
    // XP2 declaration 0x27c9000
    void Initialize(const GameCore::Player::Cities * pkPlayerCities, bool bInitailizeChildObjects);
    void Uninitialize();
    // XP2 declaration 0x27c90b0
    void Update(const GameCore::Player::Cities * pkPlayerCities, bool bUpdateChildObjects, bool bSyncCheck);
    // DWARF: void Update(const GameCore::Cache::City::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    void Update(const City::EventStream::Entry& entry, bool childObjects, Map::Instance& map);
    // XP2 declaration 0x27c9240
    void Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27c9280
    void Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    // XP2 declaration 0x27c92c0
    void Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventEntry, bool bUpdateChildObjects);
    GameCore::Cache::City::Instance * Find(unsigned int id) const;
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
    // DWARF: ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator End() const;
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator End() const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Begin() const;
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Begin() const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator begin() const;
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator begin() const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator end() const;
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator end() const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator cbegin() const;
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator cbegin() const;
    // DWARF: ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator cend() const;
    ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator cend() const;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;  // 0x0
    CityList m_kCities;  // 0x8
};

} // namespace GameCore::Cache::Player
