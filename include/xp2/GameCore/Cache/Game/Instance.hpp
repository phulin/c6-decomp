#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/IInstance.hpp"

namespace xp2::GameCore::Cache::Game {

class Instance : public GameCore::Game::IInstance {
public:
    class ComponentEntry;
    // XP2 declaration 0x27226c0
    const GameCore::Cache::Map::Instance & GetMap() const;
    // XP2 declaration 0x27226d0
    const GameCore::Cache::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x27226e0
    const GameCore::Cache::Player::Manager & GetPlayerManager() const;
    // XP2 declaration 0x2722710
    GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x2722720
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2722730
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2722740
    GameCore::Cache::Map::Instance & EditMap();
    // XP2 declaration 0x2722750
    GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2722780
    GameCore::Cache::Player::Manager & EditPlayerManager();
    // XP2 declaration 0x27247d0
    int GetCurrentGameTurn() const;
    // XP2 declaration 0x27292a0
    GameCore::Cache::Emergency::Manager & EditEmergencyManager();
    // XP2 declaration 0x2748d30
    GameCore::Cache::Game::Economic::Manager & EditEconomicManager();
    // XP2 declaration 0x274d820
    GameCore::Cache::Game::Eras & EditEras();
    // XP2 declaration 0x2753610
    GameCore::Cache::Game::Fallout::Manager & EditFalloutManager();
    // XP2 declaration 0x2759580
    GameCore::Cache::Game::GreatPeople & EditGreatPeople();
    // XP2 declaration 0x275c820
    GameCore::Cache::Game::HeroesManager & EditHeroesManager();
    // XP2 declaration 0x27600b0
    GameCore::Cache::Game::History::Manager & EditHistoryManager();
    // XP2 declaration 0x2762b40
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2762b50
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2762b80
    Instance(GameCore::Cache::Context::Instance * pkParent);
    // XP2 declaration 0x2762f30
    // XP2 declaration 0x2763070
    virtual ~Instance();
    // XP2 declaration 0x2763090
    const GameCore::Cache::Context::Instance & GetParent() const;
    // XP2 declaration 0x27630a0
    GameCore::Cache::Context::Instance & EditParent();
    // XP2 declaration 0x27630b0
    void Initialize(const GameCore::Game::Instance * pkGame, bool bInitializeChildObjects);
    // XP2 declaration 0x2763380
    // DWARF: static void Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Constants1 * pkData);
    static void Fill(const GameCore::Game::Instance * pkGame, xp2::Type<"GameCore::Game::Reflection::Constants1"> * pkData);
    // XP2 declaration 0x27633c0
    // DWARF: static void Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged);
    static void Fill(const GameCore::Game::Instance * pkGame, xp2::Type<"GameCore::Game::Reflection::Variants1"> * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27633d0
    void Uninitialize();
    // XP2 declaration 0x2763530
    void Update(const GameCore::Game::Instance * pkGame, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2763820
    void Update(const GameCore::Cache::Game::EventStream::GameEntry & kEntry);
    // XP2 declaration 0x2763840
    void Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEntry);
    // XP2 declaration 0x27638a0
    bool IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27638b0
    bool IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27638c0
    GameCore::GreatWorkTypes GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex iIndex) const;
    // XP2 declaration 0x27638f0
    GameCore::TurnPhaseTypes GetCurrentTurnPhase() const;
    // XP2 declaration 0x2763900
    const char * GetCurrentTurnPhaseName() const;
    // XP2 declaration 0x2763910
    const char * GetCurrentTurnPhaseSound() const;
    // XP2 declaration 0x2763920
    GameCore::TurnSegmentTypes GetCurrentTurnSegment() const;
    // XP2 declaration 0x2763930
    const char * GetCurrentTurnSegmentName() const;
protected:
    // XP2 declaration 0x2763940
    virtual GameCore::Cache::Map::Instance * CreateMap();
public:
    // XP2 declaration 0x27639c0
    virtual void RegisterComponents();
    // XP2 declaration 0x27639e0
    unsigned int RegisterComponent(const char * pszComponentName, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2763b10
    virtual void CreateComponents();
    // XP2 declaration 0x27657b0
    GameCore::Cache::Game::NationalParks & EditNationalParks();
    // XP2 declaration 0x27689a0
    GameCore::Cache::Game::Religion & EditReligion();
    // XP2 declaration 0x276b730
    GameCore::Cache::Game::VictoryManager & EditVictoryManager();
    // XP2 declaration 0x2788830
    GameCore::Cache::Game::GameID GetComponentID() const;
    // XP2 declaration 0x2788ac0
    const GameCore::Cache::Trade::Manager & GetTradeManager() const;
    // XP2 declaration 0x2788d40
    const GameCore::Cache::Game::GreatPeople & GetGreatPeople() const;
    // XP2 declaration 0x2788fc0
    const GameCore::Cache::Quests::Manager & GetQuestsManager() const;
    // XP2 declaration 0x2789240
    const GameCore::Cache::Game::Gossip::Manager & GetGossipManager() const;
    // XP2 declaration 0x27894c0
    const GameCore::Cache::Game::Fallout::Manager & GetFalloutManager() const;
    // XP2 declaration 0x2789740
    const GameCore::Cache::Game::HeroesManager & GetHeroesManager() const;
    // XP2 declaration 0x27899c0
    const GameCore::Cache::Game::Economic::Manager & GetEconomicManager() const;
    // XP2 declaration 0x2789c40
    const GameCore::Cache::Barbarian::Manager & GetBarbarianManager() const;
    // XP2 declaration 0x2789ec0
    const GameCore::Cache::Game::NationalParks & GetNationalParks() const;
    // XP2 declaration 0x278a140
    const GameCore::Cache::Game::Religion & GetReligion() const;
    // XP2 declaration 0x278a3c0
    const GameCore::Cache::Game::DiplomaticRelations & GetGameDiplomacy() const;
    // XP2 declaration 0x278a5a0
    const GameCore::Cache::Game::VictoryManager & GetVictoryManager() const;
    // XP2 declaration 0x278a5b0
    // DWARF: const Data::TypedVariantMap & GetProperties() const;
    const xp2::Type<"Data::TypedVariantMap"> & GetProperties() const;
    // XP2 declaration 0x278a930
    const GameCore::Cache::Game::Techs & GetTechs() const;
    // XP2 declaration 0x278ab90
    const GameCore::Cache::Game::Culture & GetCulture() const;
    // XP2 declaration 0x278ad20
    int GetMaxGameTurns() const;
    // XP2 declaration 0x278ad30
    int GetGameEndTurn() const;
    // XP2 declaration 0x27c5130
    GameCore::Cache::ObjectPairing::Manager & EditObjectPairingManager();
    // XP2 declaration 0x280e2e0
    const GameCore::Cache::Emergency::Manager & GetEmergencyManager();
    // XP2 declaration 0x280e560
    const GameCore::Cache::Game::History::Manager & GetHistoryManager() const;
    // XP2 declaration 0x280e7c0
    const GameCore::Cache::Game::Eras & GetEras() const;
private:
    GameCore::Cache::Context::Instance * m_pkParent;  // 0x20
    xp2::Type<"GameCore::Cache::Game::Instance::Values"> m_kValues;  // 0x28
    xp2::Type<"GameCore::Cache::Player::Manager"> m_kPlayerManager;  // 0x38
    xp2::Type<"GameCore::Cache::Trade::Manager"> m_kTradeManager;  // 0x1700
    xp2::Type<"GameCore::Cache::Game::GreatPeople"> m_kGreatPeople;  // 0x1708
    xp2::Type<"GameCore::Cache::Quests::Manager"> m_kQuestsManager;  // 0x1748
    xp2::Type<"GameCore::Cache::Game::Religion"> m_kReligion;  // 0x1750
    xp2::Type<"GameCore::Cache::Game::History::Manager"> m_kHistoryManager;  // 0x1770
    xp2::Type<"GameCore::Cache::Game::Eras"> m_kEras;  // 0x1790
    GameCore::Cache::Map::Instance * m_pkMap;  // 0xa8b0
    xp2::Type<"GameCore::Cache::ObjectPairing::Manager"> m_kObjectPairing;  // 0xa8b8
    xp2::Type<"GameCore::Cache::Game::Gossip::Manager"> m_kGossipManager;  // 0xa918
    xp2::Type<"GameCore::Cache::Game::Fallout::Manager"> m_kFalloutManager;  // 0xa980
    xp2::Type<"GameCore::Cache::Game::NationalParks"> m_kNationalParks;  // 0xa9d0
    GameCore::Cache::Game::VictoryManager * m_pkVictoryManager;  // 0xa9f0
    xp2::Type<"GameCore::Cache::Game::DiplomaticRelations"> m_kGameDiplomacy;  // 0xa9f8
    xp2::Type<"GameCore::Cache::Emergency::Manager"> m_kEmergencyManager;  // 0xaa20
    xp2::Type<"GameCore::Cache::Game::Techs"> m_kTechs;  // 0xaa50
    xp2::Type<"GameCore::Cache::Game::Culture"> m_kCulture;  // 0xaa70
    xp2::Type<"GameCore::Cache::Game::HeroesManager"> m_kHeroesManager;  // 0xaa90
    xp2::Type<"GameCore::Cache::Game::Economic::Manager"> m_kEconomicManager;  // 0xaad8
    xp2::Type<"GameCore::Cache::Barbarian::Manager"> m_kBarbarianManager;  // 0xab80
    xp2::Type<"Data::TypedVariantMap"> m_kProperties;  // 0xab88
    xp2::Type<"GameCore::Cache::Game::Instance::ComponentRegistry"> m_kComponentRegistry;  // 0xabe0
};

class Instance::ComponentEntry {
public:
    // XP2 declaration 0x2763cf0
    ComponentEntry();
    // XP2 declaration 0x2763d10
    ~ComponentEntry();
    // XP2 declaration 0x2763fd0
    ComponentEntry(Instance::ComponentEntry &&);
    // XP2 declaration 0x27641a0
    ComponentEntry(const Instance::ComponentEntry &);
private:
    unsigned int m_uiID;  // 0x0
    String::BasicA m_szID;  // 0x8
    GameCore::Game::CreateComponentFunc m_kCreator;  // 0x10
};

} // namespace xp2::GameCore::Cache::Game
