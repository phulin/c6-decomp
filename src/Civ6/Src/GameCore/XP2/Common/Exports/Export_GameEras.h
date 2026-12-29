#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Eras; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameEras.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class GameEras : public GameCore::Interfaces::IGameEras1 {
    uint m_uiRefCount;
public:
    const GameCore::Game::Eras & m_Eras;
    // XP2 declaration 0x2c881e0
    GameEras(const GameCore::Game::Eras & eras);
    ~GameEras();
    // XP2 declaration 0x2c88210
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c88280
    virtual int GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c88290
    virtual bool HasGoldenAge(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c882a0
    virtual bool HasDarkAge(GameCore::PlayerTypes ePlayer) const;
protected:
    // XP2 declaration 0x2c88270
    virtual void Destroy();
    // XP2 declaration 0x2c882d0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c882e0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c881c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c881d0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int GameEras::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameEras::~GameEras() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c882d0
inline unsigned int GameEras::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
