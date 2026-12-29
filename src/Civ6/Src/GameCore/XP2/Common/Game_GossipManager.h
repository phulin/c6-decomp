#pragma once

#include <memory>
#include <EASTL/hash_map.h>
#include <EASTL/vector.h>
#include "CivTech/SDKSources/EASTL/EASTL/functional.h"

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip {

class TurnVisibility {
    unsigned short m_iTurn;
    char m_cViewingPlayer;
    char m_cViewedPlayer;
    char m_cVisibility;
    char m_cSource;
    int m_iSourceNameIndex;
public:
    // XP2 declaration 0x2756a20
    TurnVisibility();
    // XP2 declaration 0x2756c90
    TurnVisibility(const GameCore::Game::Gossip::TurnVisibility & rhs);
    // XP2 declaration 0x2756fb0
    int GetTurn() const;
    // XP2 declaration 0x29b3160
    void SetTurn(int iNewValue);
    // XP2 declaration 0x2756fc0
    GameCore::PlayerTypes GetViewingPlayer() const;
    // XP2 declaration 0x29b3170
    void SetViewingPlayer(GameCore::PlayerTypes eNewValue);
    // XP2 declaration 0x2756fd0
    GameCore::PlayerTypes GetViewedPlayer() const;
    // XP2 declaration 0x29b3180
    void SetViewedPlayer(GameCore::PlayerTypes eNewValue);
    // XP2 declaration 0x2756e20
    int GetVisibility() const;
    // XP2 declaration 0x29b3190
    void SetVisibility(GameCore::DiplomaticVisibilityTypes eNewValue);
    // XP2 declaration 0x29b3130
    GameCore::DiplomaticVisibilitySources GetSource() const noexcept;
    // XP2 declaration 0x29b31a0
    void SetSource(GameCore::DiplomaticVisibilitySources eNewValue);
    // XP2 declaration 0x29b3140
    int GetSourceNameIndex() const;
    // XP2 declaration 0x29b31b0
    void SetSourceNameIndex(int iNewValue);
    // XP2 declaration 0x29b38b0
    AutoVariableString toString() const;
};

} // namespace GameCore::Game::Gossip

namespace GameCore::Game::Gossip { class TurnVisibility; }

namespace GameCore::Game::Gossip {

using TurnVisibilityRef = std::shared_ptr<GameCore::Game::Gossip::TurnVisibility>;

} // namespace GameCore::Game::Gossip

namespace GameCore::Game::Gossip { struct Occurrence; }

namespace GameCore::Game::Gossip {

using CreateFunc = GameCore::Game::Gossip::Occurrence *();

using SubscribeToSignalsFunc = void ();

using UnsubscribeFromSignalsFunc = void ();

struct RegistrationEntry {
    GameCore::Game::Gossip::CreateFunc * m_pCreate;
    GameCore::Game::Gossip::SubscribeToSignalsFunc * m_pSubscribe;
    GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * m_pUnsubscribe;
    // XP2 declaration 0x29b5980
    RegistrationEntry() = default;
    // XP2 declaration 0x29b3720
    RegistrationEntry(GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe);
};

using RegistrationMap = eastl::hash_map<GameCore::GossipTypes, GameCore::Game::Gossip::RegistrationEntry, eastl::hash<GameCore::GossipTypes>, eastl::equal_to<GameCore::GossipTypes>, eastl::allocator, false>;

} // namespace GameCore::Game::Gossip

namespace GameCore::Cache::Game::Gossip { class Manager; }
namespace GameCore::Game::Gossip { struct Occurrence; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Game::Gossip { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Gossip::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Gossip::Manager &);
}

namespace GameCore::Game::Gossip {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Gossip::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Gossip::Manager &);
    friend class GameCore::Cache::Game::Gossip::Manager;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    FAutoArchiveClassContainer<GameCore::Game::Gossip::Manager> m_syncArchive;
    GameCore::Game::Gossip::RegistrationMap m_kRegisteredHandlers;
    GameCore::Message::Handle m_turnStartHandle;
    GameCore::Game::Gossip::OccurrenceList m_queuedGossips;
    GameCore::Game::Gossip::TurnVisibility m_emptyVisibility;
    GameCore::Game::Gossip::OccurrenceList m_gossipItems;
    FAutoVariable<eastl::vector<GameCore::Game::Gossip::TurnVisibility, eastl::allocator>, GameCore::Game::Gossip::Manager> m_turnVisibilities;
public:
    // XP2 declaration 0x29b13d0
    static const GameCore::Game::Gossip::Manager & Get();
    // XP2 declaration 0x29b13f0
    static GameCore::Game::Gossip::Manager & Edit();
    // XP2 declaration 0x29b1410
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x29b1490
    static GameCore::Game::Gossip::Manager * CreateComponent();
    // XP2 declaration 0x29b1500
    Manager();
    // XP2 declaration 0x29b1890
    // XP2 declaration 0x29b18f0
    virtual ~Manager();
    // XP2 declaration 0x29b1910
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x29b1aa0
    virtual void Uninitialize();
    // XP2 declaration 0x29b1b80
    virtual void Reset();
    // XP2 declaration 0x29b1bb0
    void AddTurnVisibility(GameCore::Game::Gossip::TurnVisibility kTurnRecord);
    // XP2 declaration 0x29b1e10
    const GameCore::Game::Gossip::TurnVisibility & GetMostRecent(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) const;
    // XP2 declaration 0x29b25d0
    void AddGossipItem(GameCore::Game::Gossip::OccurrenceRef pkItem);
    // XP2 declaration 0x29b2c60
    GameCore::Game::Gossip::Occurrence * CreateOccurrence(GameCore::GossipTypes eType);
    // XP2 declaration 0x29b2c10
    void RegisterType(GameCore::GossipTypes eType, GameCore::Game::Gossip::CreateFunc * pCreate, GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe, GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe);
