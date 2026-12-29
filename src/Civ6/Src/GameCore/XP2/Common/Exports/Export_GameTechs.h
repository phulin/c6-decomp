#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class Techs; }
namespace GameCore::Game { class Techs; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameTechs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class GameTechs : public GameCore::Interfaces::IGameTechs1 {
    uint m_uiRefCount;
public:
    const GameCore::Game::Techs * m_pkGameTechs;
    const GameCore::Cache::Game::Techs * m_pkCacheGameTechs;
    // XP2 declaration 0x2c89330
    GameTechs(const GameCore::Game::Techs & kGameTechs);
    // XP2 declaration 0x2c89370
    GameTechs(const GameCore::Cache::Game::Techs & kCacheGameTechs);
    ~GameTechs();
    // XP2 declaration 0x2c893b0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c89420
    virtual bool HasTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c89450
    virtual uint GetNumTechs() const;
    // XP2 declaration 0x2c89480
    virtual int GetTechCost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c894b0
    virtual int GetActiveTechs(GameCore::Interfaces::TechList * pkOuput) const;
    // XP2 declaration 0x2c89550
    virtual int GetTechPrerequisites(GameCore::TechTypes eTech, GameCore::Interfaces::TechList * pkOuput) const;
protected:
    // XP2 declaration 0x2c89410
    virtual void Destroy();
    // XP2 declaration 0x2c89610
    unsigned int IncrementReference();
    // XP2 declaration 0x2c89620
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c89310
    static void operator delete(void * p);
    // XP2 declaration 0x2c89320
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int GameTechs::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameTechs::~GameTechs() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89610
inline unsigned int GameTechs::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
