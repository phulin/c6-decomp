#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::History { class Manager; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/History/MomentList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/MomentTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Game::History { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::History::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::History::Manager &);
}

namespace GameCore::Game::History {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::History::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::History::Manager &);
    friend class GameCore::Cache::Game::History::Manager;
    using SignalHandlerList = eastl::vector<GameCore::Message::Handle, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    FAutoArchiveClassContainer<GameCore::Game::History::Manager> m_syncArchive;
    FAutoVariable<eastl::vector<GameCore::Game::History::Moment, eastl::allocator>, GameCore::Game::History::Manager> m_vkMomentList;
    FAutoVariable<int, GameCore::Game::History::Manager> m_iTotalMomentsRecorded;
    GameCore::Game::History::Manager::SignalHandlerList m_vSignalHandlers;
public:
    // XP2 declaration 0x29d9f00
    static const GameCore::Game::History::Manager & Get();
    // XP2 declaration 0x29d9f20
    static GameCore::Game::History::Manager & Edit();
    // XP2 declaration 0x29d9f40
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x29d9fc0
    static GameCore::Game::History::Manager * CreateComponent();
    // XP2 declaration 0x29da030
    Manager();
    Manager(const GameCore::Game::History::Manager &);
    GameCore::Game::History::Manager & operator=(const GameCore::Game::History::Manager &);
    // XP2 declaration 0x29da1d0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x29da450
    virtual void Uninitialize();
    // XP2 declaration 0x29dafd0
    virtual void Reset();
    // XP2 declaration 0x29db0d0
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x29dafc0
    GameCore::Game::Instance * EditParent();
    // XP2 declaration 0x29da520
    const GameCore::Game::History::MomentList & GetMomentList() const;
    // XP2 declaration 0x29da530
    const GameCore::Game::History::Moment * GetMomentByID(int iID) const;
    // XP2 declaration 0x29da5d0
    const int GetEraScore(GameCore::MomentTypes moment, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29da670
    void FindPlayerTopMoments(GameCore::EraTypes eGameEra, GameCore::PlayerTypes ePlayer, int iNumMoments, GameCore::Game::History::MomentList & kMoments) const;
    // XP2 declaration 0x29da860
    void FindRivalTopMoments(GameCore::EraTypes eGameEra, GameCore::PlayerTypes eObserver, int iNumMoments, GameCore::Game::History::MomentList & kMoments) const;
    // XP2 declaration 0x29da8f0
    void FindGlobalTopMoments(GameCore::EraTypes eGameEra, int iNumMoments, GameCore::Game::History::MomentList & kMoments) const;
    // XP2 declaration 0x29da970
    void HandleMoment(GameCore::Game::History::Moment & kMoment);
private:
    // XP2 declaration 0x29db020
    GameCore::Game::History::Moment * EditMomentByID(int iID);
    // XP2 declaration 0x29da6d0
    void FindTopMoments(int iNumMoments, GameCore::Game::History::MomentList & kMoments, const std::function<bool (const GameCore::Game::History::Moment &)> & momentFilterFunction) const;
    // XP2 declaration 0x29da220
    void SubscribeToSignals();
    // XP2 declaration 0x29da470
    void UnsubscribeFromSignals();
};

} // namespace GameCore::Game::History