private:
    // XP2 declaration 0x29b1990
    void SubscribeToSignals();
    // XP2 declaration 0x29b1ac0
    void UnsubscribeToSignals();
    // XP2 declaration 0x29b1f60
    void OnTurnStart(const GameCore::Player::Instance *);
    // XP2 declaration 0x29b2670
    void ReportGossip(GameCore::Game::Gossip::OccurrenceRef pkItem);
    // XP2 declaration 0x29b2420
    void SendGossip(GameCore::PlayerTypes ePlayer, const GameCore::Game::Gossip::OccurrenceRef pkItem);
    // XP2 declaration 0x29b2840
    bool FormatGossip(Localization::String & result, const GameCore::Game::Gossip::OccurrenceRef pkItem, const GameCore::Game::Gossip::TurnVisibility & kVis) const;
    // XP2 declaration 0x29b1ef0
    int ChooseNewSource(GameCore::PlayerTypes ePlayer, GameCore::DiplomaticSourceTypes eSourceType);
};

// Linux XP2 RVA 0x2756a20
inline TurnVisibility::TurnVisibility() : m_iTurn(0), m_cViewingPlayer(-1), m_cViewedPlayer(-1),
      m_cVisibility(-1), m_cSource(-1), m_iSourceNameIndex(-1) {}

// Linux XP2 RVA 0x2756c90
inline TurnVisibility::TurnVisibility(const TurnVisibility& rhs)
    : m_iTurn(rhs.m_iTurn), m_cViewingPlayer(rhs.m_cViewingPlayer),
      m_cViewedPlayer(rhs.m_cViewedPlayer), m_cVisibility(rhs.m_cVisibility),
      m_cSource(rhs.m_cSource), m_iSourceNameIndex(rhs.m_iSourceNameIndex) {}

// Linux XP2 RVA 0x2756e20
inline int TurnVisibility::GetVisibility() const {
    return m_cVisibility;
}

// Linux XP2 RVA 0x2756fd0
inline GameCore::PlayerTypes TurnVisibility::GetViewedPlayer() const {
    return static_cast<GameCore::PlayerTypes>(m_cViewedPlayer);
}

inline int TurnVisibility::GetTurn() const {
    return m_iTurn;
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetTurn(int iNewValue) {
    m_iTurn = iNewValue;
}
}
namespace GameCore::Game::Gossip {
inline GameCore::PlayerTypes TurnVisibility::GetViewingPlayer() const {
    return static_cast<GameCore::PlayerTypes>(m_cViewingPlayer);
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetViewingPlayer(GameCore::PlayerTypes eNewValue) {
    m_cViewingPlayer = static_cast<char>(eNewValue);
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetViewedPlayer(GameCore::PlayerTypes eNewValue) {
    m_cViewedPlayer = static_cast<char>(eNewValue);
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetVisibility(GameCore::DiplomaticVisibilityTypes eNewValue) {
    m_cVisibility = static_cast<char>(eNewValue);
}
}
namespace GameCore::Game::Gossip {
inline GameCore::DiplomaticVisibilitySources TurnVisibility::GetSource() const noexcept {
    return static_cast<GameCore::DiplomaticVisibilitySources>(m_cSource);
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetSource(GameCore::DiplomaticVisibilitySources eNewValue) {
    m_cSource = static_cast<char>(eNewValue);
}
}
namespace GameCore::Game::Gossip {
inline int TurnVisibility::GetSourceNameIndex() const {
    return m_iSourceNameIndex;
}
}
namespace GameCore::Game::Gossip {
inline void TurnVisibility::SetSourceNameIndex(int iNewValue) {
    m_iSourceNameIndex = iNewValue;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Gossip {
inline AutoVariableString TurnVisibility::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iTurn = %i, m_cViewingPlayer = %i, m_cViewedPlayer = %i, m_cVisibility = %i, m_cSource = %i, m_iSourceNameIndex = %i",
        GetTurn(), GetViewingPlayer(), GetViewedPlayer(), GetVisibility(), GetSource(),
        GetSourceNameIndex());
    return text;
}
}

namespace GameCore::Game::Gossip {
inline RegistrationEntry::RegistrationEntry(CreateFunc* pCreate, SubscribeToSignalsFunc* pSubscribe,
                                     UnsubscribeFromSignalsFunc* pUnsubscribe)
    : m_pCreate(pCreate), m_pSubscribe(pSubscribe), m_pUnsubscribe(pUnsubscribe) {}
}
