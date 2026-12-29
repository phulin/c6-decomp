#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class NationalParks; }
namespace GameCore::Game { class NationalParks; }
namespace GameCore::GameNationalParks::Reflection { struct ParkData1; }
namespace GameCore { class NationalParkID; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameNationalParks.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class GameNationalParks : public GameCore::Interfaces::IGameNationalParks1 {
protected:
    GameCore::Game::NationalParks * m_pkGameNationalParks;
    const GameCore::Cache::Game::NationalParks * m_pkCacheGameNationalParks;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c88740
    GameNationalParks(GameCore::Game::NationalParks * pkGameNationalParks);
    // XP2 declaration 0x2c88780
    GameNationalParks(GameCore::Cache::Game::NationalParks * pkGameNationalParks);
    // XP2 declaration 0x2c887c0
    ~GameNationalParks();
    // XP2 declaration 0x2c887d0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c88840
    virtual uint GetCount() const;
    // XP2 declaration 0x2c88870
    virtual void GetAtIndex(uint uiIndex, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const;
    // XP2 declaration 0x2c888c0
    virtual bool GetAtLocation(const GameCore::PlotCoord & kLocation, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const;
    // XP2 declaration 0x2c88950
    virtual bool FindParkID(GameCore::NationalParkID kID, GameCore::GameNationalParks::Reflection::ParkData1 * pkBuffer) const;
    // XP2 declaration 0x2c889e0
    virtual bool HasParkAtLocation(const GameCore::PlotCoord & kLocation) const;
protected:
    // XP2 declaration 0x2c88830
    virtual void Destroy();
    // XP2 declaration 0x2c88a80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88a90
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88720
    static void operator delete(void * p);
    // XP2 declaration 0x2c88730
    static void * operator new(size_t bytes);
};

inline unsigned int GameNationalParks::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameNationalParks::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameNationalParks::~GameNationalParks() = default;
}
