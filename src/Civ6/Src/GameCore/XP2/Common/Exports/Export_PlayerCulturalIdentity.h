#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerCulturalIdentity.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerCulturalIdentity : public GameCore::Interfaces::IPlayerCulturalIdentity1 {
    uint m_uiRefCount;
public:
    const GameCore::Player::Instance & m_Player;
    // XP2 declaration 0x2c8d800
    PlayerCulturalIdentity(const GameCore::Player::Instance & player);
    ~PlayerCulturalIdentity();
    // XP2 declaration 0x2c8d830
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8d8a0
    virtual int GetMinIdentityPerTurn() const;
    // XP2 declaration 0x2c8d9a0
    virtual int GetMaxIdentityPerTurn() const;
    // XP2 declaration 0x2c8daa0
    virtual float GetAverageIdentityPerTurn() const;
    // XP2 declaration 0x2c8dbb0
    virtual int GetMinLoyalty() const;
    // XP2 declaration 0x2c8dcb0
    virtual int GetMaxLoyalty() const;
    // XP2 declaration 0x2c8ddb0
    virtual float GetAverageLoyalty() const;
    // XP2 declaration 0x2c8dea0
    virtual int GetMinLoyaltyPerTurn() const;
    // XP2 declaration 0x2c8dfa0
    virtual int GetMaxLoyaltyPerTurn() const;
    // XP2 declaration 0x2c8e0a0
    virtual float GetAverageLoyaltyPerTurn() const;
protected:
    // XP2 declaration 0x2c8d890
    virtual void Destroy();
    // XP2 declaration 0x2c8e1b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8e1c0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8d7e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8d7f0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int PlayerCulturalIdentity::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerCulturalIdentity::~PlayerCulturalIdentity() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8e1b0
inline unsigned int PlayerCulturalIdentity::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
