#pragma once

#if 0 // XP2 scaffold
// GameCore::GameSummary::AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::GeneralPlayerDataProvider>
namespace GameCore::GameSummary {
class AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::GeneralPlayerDataProvider> {
private:
    /* template argument BaseTypeT = GameCore::GameSummary::IDataProvider */
    /* template argument T = GameCore::GameSummary::GeneralPlayerDataProvider */
public:
    // XP2 declaration 0x2645760
    AutoRegister();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP1PlayerDataProvider>
namespace GameCore::GameSummary {
class AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP1PlayerDataProvider> {
private:
    /* template argument BaseTypeT = GameCore::GameSummary::IDataProvider */
    /* template argument T = GameCore::GameSummary::XP1PlayerDataProvider */
public:
    // XP2 declaration 0x2dcba10
    AutoRegister();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP2PlayerDataProvider>
namespace GameCore::GameSummary {
class AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP2PlayerDataProvider> {
private:
    /* template argument BaseTypeT = GameCore::GameSummary::IDataProvider */
    /* template argument T = GameCore::GameSummary::XP2PlayerDataProvider */
public:
    // XP2 declaration 0x2dd1930
    AutoRegister();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::DataProvider
namespace GameCore::GameSummary {
class DataProvider : public GameCore::GameSummary::IDataProvider {
public:
    // XP2 declaration 0x2d34860
    // XP2 declaration 0x2d34890
    virtual ~DataProvider();  // virtual slot 0
    // XP2 declaration 0x2d348c0
    virtual bool CanInitialize() const;  // virtual slot 5
    // XP2 declaration 0x2d342e0
    virtual bool Initialize(GameCore::GameSummary::Instance * instance);  // virtual slot 2
    // XP2 declaration 0x2d34330
    virtual void Shutdown();  // virtual slot 3
    // XP2 declaration 0x2d348b0
    virtual void ProvideData();  // virtual slot 4
    // XP2 declaration 0x2d343b0
    GameCore::GameSummary::Instance & GetGameSummary();
protected:
    // XP2 declaration 0x2d348d0
    virtual bool Initialize(GameCore::Game::Instance & game);  // virtual slot 6
    // XP2 declaration 0x2d343c0
    void Track(GameCore::Message::Handle && handle);
private:
    GameCore::GameSummary::Instance * m_GameSummary;  // offset 0x8
    std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> > m_Handles;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::IDataProvider
namespace GameCore::GameSummary {
class IDataProvider {
public:
    // XP2 declaration 0x2645cf0
    IDataProvider();
    // XP2 declaration 0x2645d00
    // XP2 declaration 0x2645d10
    virtual ~IDataProvider();  // virtual slot 0
    // No separate body
    virtual bool Initialize(GameCore::GameSummary::Instance *) = 0;  // virtual slot 2
    // No separate body
    virtual void Shutdown() = 0;  // virtual slot 3
    // No separate body
    virtual void ProvideData() = 0;  // virtual slot 4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>
namespace GameCore::GameSummary {
class Registry<GameCore::GameSummary::IDataProvider> {
private:
    /* template argument BaseTypeT = GameCore::GameSummary::IDataProvider */
    using Types = std::__1::vector<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> >, std::__1::allocator<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> > > >;
public:
    // XP2 declaration 0x2645910
    static void Register<GameCore::GameSummary::GeneralPlayerDataProvider>();
    // XP2 declaration 0x2dcba40
    static void Register<GameCore::GameSummary::XP1PlayerDataProvider>();
    // XP2 declaration 0x2dd1960
    static void Register<GameCore::GameSummary::XP2PlayerDataProvider>();
    // XP2 declaration 0x2645980
    static GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Types & GetTypes();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::TurnDataProvider
namespace GameCore::GameSummary {
class TurnDataProvider : public GameCore::GameSummary::IDataProvider {
public:
    // XP2 declaration 0x2645870
    // XP2 declaration 0x2d348e0
    virtual ~TurnDataProvider();  // virtual slot 0
    // XP2 declaration 0x2645cc0
    TurnDataProvider();
    // XP2 declaration 0x26458c0
    virtual bool CanInitialize() const;  // virtual slot 5
    // XP2 declaration 0x2d343f0
    virtual bool Initialize(GameCore::GameSummary::Instance * instance);  // virtual slot 2
    // XP2 declaration 0x2d34500
    virtual void Shutdown();  // virtual slot 3
    // XP2 declaration 0x2d34900
    virtual void ProvideData();  // virtual slot 4
protected:
    // XP2 declaration 0x2d34910
    virtual bool Initialize(GameCore::Game::Instance & game);  // virtual slot 6
    // XP2 declaration 0x26458d0
    virtual bool IncludeMajors() const;  // virtual slot 7
    // XP2 declaration 0x26458e0
    virtual bool IncludeMinors() const;  // virtual slot 8
    // XP2 declaration 0x26458f0
    virtual bool IncludeTrivial() const;  // virtual slot 9
    // XP2 declaration 0x2d34920
    virtual void CollectGameTurnData(GameCore::Game::Instance & game, int iTurn);  // virtual slot 10
    // XP2 declaration 0x2d34930
    virtual void CollectPlayerTurnData(GameCore::Player::Instance & player, int iTurn);  // virtual slot 11
    // XP2 declaration 0x2d34580
    bool IsValidPlayer(const GameCore::Player::Instance & player) const;
    // XP2 declaration 0x2d345f0
    bool IsValidPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2d34640
    int GetCurrentGameTurn() const;
    // XP2 declaration 0x2d344b0
    void Track(GameCore::Message::Handle && handle);
    // XP2 declaration 0x2d34660
    GameCore::GameSummary::Instance & GetGameSummary();
private:
    // XP2 declaration 0x2d34670
    void OnGameTurnStarted(uint iTurn);
    GameCore::GameSummary::Instance * m_GameSummary;  // offset 0x8
    std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> > m_Handles;  // offset 0x10
};
}
#endif // XP2 scaffold
