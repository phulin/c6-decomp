#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Stats; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameStats.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class GameStats : public GameCore::Interfaces::IGameStats1 {
    uint m_uiRefCount;
public:
    const GameCore::Game::Stats & m_Stats;
    // XP2 declaration 0x2c88c90
    GameStats(const GameCore::Game::Stats & stats);
    ~GameStats();
    // XP2 declaration 0x2c88cc0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c88d30
    virtual int GetTotalAlliancesFormed() const;
    // XP2 declaration 0x2c88d40
    virtual int GetTotalEmergencyAlliances() const;
    // XP2 declaration 0x2c88d50
    virtual int GetTotalFreeCities() const;
    // XP2 declaration 0x2c88d60
    virtual int GetSmallestEmergencyAllianceSize() const;
    // XP2 declaration 0x2c88d70
    virtual int GetLargestEmergencyAllianceSize() const;
    // XP2 declaration 0x2c88d80
    virtual float GetAverageEmergencyAllianceSize() const;
protected:
    // XP2 declaration 0x2c88d20
    virtual void Destroy();
    // XP2 declaration 0x2c88db0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88dc0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88c70
    static void operator delete(void * p);
    // XP2 declaration 0x2c88c80
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int GameStats::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameStats::~GameStats() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88db0
inline unsigned int GameStats::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
