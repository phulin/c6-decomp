#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerReligion
namespace GameCore::Exports {
class PlayerReligion : public GameCore::Interfaces::IPlayerReligion1 {
public:
    // XP2 declaration 0x2c8ff50
    PlayerReligion(GameCore::Player::Religion * pkReligion);
    // XP2 declaration 0x2c8ff90
    PlayerReligion(const GameCore::Cache::Player::Religion * pkReligion);
    // XP2 declaration 0x2c8ffd0
    ~PlayerReligion();
    // XP2 declaration 0x2c8ffe0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c90050
    virtual GameCore::FixedPoint GetFaithYield() const;  // virtual slot 2
    // XP2 declaration 0x2c90080
    virtual GameCore::FixedPoint GetFaithBalance() const;  // virtual slot 3
    // XP2 declaration 0x2c900b0
    virtual bool CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;  // virtual slot 4
    // XP2 declaration 0x2c90200
    virtual void FillCache(GameCore::PlayerReligion::Reflection::Variants1 * pkBuffer) const;  // virtual slot 5
protected:
    GameCore::Player::Religion * m_pkPlayerReligion;  // offset 0x8
    const GameCore::Cache::Player::Religion * m_pkCachePlayerReligion;  // offset 0x10
    // XP2 declaration 0x2c90040
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c90330
    unsigned int IncrementReference();
    // XP2 declaration 0x2c90340
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8ff30
    static void operator delete(void * p);
    // XP2 declaration 0x2c8ff40
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
