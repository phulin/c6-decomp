#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::History { class Manager; }
namespace GameCore::Game::History { class Moment; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameHistoryManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class GameHistoryManager : public GameCore::Interfaces::IGameHistoryManager1 {
protected:
    const GameCore::Game::History::Manager & m_GameHistoryManager;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c884e0
    GameHistoryManager(const GameCore::Game::History::Manager & gameHistoryManager);
    // XP2 declaration 0x2c88510
    ~GameHistoryManager();
    // XP2 declaration 0x2c88520
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c88590
    virtual int GetMajorMomentCountByPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c88650
    virtual int GetMinorMomentCountByPlayer(GameCore::PlayerTypes ePlayer) const;
protected:
    // XP2 declaration 0x2c88610
    bool IsMajor(const GameCore::Game::History::Moment & moment) const;
    // XP2 declaration 0x2c88580
    virtual void Destroy();
    // XP2 declaration 0x2c886f0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88700
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c884c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c884d0
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int GameHistoryManager::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c886f0
inline unsigned int GameHistoryManager::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
