#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Instance
namespace GameCore::Cache::Game {
class Instance : public GameCore::Game::IInstance {
private:
    struct Values;
public:
    // XP2 declaration 0x2762b80
    Instance(GameCore::Cache::Context::Instance * pkParent);
    // XP2 declaration 0x2762f30
    // XP2 declaration 0x2763070
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2762b40
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2762b50
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2788830
    GameCore::Cache::Game::GameID GetComponentID() const;
    // XP2 declaration 0x2763090
    const GameCore::Cache::Context::Instance & GetParent() const;
    // XP2 declaration 0x27630a0
    GameCore::Cache::Context::Instance & EditParent();
    // XP2 declaration 0x27630b0
    void Initialize(const GameCore::Game::Instance * pkGame, bool bInitializeChildObjects);
    // XP2 declaration 0x27633d0
    void Uninitialize();
    // XP2 declaration 0x2763530
    void Update(const GameCore::Game::Instance * pkGame, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2763820
    void Update(const GameCore::Cache::Game::EventStream::GameEntry & kEntry);
    // XP2 declaration 0x2763840
    void Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEntry);
    // XP2 declaration 0x27247d0
    int GetCurrentGameTurn() const;
    // XP2 declaration 0x278ad20
    int GetMaxGameTurns() const;
    // XP2 declaration 0x278ad30
    int GetGameEndTurn() const;
    // XP2 declaration 0x2722710
    GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x2722720
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2722730
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27226d0
    const GameCore::Cache::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27226e0
    const GameCore::Cache::Player::Manager & GetPlayerManager() const;
    // XP2 declaration 0x2788ac0
    const GameCore::Cache::Trade::Manager & GetTradeManager() const;
    // XP2 declaration 0x2788d40
    const GameCore::Cache::Game::GreatPeople & GetGreatPeople() const;
    // XP2 declaration 0x2788fc0
    const GameCore::Cache::Quests::Manager & GetQuestsManager() const;
    // XP2 declaration 0x2789240
    const GameCore::Cache::Game::Gossip::Manager & GetGossipManager() const;
    // XP2 declaration 0x278a140
    const GameCore::Cache::Game::Religion & GetReligion() const;
    // XP2 declaration 0x280e560
    const GameCore::Cache::Game::History::Manager & GetHistoryManager() const;
    // XP2 declaration 0x280e7c0
    const GameCore::Cache::Game::Eras & GetEras() const;
    // XP2 declaration 0x27226c0
    const GameCore::Cache::Map::Instance & GetMap() const;
    // No separate body
    const GameCore::Cache::ObjectPairing::Manager & GetObjectPairingManager() const;
    // XP2 declaration 0x27894c0
    const GameCore::Cache::Game::Fallout::Manager & GetFalloutManager() const;
    // XP2 declaration 0x2789ec0
    const GameCore::Cache::Game::NationalParks & GetNationalParks() const;
    // XP2 declaration 0x278a5a0
    const GameCore::Cache::Game::VictoryManager & GetVictoryManager() const;
    // XP2 declaration 0x278a3c0
    const GameCore::Cache::Game::DiplomaticRelations & GetGameDiplomacy() const;
    // XP2 declaration 0x280e2e0
    const GameCore::Cache::Emergency::Manager & GetEmergencyManager();
    // XP2 declaration 0x278a930
    const GameCore::Cache::Game::Techs & GetTechs() const;
    // XP2 declaration 0x278ab90
    const GameCore::Cache::Game::Culture & GetCulture() const;
    // XP2 declaration 0x2789740
    const GameCore::Cache::Game::HeroesManager & GetHeroesManager() const;
    // XP2 declaration 0x27899c0
    const GameCore::Cache::Game::Economic::Manager & GetEconomicManager() const;
    // XP2 declaration 0x2789c40
    const GameCore::Cache::Barbarian::Manager & GetBarbarianManager() const;
    // XP2 declaration 0x27638a0
    bool IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27638b0
    bool IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27638f0
    GameCore::TurnPhaseTypes GetCurrentTurnPhase() const;
    // XP2 declaration 0x2763900
    const char * GetCurrentTurnPhaseName() const;
    // XP2 declaration 0x2763910
    const char * GetCurrentTurnPhaseSound() const;
    // XP2 declaration 0x2763930
    const char * GetCurrentTurnSegmentName() const;
    // XP2 declaration 0x2763920
    GameCore::TurnSegmentTypes GetCurrentTurnSegment() const;
    // XP2 declaration 0x27638c0
    GameCore::GreatWorkTypes GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex iIndex) const;
    // XP2 declaration 0x2722750
    GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2722780
    GameCore::Cache::Player::Manager & EditPlayerManager();
    // No separate body
    GameCore::Cache::Trade::Manager & EditTradeManager();
    // XP2 declaration 0x2759580
    GameCore::Cache::Game::GreatPeople & EditGreatPeople();
    // No separate body
    GameCore::Cache::Quests::Manager & EditQuestsManager();
    // No separate body
    GameCore::Cache::Game::Gossip::Manager & EditGossipManager();
    // XP2 declaration 0x27689a0
    GameCore::Cache::Game::Religion & EditReligion();
    // XP2 declaration 0x27600b0
    GameCore::Cache::Game::History::Manager & EditHistoryManager();
    // XP2 declaration 0x274d820
    GameCore::Cache::Game::Eras & EditEras();
    // XP2 declaration 0x2722740
    GameCore::Cache::Map::Instance & EditMap();
    // XP2 declaration 0x27c5130
    GameCore::Cache::ObjectPairing::Manager & EditObjectPairingManager();
    // XP2 declaration 0x2753610
    GameCore::Cache::Game::Fallout::Manager & EditFalloutManager();
    // XP2 declaration 0x27657b0
    GameCore::Cache::Game::NationalParks & EditNationalParks();
    // XP2 declaration 0x276b730
    GameCore::Cache::Game::VictoryManager & EditVictoryManager();
    // No separate body
    GameCore::Cache::Game::DiplomaticRelations & EditGameDiplomacy();
    // XP2 declaration 0x27292a0
    GameCore::Cache::Emergency::Manager & EditEmergencyManager();
    // No separate body
    GameCore::Cache::Game::Techs & EditTechs();
    // No separate body
    GameCore::Cache::Game::Culture & EditCulture();
    // XP2 declaration 0x275c820
    GameCore::Cache::Game::HeroesManager & EditHeroesManager();
    // XP2 declaration 0x2748d30
    GameCore::Cache::Game::Economic::Manager & EditEconomicManager();
    // No separate body
    GameCore::Cache::Barbarian::Manager & EditBarbarianManager();
    // No separate body
    Data::TypedVariantMap & EditProperties();
    // XP2 declaration 0x278a5b0
    const Data::TypedVariantMap & GetProperties() const;
    // XP2 declaration 0x2763380
    static void Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27633c0
    static void Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27639e0
    uint RegisterComponent(const char * pszComponentName, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x27639c0
    virtual void RegisterComponents();  // virtual slot 4
    // XP2 declaration 0x2763b10
    virtual void CreateComponents();  // virtual slot 5
protected:
    // XP2 declaration 0x2763940
    virtual GameCore::Cache::Map::Instance * CreateMap();  // virtual slot 6
    GameCore::Cache::Context::Instance * m_pkParent;  // offset 0x20
    GameCore::Cache::Game::Instance::Values m_kValues;  // offset 0x28
    GameCore::Cache::Player::Manager m_kPlayerManager;  // offset 0x38
    GameCore::Cache::Trade::Manager m_kTradeManager;  // offset 0x1700
    GameCore::Cache::Game::GreatPeople m_kGreatPeople;  // offset 0x1708
    GameCore::Cache::Quests::Manager m_kQuestsManager;  // offset 0x1748
    GameCore::Cache::Game::Religion m_kReligion;  // offset 0x1750
    GameCore::Cache::Game::History::Manager m_kHistoryManager;  // offset 0x1770
    GameCore::Cache::Game::Eras m_kEras;  // offset 0x1790
    GameCore::Cache::Map::Instance * m_pkMap;  // offset 0xa8b0
    GameCore::Cache::ObjectPairing::Manager m_kObjectPairing;  // offset 0xa8b8
    GameCore::Cache::Game::Gossip::Manager m_kGossipManager;  // offset 0xa918
    GameCore::Cache::Game::Fallout::Manager m_kFalloutManager;  // offset 0xa980
    GameCore::Cache::Game::NationalParks m_kNationalParks;  // offset 0xa9d0
    GameCore::Cache::Game::VictoryManager * m_pkVictoryManager;  // offset 0xa9f0
    GameCore::Cache::Game::DiplomaticRelations m_kGameDiplomacy;  // offset 0xa9f8
    GameCore::Cache::Emergency::Manager m_kEmergencyManager;  // offset 0xaa20
    GameCore::Cache::Game::Techs m_kTechs;  // offset 0xaa50
    GameCore::Cache::Game::Culture m_kCulture;  // offset 0xaa70
    GameCore::Cache::Game::HeroesManager m_kHeroesManager;  // offset 0xaa90
    GameCore::Cache::Game::Economic::Manager m_kEconomicManager;  // offset 0xaad8
    GameCore::Cache::Barbarian::Manager m_kBarbarianManager;  // offset 0xab80
    Data::TypedVariantMap m_kProperties;  // offset 0xab88
private:
    struct ComponentEntry;
    using ComponentRegistry = std::__1::vector<GameCore::Cache::Game::Instance::ComponentEntry, std::__1::allocator<GameCore::Cache::Game::Instance::ComponentEntry> >;
protected:
    GameCore::Cache::Game::Instance::ComponentRegistry m_kComponentRegistry;  // offset 0xabe0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Instance::ComponentEntry
namespace GameCore::Cache::Game {
struct Instance::ComponentEntry {
public:
    // XP2 declaration 0x2763cf0
    ComponentEntry();
    // XP2 declaration 0x2763d10
    ~ComponentEntry();
    // XP2 declaration 0x2763fd0
    ComponentEntry(GameCore::Cache::Game::Instance::ComponentEntry &&);
    // XP2 declaration 0x27641a0
    ComponentEntry(const GameCore::Cache::Game::Instance::ComponentEntry &);
    uint m_uiID;  // offset 0x0
    String::BasicA m_szID;  // offset 0x8
    GameCore::Game::CreateComponentFunc m_kCreator;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Instance::Values
namespace GameCore::Cache::Game {
struct Instance::Values {
public:
    GameCore::Game::Reflection::Constants1 m_kConstants;  // offset 0x0
    GameCore::Game::Reflection::Variants1 m_kVariants;  // offset 0xc
};
}
#endif // XP2 scaffold
