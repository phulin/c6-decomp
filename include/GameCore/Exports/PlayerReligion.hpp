#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IPlayerReligion1.hpp"

namespace GameCore::Exports {

class PlayerReligion : public GameCore::Interfaces::IPlayerReligion1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerReligion(GameCore::Player::Religion * pkReligion);
    PlayerReligion(const GameCore::Cache::Player::Religion * pkReligion);
    ~PlayerReligion();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c90050
    GameCore::FixedPoint GetFaithYield() const override;
    // XP2 declaration 0x2c90080
    GameCore::FixedPoint GetFaithBalance() const override;
    // XP2 declaration 0x2c900b0
    bool CanAfford(unsigned int uiCityID, unsigned int eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const override;
    // XP2 declaration 0x2c90200
    void FillCache(GameCore::PlayerReligion::Reflection::Variants1 * pkBuffer) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::Religion * m_pkPlayerReligion;  // 0x8
    const GameCore::Cache::Player::Religion * m_pkCachePlayerReligion;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
