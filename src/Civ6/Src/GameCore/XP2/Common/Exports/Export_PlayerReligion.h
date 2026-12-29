#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Religion; }
namespace GameCore::Player { class Religion; }
namespace GameCore::PlayerReligion::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerReligion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
    ~PlayerReligion();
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

inline unsigned int PlayerReligion::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerReligion::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerReligion::~PlayerReligion() = default;
}
