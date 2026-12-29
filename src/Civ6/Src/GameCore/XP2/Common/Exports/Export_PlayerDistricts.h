#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Districts; }
namespace GameCore::Interfaces { class IDistrict1; }
namespace GameCore::Player { class Districts; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDistricts.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerDistricts : public GameCore::Interfaces::IPlayerDistricts1 {
protected:
    GameCore::Player::Districts * m_pkPlayerDistricts;
    const GameCore::Cache::Player::Districts * m_pkCachePlayerDistricts;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8f200
    PlayerDistricts(GameCore::Player::Districts * pkPlayerDistricts);
    // XP2 declaration 0x2c8f240
    PlayerDistricts(const GameCore::Cache::Player::Districts * pkPlayerDistricts);
    // XP2 declaration 0x2c8f280
    ~PlayerDistricts();
    // XP2 declaration 0x2c8f290
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8f300
    virtual uint GetSize() const;
    // XP2 declaration 0x2c8f330
    virtual GameCore::Interfaces::IDistrict1 * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2c8f3c0
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Begin() const;
    // XP2 declaration 0x2c8f440
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Next(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const;
    // XP2 declaration 0x2c8f400
    virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator End() const;
    // XP2 declaration 0x2c8f490
    virtual GameCore::Interfaces::IDistrict1 * Get(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const;
protected:
    // XP2 declaration 0x2c8f2f0
    virtual void Destroy();
    // XP2 declaration 0x2c8f560
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8f570
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8f1e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8f1f0
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerDistricts::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerDistricts::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerDistricts::~PlayerDistricts() = default;
}
