#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Trade; }
namespace GameCore::Player { class Trade; }
namespace GameCore::PlayerTrade::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTrade.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerTrade : public GameCore::Interfaces::IPlayerTrade1 {
protected:
    GameCore::Player::Trade * m_pkPlayerTrade;
    const GameCore::Cache::Player::Trade * m_pkCachePlayerTrade;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c90bf0
    PlayerTrade(GameCore::Player::Trade * pkTrade);
    // XP2 declaration 0x2c90c30
    PlayerTrade(const GameCore::Cache::Player::Trade * pkTrade);
    // XP2 declaration 0x2c90c70
    ~PlayerTrade();
    // XP2 declaration 0x2c90c80
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c90cf0
    virtual int GetNumOutgoingRoutes();
    // XP2 declaration 0x2c90d10
    virtual int GetOutgoingRouteCapacity();
    // XP2 declaration 0x2c90d30
    virtual void FillCache(GameCore::PlayerTrade::Reflection::Variants1 * pkBuffer);
protected:
    // XP2 declaration 0x2c90ce0
    virtual void Destroy();
    // XP2 declaration 0x2c90d80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c90d90
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c90bd0
    static void operator delete(void * p);
    // XP2 declaration 0x2c90be0
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerTrade::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerTrade::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerTrade::~PlayerTrade() = default;
}
