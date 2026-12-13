#pragma once

#if 0 // XP2 scaffold
// GameCore::GameSummary::XP1PlayerDataProvider
namespace GameCore::GameSummary {
class XP1PlayerDataProvider : public GameCore::GameSummary::TurnDataProvider {
public:
    // XP2 declaration 0x2dcba20
    virtual ~XP1PlayerDataProvider();  // virtual slot 0
    // XP2 declaration 0x2dcbab0
    XP1PlayerDataProvider();
protected:
    // XP2 declaration 0x2dcb9e0
    virtual bool Initialize(GameCore::Game::Instance & game);  // virtual slot 6
    // XP2 declaration 0x2dcb9f0
    virtual void CollectPlayerTurnData(GameCore::Player::Instance & player, int turn);  // virtual slot 11
    // XP2 declaration 0x2dcba00
    void CollectCityTurnData(GameCore::City::Instance & city, int turn);
};
}
#endif // XP2 scaffold
