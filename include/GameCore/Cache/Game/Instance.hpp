#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Cache/Game/Gossip/Manager.hpp"
#include <vector>
#include "GameCore/Cache/Barbarian/Manager.hpp"
#include "GameCore/Cache/Emergency/Manager.hpp"
#include "GameCore/Cache/Game/Culture.hpp"
#include "GameCore/Cache/Game/DiplomaticRelations.hpp"
#include "GameCore/Cache/Game/Economic/Manager.hpp"
#include "GameCore/Cache/Game/Eras.hpp"
#include "GameCore/Cache/Game/Fallout/Manager.hpp"
#include "GameCore/Cache/Game/GreatPeople.hpp"
#include "GameCore/Cache/Game/HeroesManager.hpp"
#include "GameCore/Cache/Game/History/Manager.hpp"
#include "GameCore/Cache/Game/NationalParks.hpp"
#include "GameCore/Cache/Game/Religion.hpp"
#include "GameCore/Cache/Game/Techs.hpp"
#include "GameCore/Cache/ObjectPairing/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Cache/Quests/Manager.hpp"
#include "GameCore/Cache/Trade/Manager.hpp"
#include "GameCore/Game/Reflection/Constants1.hpp"
#include "GameCore/Game/Reflection/Variants1.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Game/IInstance.hpp"

namespace Simulation::YieldMonitor { struct Context; }

namespace GameCore::Cache::Game {

class Instance : public GameCore::Game::IInstance {
public:
    class ComponentEntry;
    const GameCore::Cache::Map::Instance & GetMap() const;
    // XP2 declaration 0x27226d0
    const GameCore::Cache::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) const;
    const GameCore::Cache::Player::Manager & GetPlayerManager() const;
    // XP2 declaration 0x2722710
    GameCore::PlayerTypes GetLocalPlayer() const;
    // XP2 declaration 0x2722720
    GameCore::PlayerTypes GetLocalObserver() const;
    // XP2 declaration 0x2722730
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    GameCore::Cache::Map::Instance & EditMap();
    // XP2 declaration 0x2722750
    GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer);
    GameCore::Cache::Player::Manager & EditPlayerManager();
    int GetCurrentGameTurn() const;
    GameCore::Cache::Emergency::Manager & EditEmergencyManager();
    GameCore::Cache::Game::Economic::Manager & EditEconomicManager();
    GameCore::Cache::Game::Eras & EditEras();
    GameCore::Cache::Game::Fallout::Manager & EditFalloutManager();
    GameCore::Cache::Game::GreatPeople & EditGreatPeople();
    GameCore::Cache::Game::HeroesManager & EditHeroesManager();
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
    const GameCore::Cache::Context::Instance & GetParent() const;
    GameCore::Cache::Context::Instance & EditParent();
    // XP2 declaration 0x27630b0
    void Initialize(const GameCore::Game::Instance * pkGame, bool bInitializeChildObjects);
    // XP2 declaration 0x2763380
    // DWARF: static void Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Constants1 * pkData);
    static void Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27633c0
    // DWARF: static void Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged);
    static void Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27633d0
    void Uninitialize();
    // The standalone game supplies only the live yield monitor and player table.
    static void Uninitialize(Simulation::YieldMonitor::Context*, GameCore::Cache::Player::Manager*);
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
    GameCore::Cache::Game::NationalParks & EditNationalParks();
    GameCore::Cache::Game::Religion & EditReligion();
    GameCore::Cache::Game::VictoryManager & EditVictoryManager();
    // XP2 declaration 0x2788830
    GameCore::Cache::Game::GameID GetComponentID() const;
    const GameCore::Cache::Trade::Manager & GetTradeManager() const;
    const GameCore::Cache::Game::GreatPeople & GetGreatPeople() const;
    const GameCore::Cache::Quests::Manager & GetQuestsManager() const;
    // XP2 declaration 0x2789240
    const GameCore::Cache::Game::Gossip::Manager & GetGossipManager() const;
    const GameCore::Cache::Game::Fallout::Manager & GetFalloutManager() const;
    const GameCore::Cache::Game::HeroesManager & GetHeroesManager() const;
    const GameCore::Cache::Game::Economic::Manager & GetEconomicManager() const;
    const GameCore::Cache::Barbarian::Manager & GetBarbarianManager() const;
    const GameCore::Cache::Game::NationalParks & GetNationalParks() const;
    const GameCore::Cache::Game::Religion & GetReligion() const;
    const GameCore::Cache::Game::DiplomaticRelations & GetGameDiplomacy() const;
    const GameCore::Cache::Game::VictoryManager & GetVictoryManager() const;
    // DWARF: const Data::TypedVariantMap & GetProperties() const;
    const ::Data::TypedVariantMap & GetProperties() const;
    const GameCore::Cache::Game::Techs & GetTechs() const;
    const GameCore::Cache::Game::Culture & GetCulture() const;
    int GetMaxGameTurns() const;
    int GetGameEndTurn() const;
    GameCore::Cache::ObjectPairing::Manager & EditObjectPairingManager();
    const GameCore::Cache::Emergency::Manager & GetEmergencyManager();
    const GameCore::Cache::Game::History::Manager & GetHistoryManager() const;
    const GameCore::Cache::Game::Eras & GetEras() const;
private:
    friend class EventStream::GameEntry;
    struct Values {
        GameCore::Game::Reflection::Constants1 m_kConstants;
        GameCore::Game::Reflection::Variants1 m_kVariants;
    };

    GameCore::Cache::Context::Instance * m_pkParent;  // 0x20
    Values m_kValues;  // 0x28
    GameCore::Cache::Player::Manager m_kPlayerManager;  // 0x38
    GameCore::Cache::Trade::Manager m_kTradeManager;  // 0x1700
    GameCore::Cache::Game::GreatPeople m_kGreatPeople;  // 0x1708
    GameCore::Cache::Quests::Manager m_kQuestsManager;  // 0x1748
    GameCore::Cache::Game::Religion m_kReligion;  // 0x1750
    GameCore::Cache::Game::History::Manager m_kHistoryManager;  // 0x1770
    GameCore::Cache::Game::Eras m_kEras;  // 0x1790
    GameCore::Cache::Map::Instance * m_pkMap;  // 0xa8b0
    GameCore::Cache::ObjectPairing::Manager m_kObjectPairing;  // 0xa8b8
    GameCore::Cache::Game::Gossip::Manager m_kGossipManager;  // 0xa918
    GameCore::Cache::Game::Fallout::Manager m_kFalloutManager;  // 0xa980
    GameCore::Cache::Game::NationalParks m_kNationalParks;  // 0xa9d0
    GameCore::Cache::Game::VictoryManager * m_pkVictoryManager;  // 0xa9f0
    GameCore::Cache::Game::DiplomaticRelations m_kGameDiplomacy;  // 0xa9f8
    GameCore::Cache::Emergency::Manager m_kEmergencyManager;  // 0xaa20
    GameCore::Cache::Game::Techs m_kTechs;  // 0xaa50
    GameCore::Cache::Game::Culture m_kCulture;  // 0xaa70
    GameCore::Cache::Game::HeroesManager m_kHeroesManager;  // 0xaa90
    GameCore::Cache::Game::Economic::Manager m_kEconomicManager;  // 0xaad8
    GameCore::Cache::Barbarian::Manager m_kBarbarianManager;  // 0xab80
    ::Data::TypedVariantMap m_kProperties;  // 0xab88
    using ComponentRegistry = std::vector<ComponentEntry>;
    ComponentRegistry m_kComponentRegistry;  // 0xabe0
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

} // namespace GameCore::Cache::Game
