#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Governors; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerGovernors.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerGovernors : public GameCore::Interfaces::IPlayerGovernors1 {
    uint m_uiRefCount;
public:
    const GameCore::Player::Governors & m_Governors;
    // XP2 declaration 0x2c8f6b0
    PlayerGovernors(const GameCore::Player::Governors & governors);
    ~PlayerGovernors();
    // XP2 declaration 0x2c8f6e0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8f750
    virtual int GetMinGovernorPromotionsEarned() const;
    // XP2 declaration 0x2c8f820
    virtual int GetMaxGovernorPromotionsEarned() const;
    // XP2 declaration 0x2c8f8f0
    virtual float GetAverageGovernorPromotionsEarned() const;
protected:
    // XP2 declaration 0x2c8f740
    virtual void Destroy();
    // XP2 declaration 0x2c8f9e0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8f9f0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8f690
    static void operator delete(void * p);
    // XP2 declaration 0x2c8f6a0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
