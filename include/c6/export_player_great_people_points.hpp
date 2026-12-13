#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerGreatPeoplePoints
namespace GameCore::Exports {
class PlayerGreatPeoplePoints : public GameCore::Interfaces::IPlayerGreatPeoplePoints1 {
public:
    // XP2 declaration 0x2c8fa30
    PlayerGreatPeoplePoints(GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints);
    // XP2 declaration 0x2c8fa70
    PlayerGreatPeoplePoints(const GameCore::Cache::Player::GreatPeoplePoints * pkGreatPeoplePoints);
    // XP2 declaration 0x2c8fab0
    ~PlayerGreatPeoplePoints();
    // XP2 declaration 0x2c8fac0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8fb30
    virtual GameCore::FixedPoint GetPointsTotal(uint uiGreatPersonClass);  // virtual slot 2
    // XP2 declaration 0x2c8fb60
    virtual void SetPointsTotal(uint uiGreatPersonClass, GameCore::FixedPoint xValue);  // virtual slot 3
    // XP2 declaration 0x2c8fb70
    virtual void ChangePointsTotal(uint uiGreatPersonClass, GameCore::FixedPoint xChange);  // virtual slot 4
    // XP2 declaration 0x2c8fb80
    virtual GameCore::FixedPoint CalculatePointsPerTurn(uint uiGreatPersonClass);  // virtual slot 5
    // XP2 declaration 0x2c8fbb0
    virtual void FillCache(GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer);  // virtual slot 6
protected:
    GameCore::Player::GreatPeoplePoints * m_pkPlayerGreatPeoplePoints;  // offset 0x8
    const GameCore::Cache::Player::GreatPeoplePoints * m_pkCachePlayerGreatPeoplePoints;  // offset 0x10
    // XP2 declaration 0x2c8fb20
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8fc00
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8fc10
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8fa10
    static void operator delete(void * p);
    // XP2 declaration 0x2c8fa20
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
