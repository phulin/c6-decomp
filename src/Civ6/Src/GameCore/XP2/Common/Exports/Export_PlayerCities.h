#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Cities; }
namespace GameCore::Interfaces { class ICity1; }
namespace GameCore::Player { class Cities; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCities.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerCities : public GameCore::Interfaces::IPlayerCities1 {
protected:
    GameCore::Player::Cities * m_pkPlayerCities;
    const GameCore::Cache::Player::Cities * m_pkCachePlayerCities;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8d280
    PlayerCities(GameCore::Player::Cities * pkPlayerCities);
    // XP2 declaration 0x2c8d2c0
    PlayerCities(const GameCore::Cache::Player::Cities * pkPlayerCities);
    // XP2 declaration 0x2c8d300
    ~PlayerCities();
    // XP2 declaration 0x2c8d310
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8d380
    virtual int GetNetAmenities() const;
    // XP2 declaration 0x2c8d4f0
    virtual GameCore::Interfaces::ICity1 * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2c8d580
    virtual uint GetSize() const;
    // XP2 declaration 0x2c8d5b0
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Begin() const;
    // XP2 declaration 0x2c8d630
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator Next(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const;
    // XP2 declaration 0x2c8d5f0
    virtual GameCore::Interfaces::IPlayerCities1::CityListConstIterator End() const;
    // XP2 declaration 0x2c8d680
    virtual GameCore::Interfaces::ICity1 * Get(GameCore::Interfaces::IPlayerCities1::CityListConstIterator kIter) const;
protected:
    // XP2 declaration 0x2c8d370
    virtual void Destroy();
    // XP2 declaration 0x2c8d750
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8d760
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8d260
    static void operator delete(void * p);
    // XP2 declaration 0x2c8d270
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerCities::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerCities::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerCities::~PlayerCities() = default;
}
