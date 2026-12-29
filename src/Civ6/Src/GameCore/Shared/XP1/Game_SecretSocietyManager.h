#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Game { class SecretSocietyManager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game { class SecretSociety; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::SecretSociety &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::SecretSociety &);
}

namespace GameCore::Game {

class SecretSociety {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::SecretSociety &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::SecretSociety &);
    friend class SecretSocietyManager;
    GameCore::SecretSocietyTypes m_eType;
    int m_iLevel;
    int m_iTurnFounded;
    GameCore::PlotCoord m_kLocationFounded;
    eastl::vector<GameCore::PlayerTypes, eastl::allocator> m_vMemberPlayers;
    eastl::vector<GameCore::PlayerTypes, eastl::allocator> m_vAwarePlayers;
public:
    // XP2 declaration 0x2dcbe30
    SecretSociety();
    // XP2 declaration 0x2dcbea0
    SecretSociety(GameCore::SecretSocietyTypes eSociety);
    // XP2 declaration 0x2dcbf10
    AutoVariableString toString() const;
};

} // namespace GameCore::Game

namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Governor { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game { class SecretSocietyManager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::SecretSocietyManager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::SecretSocietyManager &);
}

namespace GameCore::Game {

class SecretSocietyManager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::SecretSocietyManager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::SecretSocietyManager &);
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    static const int GAME_SECRETSOCIETYMANAGER_LOGGING = -1832986180;
private:
    FAutoArchiveClassContainer<GameCore::Game::SecretSocietyManager> m_syncArchive;
    FAutoVariable<eastl::vector<GameCore::Game::SecretSociety, eastl::allocator>, GameCore::Game::SecretSocietyManager> m_vSecretSocieties;
    GameCore::Message::Handle m_kOnGovernorAppointedHandle;
    GameCore::Message::Handle m_kOnGameEraChangedHandle;
    GameCore::Message::Handle m_kOnFindWonderHandle;
    GameCore::Message::Handle m_kOnImprovementDestroyedByUnitHandle;
    GameCore::Message::Handle m_kOnPlayerGaveInfluenceTokenHandle;
    GameCore::Message::Handle m_kOnUnitTriggerGoodyHutHandle;
    GameCore::Message::Handle m_kOnDiplomaticVisibilityChangedHandle;
public:
    // XP2 declaration 0x2dcbd00
    static const GameCore::Game::SecretSocietyManager & Get();
    // XP2 declaration 0x2dcbd20
    static GameCore::Game::SecretSocietyManager & Edit();
    // XP2 declaration 0x2dcbd40
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2dcbdc0
    static GameCore::Game::SecretSocietyManager * CreateComponent();
    // XP2 declaration 0x2dcbfb0
    SecretSocietyManager();
    // XP2 declaration 0x2dcc1b0
    // XP2 declaration 0x2dcc240
    virtual ~SecretSocietyManager() = default;
    SecretSocietyManager(const GameCore::Game::SecretSocietyManager &);
    GameCore::Game::SecretSocietyManager & operator=(const GameCore::Game::SecretSocietyManager &);
    // XP2 declaration 0x2dcc260
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2dcc720
    virtual void Uninitialize();
    // XP2 declaration 0x2dcc280
    virtual void Reset();
    // XP2 declaration 0x2dcc7a0
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x2dcc7b0
    GameCore::Game::Instance * EditParent();
    // XP2 declaration 0x2dcd950
    bool IsActive() const;
    // XP2 declaration 0x2dcc7c0
    bool IsMember(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSociety) const;
    // XP2 declaration 0x2dcc920
    GameCore::SecretSocietyTypes GetSocietyMembership(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2dcc9a0
    bool IsMemberOfAnySociety(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2dcc9b0
    bool IsAware(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSociety) const;
    // XP2 declaration 0x2dcca10
    bool IsAwareOfAnySociety(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2dce2b0
    GameCore::SecretSocietyTypes AreMembersOfSameSociety(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2) const;
    // XP2 declaration 0x2dce350
    bool IsKnownMemberOfDifferentSociety(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eOtherPlayer) const;
    // XP2 declaration 0x2dce430
    int GetNumPlayersInSociety(GameCore::SecretSocietyTypes society) const;
    // XP2 declaration 0x2dcc830
    bool IsAllowedToUse(GameCore::PlayerTypes ePlayer) const;
private:
    // XP2 declaration 0x2dcc8c0
    const GameCore::Game::SecretSociety * GetSociety(GameCore::SecretSocietyTypes eSociety) const;
    // XP2 declaration 0x2dcca80
    GameCore::Game::SecretSociety * EditSociety(GameCore::SecretSocietyTypes eSociety);
    // XP2 declaration 0x2dccb90
    void AttemptDiscoverSociety(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSociety, GameCore::PlotCoord kDiscoveryLocation, int iFinalPercentChanceMultiplier);
    // XP2 declaration 0x2dcd090
    void DiscoverSociety(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSociety, GameCore::PlotCoord kDiscoveryLocation);
    // XP2 declaration 0x2dcd310
    void JoinSociety(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSociety);
    // XP2 declaration 0x2dcd7f0
    void LeaveSociety(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSociety);
    // XP2 declaration 0x2dccaf0
    void CreateSociety(GameCore::SecretSocietyTypes eSociety, GameCore::PlotCoord kDiscoveryLocation);
    // XP2 declaration 0x2dcc2a0
    void SubscribeToSignals();
    // XP2 declaration 0x2dcc740
    void UnsubscribeFromSignals();
    // XP2 declaration 0x2dcd970
    void OnGovernorAppointed(const GameCore::Governor::Instance * pkGovernor);
    // XP2 declaration 0x2dcda30
    void OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra);
    // XP2 declaration 0x2dcdca0
    void OnFindWonder(GameCore::PlayerTypes ePlayer, GameCore::FeatureTypes eNaturalWonderFeature, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2dcdda0
    void OnImprovementDestroyedByUnit(GameCore::ImprovementTypes eImprovement, const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dcded0
    void OnPlayerGaveInfluenceToken(const GameCore::Player::Instance * pkPlayer, const GameCore::Player::Instance * pkRecipient, int iTokensGiven, GameCore::PlayerTypes eSuzerainBeforeChange, bool bLevyActiveBeforeGift);
    // XP2 declaration 0x2dce070
    void OnUnitTriggerGoodyHut(const GameCore::Unit::Instance * pkUnit, GameCore::GoodyHutTypes eGoodyHut);
    // XP2 declaration 0x2dce190
    void OnDiplomaticVisibilityChanged(const GameCore::Player::Instance * pkViewingPlayer, const GameCore::Player::Instance * pkViewedPlayer);
    // XP2 declaration 0x2dcc690
    void InitializeLogging();
    // XP2 declaration 0x2dccf70
    void LogEvent(GameCore::SecretSocietyTypes eSociety, ::String::Basic sEvent);
};

inline SecretSociety::SecretSociety(GameCore::SecretSocietyTypes eSociety)
    : m_eType(eSociety), m_iLevel(0), m_iTurnFounded(-1) {
    m_kLocationFounded.SetInvalid();
    m_vMemberPlayers.clear();
    m_vAwarePlayers.clear();
}
}
namespace GameCore::Game {
inline SecretSociety::SecretSociety()
    : m_eType(static_cast<GameCore::SecretSocietyTypes>(-1)), m_iLevel(0), m_iTurnFounded(-1) {
    m_kLocationFounded.SetInvalid();
    m_vMemberPlayers.clear();
    m_vAwarePlayers.clear();
}
}
