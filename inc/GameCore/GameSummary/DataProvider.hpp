#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameCore::GameSummary { class Instance; }
namespace GameCore::Message { class Handle; }

#include "GameCore/GameSummary/IDataProvider.hpp"

namespace GameCore::GameSummary {

class DataProvider : public GameCore::GameSummary::IDataProvider {
    GameCore::GameSummary::Instance * m_GameSummary;
    std::vector<GameCore::Message::Handle, std::allocator<GameCore::Message::Handle> > m_Handles;
public:
    // XP2 declaration 0x2d348c0
    virtual bool CanInitialize() const;
    // XP2 declaration 0x2d342e0
    virtual bool Initialize(GameCore::GameSummary::Instance * instance);
    // XP2 declaration 0x2d34330
    virtual void Shutdown();
    // XP2 declaration 0x2d348b0
    virtual void ProvideData();
    // XP2 declaration 0x2d343b0
    GameCore::GameSummary::Instance & GetGameSummary();
protected:
    // XP2 declaration 0x2d348d0
    virtual bool Initialize(GameCore::Game::Instance & game);
    // XP2 declaration 0x2d343c0
    void Track(GameCore::Message::Handle && handle);
};

} // namespace GameCore::GameSummary
