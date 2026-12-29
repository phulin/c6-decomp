#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Influence; }
namespace GameCore::Player { class Influence; }
namespace GameCore::PlayerInfluence::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerInfluence.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerInfluence : public GameCore::Interfaces::IPlayerInfluence1 {
protected:
    GameCore::Player::Influence * m_pkPlayerInfluence;
    const GameCore::Cache::Player::Influence * m_pkCachePlayerInfluence;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8fc50
    PlayerInfluence(GameCore::Player::Influence * pkInfluence);
    // XP2 declaration 0x2c8fc90
    PlayerInfluence(const GameCore::Cache::Player::Influence * pkInfluence);
    // XP2 declaration 0x2c8fcd0
    ~PlayerInfluence();
    // XP2 declaration 0x2c8fce0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8fd50
    virtual bool CanGiveInfluence() const;
    // XP2 declaration 0x2c8fd70
    virtual GameCore::FixedPoint GetPointsEarned() const;
    // XP2 declaration 0x2c8fda0
    virtual GameCore::FixedPoint GetPointsPerTurn() const;
    // XP2 declaration 0x2c8fdd0
    virtual int GetPointsThreshold() const;
    // XP2 declaration 0x2c8fdf0
    virtual int GetTokensPerThreshold() const;
    // XP2 declaration 0x2c8fe10
    virtual int GetTokensToGive() const;
    // XP2 declaration 0x2c8fe30
    virtual bool CanReceiveInfluence() const;
    // XP2 declaration 0x2c8fe50
    virtual GameCore::PlayerTypes GetSuzerain() const;
    // XP2 declaration 0x2c8fe70
    virtual int GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const;
    // XP2 declaration 0x2c8fe90
    virtual int GetMostTokensReceived() const;
    // XP2 declaration 0x2c8feb0
    virtual void FillCache(GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer);
protected:
    // XP2 declaration 0x2c8fd40
    virtual void Destroy();
    // XP2 declaration 0x2c8ff00
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8ff10
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8fc30
    static void operator delete(void * p);
    // XP2 declaration 0x2c8fc40
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerInfluence::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerInfluence::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerInfluence::~PlayerInfluence() = default;
}
