#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class GreatPeoplePoints; }
namespace GameCore::Player { class GreatPeoplePoints; }
namespace GameCore::PlayerGreatPeoplePoints::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerGreatPeoplePoints.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerGreatPeoplePoints : public GameCore::Interfaces::IPlayerGreatPeoplePoints1 {
protected:
    GameCore::Player::GreatPeoplePoints * m_pkPlayerGreatPeoplePoints;
    const GameCore::Cache::Player::GreatPeoplePoints * m_pkCachePlayerGreatPeoplePoints;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8fa30
    PlayerGreatPeoplePoints(GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints);
    // XP2 declaration 0x2c8fa70
    PlayerGreatPeoplePoints(const GameCore::Cache::Player::GreatPeoplePoints * pkGreatPeoplePoints);
    // XP2 declaration 0x2c8fab0
    ~PlayerGreatPeoplePoints();
    // XP2 declaration 0x2c8fac0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8fb30
    virtual GameCore::FixedPoint GetPointsTotal(uint uiGreatPersonClass);
    // XP2 declaration 0x2c8fb60
    virtual void SetPointsTotal(uint uiGreatPersonClass, GameCore::FixedPoint xValue);
    // XP2 declaration 0x2c8fb70
    virtual void ChangePointsTotal(uint uiGreatPersonClass, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2c8fb80
    virtual GameCore::FixedPoint CalculatePointsPerTurn(uint uiGreatPersonClass);
    // XP2 declaration 0x2c8fbb0
    virtual void FillCache(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer);
protected:
    // XP2 declaration 0x2c8fb20
    virtual void Destroy();
    // XP2 declaration 0x2c8fc00
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8fc10
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8fa10
    static void operator delete(void * p);
    // XP2 declaration 0x2c8fa20
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerGreatPeoplePoints::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerGreatPeoplePoints::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerGreatPeoplePoints::~PlayerGreatPeoplePoints() = default;
}
