#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/GameSummary/IDataProvider.hpp"

namespace xp2::GameCore::GameSummary {

class DataProvider : public GameCore::GameSummary::IDataProvider {
public:
    // XP2 declaration 0x2d342e0
    virtual bool Initialize(GameCore::GameSummary::Instance * instance);
    // XP2 declaration 0x2d34330
    virtual void Shutdown();
    // XP2 declaration 0x2d343b0
    GameCore::GameSummary::Instance & GetGameSummary();
protected:
    // XP2 declaration 0x2d343c0
    void Track(GameCore::Message::Handle && handle);
public:
    // XP2 declaration 0x2d34860
    // XP2 declaration 0x2d34890
    virtual ~DataProvider();
    // XP2 declaration 0x2d348b0
    virtual void ProvideData();
    // XP2 declaration 0x2d348c0
    virtual bool CanInitialize() const;
protected:
    // XP2 declaration 0x2d348d0
    virtual bool Initialize(GameCore::Game::Instance & game);
private:
    GameCore::GameSummary::Instance * m_GameSummary;  // 0x8
    xp2::Type<"std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >"> m_Handles;  // 0x10
};

} // namespace xp2::GameCore::GameSummary
