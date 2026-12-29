#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Treasury; }
namespace GameCore::Player { class Treasury; }
namespace GameCore::PlayerTreasury::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTreasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerTreasury : public GameCore::Interfaces::IPlayerTreasury1 {
protected:
    GameCore::Player::Treasury * m_pkPlayerTreasury;
    const GameCore::Cache::Player::Treasury * m_pkCachePlayerTreasury;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c90dd0
    PlayerTreasury(GameCore::Player::Treasury * pkTreasury);
    // XP2 declaration 0x2c90e10
    PlayerTreasury(const GameCore::Cache::Player::Treasury * pkTreasury);
    // XP2 declaration 0x2c90e50
    ~PlayerTreasury();
    // XP2 declaration 0x2c90e60
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c90ed0
    virtual GameCore::FixedPoint GetGoldYield() const;
    // XP2 declaration 0x2c90f00
    virtual GameCore::FixedPoint GetGoldBalance() const;
    // XP2 declaration 0x2c90ff0
    virtual bool CanAfford(uint uiCityID, uint eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const;
    // XP2 declaration 0x2c90f30
    virtual int GetTotalMaintenance() const;
    // XP2 declaration 0x2c90f70
    virtual int GetBuildingMaintenance() const;
    // XP2 declaration 0x2c90f90
    virtual int GetDistrictMaintenance() const;
    // XP2 declaration 0x2c90fb0
    virtual int GetUnitMaintenance() const;
    // XP2 declaration 0x2c90fd0
    virtual int GetWMDMaintenance() const;
    // XP2 declaration 0x2c91070
    virtual void FillCache(GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer) const;
protected:
    // XP2 declaration 0x2c90ec0
    virtual void Destroy();
    // XP2 declaration 0x2c910c0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c910d0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c90db0
    static void operator delete(void * p);
    // XP2 declaration 0x2c90dc0
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerTreasury::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerTreasury::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerTreasury::~PlayerTreasury() = default;
}
