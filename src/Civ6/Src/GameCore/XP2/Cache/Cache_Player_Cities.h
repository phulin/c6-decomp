#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City::EventStream { class Entry; }
namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::CityBuildQueue::EventStream { class Entry; }
namespace GameCore::Cache::CityBuildings::EventStream { class Entry; }
namespace GameCore::Cache::CityCitizens::EventStream { class Entry; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Player { class Cities; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"

namespace GameCore::Cache::Player {

class Cities {
    using CityList = ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>;
protected:
    GameCore::Cache::Player::Instance * m_pkParent;
    GameCore::Cache::Player::Cities::CityList m_kCities;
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
};

inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator Cities::begin() {
    return m_kCities.Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::iterator Cities::end() {
    return m_kCities.End();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::End() const {
    return m_kCities.End();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::Begin() const {
    return m_kCities.Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::begin() const {
    return cbegin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::end() const {
    return cend();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::cbegin() const {
    return Begin();
}
}
namespace GameCore::Cache::Player {
inline ReflectedIDContainer<GameCore::Cache::City::Instance, 8, 16>::const_iterator Cities::cend() const {
    return End();
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Cities::CityList & Cities::GetList() const {
    return m_kCities;
}
}
