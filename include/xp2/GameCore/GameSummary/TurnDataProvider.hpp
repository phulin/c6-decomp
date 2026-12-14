#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/GameSummary/IDataProvider.hpp"

namespace xp2::GameCore::GameSummary {

class TurnDataProvider : public GameCore::GameSummary::IDataProvider {
public:
    // XP2 declaration 0x2645870
    // XP2 declaration 0x2d348e0
    virtual ~TurnDataProvider();
    // XP2 declaration 0x26458c0
    virtual bool CanInitialize() const;
protected:
    // XP2 declaration 0x26458d0
    virtual bool IncludeMajors() const;
    // XP2 declaration 0x26458e0
    virtual bool IncludeMinors() const;
    // XP2 declaration 0x26458f0
    virtual bool IncludeTrivial() const;
public:
    // XP2 declaration 0x2645cc0
    TurnDataProvider();
    // XP2 declaration 0x2d343f0
    virtual bool Initialize(GameCore::GameSummary::Instance * instance);
protected:
    // XP2 declaration 0x2d344b0
    void Track(GameCore::Message::Handle && handle);
public:
    // XP2 declaration 0x2d34500
    virtual void Shutdown();
protected:
    // XP2 declaration 0x2d34580
    bool IsValidPlayer(const GameCore::Player::Instance & player) const;
    // XP2 declaration 0x2d345f0
    bool IsValidPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2d34640
    int GetCurrentGameTurn() const;
    // XP2 declaration 0x2d34660
    GameCore::GameSummary::Instance & GetGameSummary();
private:
    // XP2 declaration 0x2d34670
    void OnGameTurnStarted(unsigned int iTurn);
public:
    // XP2 declaration 0x2d34900
    virtual void ProvideData();
protected:
    // XP2 declaration 0x2d34910
    virtual bool Initialize(GameCore::Game::Instance & game);
    // XP2 declaration 0x2d34920
    virtual void CollectGameTurnData(GameCore::Game::Instance & game, int iTurn);
    // XP2 declaration 0x2d34930
    virtual void CollectPlayerTurnData(GameCore::Player::Instance & player, int iTurn);
private:
    GameCore::GameSummary::Instance * m_GameSummary;  // 0x8
    xp2::Type<"std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >"> m_Handles;  // 0x10
};

} // namespace xp2::GameCore::GameSummary
