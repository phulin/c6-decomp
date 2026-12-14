#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerGreatPeoplePoints1.hpp"

namespace xp2::GameCore::Exports {

class PlayerGreatPeoplePoints : public GameCore::Interfaces::IPlayerGreatPeoplePoints1 {
public:
    // XP2 declaration 0x2c8fa10
    static void operator delete(void * p);
    // XP2 declaration 0x2c8fa20
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8fa30
    PlayerGreatPeoplePoints(GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints);
    // XP2 declaration 0x2c8fa70
    PlayerGreatPeoplePoints(const GameCore::Cache::Player::GreatPeoplePoints * pkGreatPeoplePoints);
    // XP2 declaration 0x2c8fab0
    ~PlayerGreatPeoplePoints();
    // XP2 declaration 0x2c8fac0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8fb20
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8fb30
    virtual GameCore::FixedPoint GetPointsTotal(unsigned int uiGreatPersonClass);
    // XP2 declaration 0x2c8fb60
    virtual void SetPointsTotal(unsigned int uiGreatPersonClass, GameCore::FixedPoint xValue);
    // XP2 declaration 0x2c8fb70
    virtual void ChangePointsTotal(unsigned int uiGreatPersonClass, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2c8fb80
    virtual GameCore::FixedPoint CalculatePointsPerTurn(unsigned int uiGreatPersonClass);
    // XP2 declaration 0x2c8fbb0
    virtual void FillCache(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer);
protected:
    // XP2 declaration 0x2c8fc00
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8fc10
    unsigned int DecrementReference();
private:
    GameCore::Player::GreatPeoplePoints * m_pkPlayerGreatPeoplePoints;  // 0x8
    const GameCore::Cache::Player::GreatPeoplePoints * m_pkCachePlayerGreatPeoplePoints;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
