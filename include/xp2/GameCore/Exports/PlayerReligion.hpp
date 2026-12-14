#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerReligion1.hpp"

namespace xp2::GameCore::Exports {

class PlayerReligion : public GameCore::Interfaces::IPlayerReligion1 {
public:
    // XP2 declaration 0x2c8ff30
    static void operator delete(void * p);
    // XP2 declaration 0x2c8ff40
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8ff50
    PlayerReligion(GameCore::Player::Religion * pkReligion);
    // XP2 declaration 0x2c8ff90
    PlayerReligion(const GameCore::Cache::Player::Religion * pkReligion);
    // XP2 declaration 0x2c8ffd0
    ~PlayerReligion();
    // XP2 declaration 0x2c8ffe0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c90040
    virtual void Destroy();
public:
    // XP2 declaration 0x2c90050
    virtual GameCore::FixedPoint GetFaithYield() const;
    // XP2 declaration 0x2c90080
    virtual GameCore::FixedPoint GetFaithBalance() const;
    // XP2 declaration 0x2c900b0
    virtual bool CanAfford(unsigned int uiCityID, unsigned int eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x2c90200
    virtual void FillCache(GameCore::PlayerReligion::Reflection::Variants1 * pkBuffer) const;
protected:
    // XP2 declaration 0x2c90330
    unsigned int IncrementReference();
    // XP2 declaration 0x2c90340
    unsigned int DecrementReference();
private:
    GameCore::Player::Religion * m_pkPlayerReligion;  // 0x8
    const GameCore::Cache::Player::Religion * m_pkCachePlayerReligion;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
