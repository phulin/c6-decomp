#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IPlayerGreatPeoplePoints1.hpp"

namespace GameCore::Exports {

class PlayerGreatPeoplePoints : public GameCore::Interfaces::IPlayerGreatPeoplePoints1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerGreatPeoplePoints(GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints);
    PlayerGreatPeoplePoints(const GameCore::Cache::Player::GreatPeoplePoints * pkGreatPeoplePoints);
    ~PlayerGreatPeoplePoints();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8fb30
    GameCore::FixedPoint GetPointsTotal(unsigned int uiGreatPersonClass) override;
    // XP2 declaration 0x2c8fb60
    void SetPointsTotal(unsigned int uiGreatPersonClass, GameCore::FixedPoint xValue) override;
    // XP2 declaration 0x2c8fb70
    void ChangePointsTotal(unsigned int uiGreatPersonClass, GameCore::FixedPoint xChange) override;
    // XP2 declaration 0x2c8fb80
    GameCore::FixedPoint CalculatePointsPerTurn(unsigned int uiGreatPersonClass) override;
    // XP2 declaration 0x2c8fbb0
    void FillCache(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::GreatPeoplePoints * m_pkPlayerGreatPeoplePoints;  // 0x8
    const GameCore::Cache::Player::GreatPeoplePoints * m_pkCachePlayerGreatPeoplePoints;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
