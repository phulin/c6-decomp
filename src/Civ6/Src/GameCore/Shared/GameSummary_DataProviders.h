#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GameSummary {

template<class BaseTypeT>
class Registry {
    using Types = std::vector<std::unique_ptr<BaseTypeT, std::default_delete<BaseTypeT> >, std::allocator<std::unique_ptr<BaseTypeT, std::default_delete<BaseTypeT> > > >;
public:
    // XP2 declaration 0x2645980
    static Types & GetTypes();
    // XP2 declaration 0x2645910
    // XP2 declaration 0x2dcba40
    // XP2 declaration 0x2dd1960
    template<class MethodT0>
    static void Register();
};

template<class BaseTypeT, class T>
class AutoRegister {
public:
    // XP2 declaration 0x2645760
    // XP2 declaration 0x2dcba10
    // XP2 declaration 0x2dd1930
    AutoRegister();
};

} // namespace GameCore::GameSummary

namespace GameCore::GameSummary { class Instance; }

namespace GameCore::GameSummary {

class IDataProvider {
public:
    // XP2 declaration 0x2645d00
    // XP2 declaration 0x2645d10
    virtual ~IDataProvider();
    virtual bool Initialize(GameCore::GameSummary::Instance *) = 0;
    virtual void Shutdown() = 0;
    virtual void ProvideData() = 0;
};

} // namespace GameCore::GameSummary

namespace GameCore::Game { class Instance; }
namespace GameCore::GameSummary { class Instance; }
namespace GameCore::Message { class Handle; }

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

namespace GameCore::Game { class Instance; }
namespace GameCore::GameSummary { class Instance; }
namespace GameCore::Message { class Handle; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::GameSummary {

class TurnDataProvider : public GameCore::GameSummary::IDataProvider {
    GameCore::GameSummary::Instance * m_GameSummary;
    std::vector<GameCore::Message::Handle, std::allocator<GameCore::Message::Handle> > m_Handles;
public:
    // XP2 declaration 0x26458c0
    virtual bool CanInitialize() const;
    // XP2 declaration 0x2d343f0
    virtual bool Initialize(GameCore::GameSummary::Instance * instance);
    // XP2 declaration 0x2d34500
    virtual void Shutdown();
    // XP2 declaration 0x2d34900
    virtual void ProvideData();
protected:
    // XP2 declaration 0x2d34910
    virtual bool Initialize(GameCore::Game::Instance & game);
    // XP2 declaration 0x26458d0
    virtual bool IncludeMajors() const;
    // XP2 declaration 0x26458e0
    virtual bool IncludeMinors() const;
    // XP2 declaration 0x26458f0
    virtual bool IncludeTrivial() const;
    // XP2 declaration 0x2d34920
    virtual void CollectGameTurnData(GameCore::Game::Instance & game, int iTurn);
    // XP2 declaration 0x2d34930
    virtual void CollectPlayerTurnData(GameCore::Player::Instance & player, int iTurn);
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
};

// Linux XP2 template GameSummary.Registry.GetTypes
// Linux XP2 RVA 0x2645980
template<class BaseTypeT>
typename Registry<BaseTypeT>::Types& Registry<BaseTypeT>::GetTypes() {
    static Types ms_types;
    return ms_types;
}

// Linux XP2 template GameSummary.Registry.Register
// Linux XP2 RVA 0x2645910
template<class BaseTypeT>
template<class T>
void Registry<BaseTypeT>::Register() {
    GetTypes().emplace_back(new T());
}

// Linux XP2 template GameSummary.AutoRegister.AutoRegister
// Linux XP2 RVA 0x2645760
template<class BaseTypeT, class T>
AutoRegister<BaseTypeT, T>::AutoRegister() {
    Registry<BaseTypeT>::template Register<T>();
}

} // namespace GameCore::GameSummary

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2d34910
inline bool TurnDataProvider::Initialize(GameCore::Game::Instance & game) {
    return true;
}

} // namespace GameCore::GameSummary
