#pragma once

#if 0 // XP2 scaffold
// GameCore::GameSummary::XP2PlayerDataProvider
namespace GameCore::GameSummary {
class XP2PlayerDataProvider : public GameCore::GameSummary::TurnDataProvider {
public:
    // XP2 declaration 0x2dd1940
    virtual ~XP2PlayerDataProvider();  // virtual slot 0
    // XP2 declaration 0x2dd19d0
    XP2PlayerDataProvider();
protected:
    // XP2 declaration 0x2dd17f0
    virtual bool Initialize(GameCore::Game::Instance & game);  // virtual slot 6
    // XP2 declaration 0x2dd1800
    virtual void CollectPlayerTurnData(GameCore::Player::Instance & player, int turn);  // virtual slot 11
    // XP2 declaration 0x2dd1920
    void CollectCityTurnData(GameCore::City::Instance & city, int turn);
};
}
#endif // XP2 scaffold
