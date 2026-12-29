#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"

namespace GameCore::Cache::Game::Gossip {

using OccurrenceRef = GameCore::Game::Gossip::OccurrenceRef;

using OccurrenceList = GameCore::Game::Gossip::OccurrenceList;

} // namespace GameCore::Cache::Game::Gossip

#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"

namespace GameCore::Cache::Game::Gossip {

using TurnVisibilityRef = GameCore::Game::Gossip::TurnVisibilityRef;

struct VisibleOccurrencEntry {
    GameCore::Cache::Game::Gossip::OccurrenceRef m_pkOccurrence;
    GameCore::Cache::Game::Gossip::TurnVisibilityRef m_pkVisibility;
    VisibleOccurrencEntry();
    // XP2 declaration 0x2756e50
    VisibleOccurrencEntry(GameCore::Cache::Game::Gossip::OccurrenceRef pkOccurrence, GameCore::Cache::Game::Gossip::TurnVisibilityRef pkVisibility);
};

} // namespace GameCore::Cache::Game::Gossip

namespace GameCore::Cache::Game::Gossip { struct VisibleOccurrencEntry; }

namespace GameCore::Cache::Game::Gossip {

using VisibleOccurrencList = eastl::list<GameCore::Cache::Game::Gossip::VisibleOccurrencEntry, eastl::allocator>;

} // namespace GameCore::Cache::Game::Gossip

namespace GameCore::Game::Gossip { class TurnVisibility; }

namespace GameCore::Cache::Game::Gossip {

using TurnVisibilityList = eastl::list<std::shared_ptr<GameCore::Game::Gossip::TurnVisibility>, eastl::allocator>;

} // namespace GameCore::Cache::Game::Gossip

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Game::Gossip {

struct OccurenceString {
    Localization::String m_String;
    uint m_uiTurn;
    GameCore::PlayerTypes m_eOtherPlayer;
    GameCore::GossipTypes m_eType;
    // XP2 declaration 0x278efb0
    Localization::String & GetShort();
    Localization::String & GetLong();
    // XP2 declaration 0x278efc0
    int32 GetType();
    // XP2 declaration 0x278efa0
    uint GetTurn() const;
    GameCore::PlayerTypes GetOtherPlayerID() const;
    OccurenceString();
};

// Linux XP2 RVA 0x2757170
 inline OccurenceString::OccurenceString() = default;

} // namespace GameCore::Cache::Game::Gossip

namespace GameCore::Cache::Game::Gossip { struct OccurenceString; }

namespace GameCore::Cache::Game::Gossip {

class OccurrenceStringList : public eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator> {
protected:
    GameCore::PlayerTypes m_eViewingPlayer;
    GameCore::PlayerTypes m_eViewedPlayer;
public:
    // XP2 declaration 0x2755fc0
    OccurrenceStringList();
    // XP2 declaration 0x2756ff0
    GameCore::PlayerTypes GetViewingPlayer() const;
    // XP2 declaration 0x2755fe0
    void SetViewingPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2757010
    GameCore::PlayerTypes GetViewedPlayer() const;
    // XP2 declaration 0x2755ff0
    void SetViewedPlayer(GameCore::PlayerTypes ePlayer);
};

} // namespace GameCore::Cache::Game::Gossip

namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Cache::Game::Gossip {

class Manager {
    GameCore::Cache::Game::Gossip::TurnVisibilityRef m_pkEmptyVisibility;
    GameCore::Cache::Game::Gossip::OccurrenceList m_gossipItems;
    GameCore::Cache::Game::Gossip::TurnVisibilityList m_turnVisibilities;
    GameCore::Cache::Game::Gossip::OccurrenceStringList m_kCachedStrings;
    const GameCore::Game::Gossip::Manager * m_pkParent;
public:
    // XP2 declaration 0x2756000
    Manager();
    // XP2 declaration 0x2756100
    ~Manager();
    // XP2 declaration 0x2756130
    void Initialize(const GameCore::Game::Gossip::Manager * pkParent);
    // XP2 declaration 0x27562e0
    void Uninitialize();
    // XP2 declaration 0x2756140
    void Update(const GameCore::Game::Gossip::Manager * pkParent, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2756310
    void GetVisibleGossip(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer, GameCore::Cache::Game::Gossip::VisibleOccurrencList & kVisibleGossips);
    // XP2 declaration 0x2756690
    GameCore::Cache::Game::Gossip::OccurrenceStringList & GetVisibleGossipStrings(GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer);
    // XP2 declaration 0x2756520
    GameCore::Cache::Game::Gossip::TurnVisibilityRef GetVisibilityForTurn(int iTurn, GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) const;
private:
    // XP2 declaration 0x27566d0
    void PopulateVisibileGossipStringList(GameCore::Cache::Game::Gossip::OccurrenceStringList & kStringList);
};

inline uint OccurenceString::GetTurn() const { return m_uiTurn; }
}
namespace GameCore::Cache::Game::Gossip {
inline Localization::String & OccurenceString::GetShort() { return m_String; }
}
namespace GameCore::Cache::Game::Gossip {
inline int32 OccurenceString::GetType() { return static_cast<int32_t>(m_eType); }
}

#ifdef _MSC_VER
namespace GameCore::Cache::Game::Gossip {

inline VisibleOccurrencEntry::VisibleOccurrencEntry() = default;

inline PlayerTypes OccurrenceStringList::GetViewedPlayer() const { return m_eViewedPlayer; }

inline PlayerTypes OccurrenceStringList::GetViewingPlayer() const { return m_eViewingPlayer; }

} // namespace GameCore::Cache::Game::Gossip
#endif
