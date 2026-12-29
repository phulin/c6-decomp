#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Units; }
namespace GameCore::Interfaces { class IUnit1; }
namespace GameCore::Player { class Units; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerUnits.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerUnits : public GameCore::Interfaces::IPlayerUnits1 {
protected:
    GameCore::Player::Units * m_pkPlayerUnits;
    const GameCore::Cache::Player::Units * m_pkCachePlayerUnits;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c91110
    PlayerUnits(GameCore::Player::Units * pkPlayerUnits);
    // XP2 declaration 0x2c91150
    PlayerUnits(const GameCore::Cache::Player::Units * pkPlayerUnits);
    // XP2 declaration 0x2c91190
    ~PlayerUnits();
    // XP2 declaration 0x2c911a0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c91210
    virtual GameCore::Interfaces::IUnit1 * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2c912a0
    virtual uint GetSize() const;
    // XP2 declaration 0x2c912d0
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Begin() const;
    // XP2 declaration 0x2c91350
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Next(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const;
    // XP2 declaration 0x2c91310
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator End() const;
    // XP2 declaration 0x2c913a0
    virtual GameCore::Interfaces::IUnit1 * Get(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const;
protected:
    // XP2 declaration 0x2c91200
    virtual void Destroy();
    // XP2 declaration 0x2c91470
    unsigned int IncrementReference();
    // XP2 declaration 0x2c91480
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c910f0
    static void operator delete(void * p);
    // XP2 declaration 0x2c91100
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerUnits::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerUnits::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerUnits::~PlayerUnits() = default;
}
