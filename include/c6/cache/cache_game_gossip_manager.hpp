#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Gossip::Manager
namespace GameCore::Cache::Game::Gossip {
class Manager {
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
    GameCore::Cache::Game::Gossip::TurnVisibilityRef m_pkEmptyVisibility;  // offset 0x0
    GameCore::Cache::Game::Gossip::OccurrenceList m_gossipItems;  // offset 0x10
    GameCore::Cache::Game::Gossip::TurnVisibilityList m_turnVisibilities;  // offset 0x28
    GameCore::Cache::Game::Gossip::OccurrenceStringList m_kCachedStrings;  // offset 0x40
    const GameCore::Game::Gossip::Manager * m_pkParent;  // offset 0x60
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Gossip::OccurenceString
namespace GameCore::Cache::Game::Gossip {
struct OccurenceString {
public:
    // XP2 declaration 0x2757170
    OccurenceString();
    // XP2 declaration 0x2757180
    ~OccurenceString();
    // XP2 declaration 0x2757b70
    OccurenceString(const GameCore::Cache::Game::Gossip::OccurenceString &);
    Localization::String m_String;  // offset 0x0
    uint m_uiTurn;  // offset 0x80
    GameCore::PlayerTypes m_eOtherPlayer;  // offset 0x84
    GameCore::GossipTypes m_eType;  // offset 0x88
    // XP2 declaration 0x278efb0
    Localization::String & GetShort();
    // No separate body
    Localization::String & GetLong();
    // XP2 declaration 0x278efc0
    int32 GetType();
    // XP2 declaration 0x278efa0
    uint GetTurn() const;
    // No separate body
    GameCore::PlayerTypes GetOtherPlayerID() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Gossip::OccurrenceStringList
namespace GameCore::Cache::Game::Gossip {
class OccurrenceStringList : public eastl::list<GameCore::Cache::Game::Gossip::OccurenceString, eastl::allocator> {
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
protected:
    GameCore::PlayerTypes m_eViewingPlayer;  // offset 0x14
    GameCore::PlayerTypes m_eViewedPlayer;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Gossip::VisibleOccurrencEntry
namespace GameCore::Cache::Game::Gossip {
struct VisibleOccurrencEntry {
public:
    // XP2 declaration 0x2756e90
    ~VisibleOccurrencEntry();
    // XP2 declaration 0x2757910
    VisibleOccurrencEntry(const GameCore::Cache::Game::Gossip::VisibleOccurrencEntry &);
    GameCore::Cache::Game::Gossip::OccurrenceRef m_pkOccurrence;  // offset 0x0
    GameCore::Cache::Game::Gossip::TurnVisibilityRef m_pkVisibility;  // offset 0x10
    // No separate body
    VisibleOccurrencEntry();
    // XP2 declaration 0x2756e50
    VisibleOccurrencEntry(GameCore::Cache::Game::Gossip::OccurrenceRef pkOccurrence, GameCore::Cache::Game::Gossip::TurnVisibilityRef pkVisibility);
};
}
#endif // XP2 scaffold
