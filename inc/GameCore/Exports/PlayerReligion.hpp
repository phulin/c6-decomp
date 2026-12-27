#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player { class Religion; }
namespace GameCore::Player { class Religion; }
namespace GameCore::PlayerReligion::Reflection { struct Variants1; }

#include "GameCore/FixedPoint.hpp"
#include "GameCore/Interfaces/IPlayerReligion1.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class PlayerReligion : public GameCore::Interfaces::IPlayerReligion1 {
protected:
    GameCore::Player::Religion * m_pkPlayerReligion;
    const GameCore::Cache::Player::Religion * m_pkCachePlayerReligion;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8ff50
    PlayerReligion(GameCore::Player::Religion * pkReligion);
    // XP2 declaration 0x2c8ff90
    PlayerReligion(const GameCore::Cache::Player::Religion * pkReligion);
    // XP2 declaration 0x2c8ffd0
    ~PlayerReligion() = default;
    // XP2 declaration 0x2c8ffe0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c90050
    virtual GameCore::FixedPoint GetFaithYield() const;
    // XP2 declaration 0x2c90080
    virtual GameCore::FixedPoint GetFaithBalance() const;
    // XP2 declaration 0x2c900b0
    virtual bool CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x2c90200
    virtual void FillCache(GameCore::PlayerReligion::Reflection::Variants1 * pkBuffer) const;
protected:
    // XP2 declaration 0x2c90040
    virtual void Destroy();
    // XP2 declaration 0x2c90330
    unsigned int IncrementReference();
    // XP2 declaration 0x2c90340
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8ff30
    static void operator delete(void * p);
    // XP2 declaration 0x2c8ff40
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
