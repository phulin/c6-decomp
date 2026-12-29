#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class Culture; }
namespace GameCore::Game { class Culture; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameCulture.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class GameCulture : public GameCore::Interfaces::IGameCulture1 {
    uint m_uiRefCount;
public:
    const GameCore::Game::Culture * m_pkGameCulture;
    const GameCore::Cache::Game::Culture * m_pkCacheGameCulture;
    // XP2 declaration 0x2c87eb0
    GameCulture(const GameCore::Game::Culture & kGameCulture);
    // XP2 declaration 0x2c87ef0
    GameCulture(const GameCore::Cache::Game::Culture & kCacheGameCulture);
    ~GameCulture();
    // XP2 declaration 0x2c87f30
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c87fa0
    virtual bool HasCivic(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2c87fd0
    virtual uint GetNumCivics() const;
    // XP2 declaration 0x2c88000
    virtual int GetCivicCost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2c88030
    virtual int GetActiveCivics(GameCore::Interfaces::CivicList * pkOuput) const;
    // XP2 declaration 0x2c880d0
    virtual int GetCivicPrerequisites(GameCore::CivicTypes eCivic, GameCore::Interfaces::CivicList * pkOuput) const;
protected:
    // XP2 declaration 0x2c87f90
    virtual void Destroy();
    // XP2 declaration 0x2c88190
    unsigned int IncrementReference();
    // XP2 declaration 0x2c881a0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c87e90
    static void operator delete(void * p);
    // XP2 declaration 0x2c87ea0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int GameCulture::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameCulture::~GameCulture() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88190
inline unsigned int GameCulture::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
