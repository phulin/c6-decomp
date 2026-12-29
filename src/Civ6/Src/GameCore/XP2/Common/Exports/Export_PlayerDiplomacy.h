#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Diplomacy; }
namespace GameCore::Player { class Diplomacy; }
namespace GameCore::PlayerDiplomacy::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerDiplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerDiplomacy : public GameCore::Interfaces::IPlayerDiplomacy1, public GameCore::Interfaces::IPlayerDiplomacy2 {
protected:
    GameCore::Player::Diplomacy * m_pkPlayerDiplomacy;
    const GameCore::Cache::Player::Diplomacy * m_pkCachePlayerDiplomacy;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8eca0
    PlayerDiplomacy(GameCore::Player::Diplomacy * pkDiplomacy);
    // XP2 declaration 0x2c8ecf0
    PlayerDiplomacy(const GameCore::Cache::Player::Diplomacy * pkDiplomacy);
    ~PlayerDiplomacy();
    // XP2 declaration 0x2c8ed40
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8edf0
    virtual bool IsAtWarWith(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c8ee10
    virtual bool IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c8ee30
    virtual void FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x2c8ee40
    virtual int GetMinAllianceLevel() const;
    // XP2 declaration 0x2c8ef30
    virtual int GetMaxAllianceLevel() const;
    // XP2 declaration 0x2c8f020
    virtual float GetAverageAllianceLevel() const;
protected:
    // XP2 declaration 0x2c8edd0
    virtual void Destroy();
    // XP2 declaration 0x2c8f190
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8f1c0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8ec80
    static void operator delete(void * p);
    // XP2 declaration 0x2c8ec90
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerDiplomacy::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerDiplomacy::DecrementReference() {
    if (m_uiRefCount != 1) return --m_uiRefCount;
    operator delete(this);
    return 0;
}
}
