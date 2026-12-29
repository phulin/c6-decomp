#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

namespace GameCore::Cache::Game {

using GameID = GameCore::Game::GameID;

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Context { class Instance; }
namespace GameCore::Cache::Game::EventStream { class GameEntry; }
namespace GameCore::Cache::Game::EventStream { class GamePauseEntry; }
namespace GameCore::Cache::Game { class VictoryManager; }
namespace GameCore::Cache::Map { class Instance; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Game { class Instance; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_Reflection.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Game {

class Instance : public GameCore::Game::IInstance {
public:
    struct Values;
private:
    struct ComponentEntry;
    using ComponentRegistry = std::vector<GameCore::Cache::Game::Instance::ComponentEntry, std::allocator<GameCore::Cache::Game::Instance::ComponentEntry> >;
public:
    struct Values {
        GameCore::Game::Reflection::Constants1 m_kConstants;
        GameCore::Game::Reflection::Variants1 m_kVariants;
    };
protected:
    GameCore::Cache::Context::Instance * m_pkParent;
    GameCore::Cache::Game::Instance::Values m_kValues;
    GameCore::Cache::Player::Manager m_kPlayerManager;
    GameCore::Cache::Trade::Manager m_kTradeManager;
    GameCore::Cache::Game::GreatPeople m_kGreatPeople;
    GameCore::Cache::Quests::Manager m_kQuestsManager;
    GameCore::Cache::Game::Religion m_kReligion;
    GameCore::Cache::Game::History::Manager m_kHistoryManager;
    GameCore::Cache::Game::Eras m_kEras;
    GameCore::Cache::Map::Instance * m_pkMap;
    GameCore::Cache::ObjectPairing::Manager m_kObjectPairing;
    GameCore::Cache::Game::Gossip::Manager m_kGossipManager;
    GameCore::Cache::Game::Fallout::Manager m_kFalloutManager;
    GameCore::Cache::Game::NationalParks m_kNationalParks;
    GameCore::Cache::Game::VictoryManager * m_pkVictoryManager;
    GameCore::Cache::Game::DiplomaticRelations m_kGameDiplomacy;
    GameCore::Cache::Emergency::Manager m_kEmergencyManager;
    GameCore::Cache::Game::Techs m_kTechs;
    GameCore::Cache::Game::Culture m_kCulture;
    GameCore::Cache::Game::HeroesManager m_kHeroesManager;
    GameCore::Cache::Game::Economic::Manager m_kEconomicManager;
    GameCore::Cache::Barbarian::Manager m_kBarbarianManager;
    ::Data::TypedVariantMap m_kProperties;
private:
    struct ComponentEntry {
        uint m_uiID;
        ::String::BasicA m_szID;
        GameCore::Game::CreateComponentFunc m_kCreator;
    };
protected:
    GameCore::Cache::Game::Instance::ComponentRegistry m_kComponentRegistry;
public:
    // XP2 declaration 0x2762b80
    Instance(GameCore::Cache::Context::Instance * pkParent);
    // XP2 declaration 0x2762f30
    // XP2 declaration 0x2763070
    virtual ~Instance();
    // XP2 declaration 0x2762b40
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2762b50
    virtual bool IsFinalKindOf(uint uiType) const;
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
    GameCore::Cache::Trade::Manager & EditTradeManager();
    // XP2 declaration 0x2759580
    GameCore::Cache::Game::GreatPeople & EditGreatPeople();
    GameCore::Cache::Quests::Manager & EditQuestsManager();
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
    GameCore::Cache::Game::DiplomaticRelations & EditGameDiplomacy();
    // XP2 declaration 0x27292a0
    GameCore::Cache::Emergency::Manager & EditEmergencyManager();
    GameCore::Cache::Game::Techs & EditTechs();
    GameCore::Cache::Game::Culture & EditCulture();
    // XP2 declaration 0x275c820
    GameCore::Cache::Game::HeroesManager & EditHeroesManager();
    // XP2 declaration 0x2748d30
    GameCore::Cache::Game::Economic::Manager & EditEconomicManager();
    GameCore::Cache::Barbarian::Manager & EditBarbarianManager();
    ::Data::TypedVariantMap & EditProperties();
    // XP2 declaration 0x278a5b0
    const ::Data::TypedVariantMap & GetProperties() const;
    // XP2 declaration 0x2763380
    static void Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Constants1 * pkData);
    // XP2 declaration 0x27633c0
    static void Fill(const GameCore::Game::Instance * pkGame, GameCore::Game::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27639e0
    uint RegisterComponent(const char * pszComponentName, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x27639c0
    virtual void RegisterComponents();
    // XP2 declaration 0x2763b10
    virtual void CreateComponents();
protected:
    // XP2 declaration 0x2763940
    virtual GameCore::Cache::Map::Instance * CreateMap();
};

// Linux XP2 RVA 0x2789240
inline const GameCore::Cache::Game::Gossip::Manager & Instance::GetGossipManager() const {
    return m_kGossipManager;
}

inline const GameCore::Cache::Map::Instance & Instance::GetMap() const {
    return *m_pkMap;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Player::Manager & Instance::GetPlayerManager() const {
    return m_kPlayerManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Map::Instance & Instance::EditMap() {
    return *m_pkMap;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Player::Manager & Instance::EditPlayerManager() {
    return m_kPlayerManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerManager.GetPlayer(ePlayer);
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Player::Instance & Instance::EditPlayer(GameCore::PlayerTypes ePlayer) {
    return m_kPlayerManager.EditPlayer(ePlayer);
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Emergency::Manager & Instance::EditEmergencyManager() {
    return m_kEmergencyManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::Economic::Manager & Instance::EditEconomicManager() {
    return m_kEconomicManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::Eras & Instance::EditEras() {
    return m_kEras;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::Fallout::Manager & Instance::EditFalloutManager() {
    return m_kFalloutManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::GreatPeople & Instance::EditGreatPeople() {
    return m_kGreatPeople;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::HeroesManager & Instance::EditHeroesManager() {
    return m_kHeroesManager;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::History::Manager & Instance::EditHistoryManager() {
    return m_kHistoryManager;
}
}

namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::NationalParks & Instance::EditNationalParks() {
    return m_kNationalParks;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::Religion & Instance::EditReligion() {
    return m_kReligion;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::Game::VictoryManager & Instance::EditVictoryManager() {
    return *m_pkVictoryManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Trade::Manager & Instance::GetTradeManager() const {
    return m_kTradeManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::GreatPeople & Instance::GetGreatPeople() const {
    return m_kGreatPeople;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Quests::Manager & Instance::GetQuestsManager() const {
    return m_kQuestsManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Fallout::Manager & Instance::GetFalloutManager() const {
    return m_kFalloutManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::HeroesManager & Instance::GetHeroesManager() const {
    return m_kHeroesManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Economic::Manager & Instance::GetEconomicManager() const {
    return m_kEconomicManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Barbarian::Manager & Instance::GetBarbarianManager() const {
    return m_kBarbarianManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::NationalParks & Instance::GetNationalParks() const {
    return m_kNationalParks;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Religion & Instance::GetReligion() const {
    return m_kReligion;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::DiplomaticRelations & Instance::GetGameDiplomacy() const {
    return m_kGameDiplomacy;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::VictoryManager & Instance::GetVictoryManager() const {
    return *m_pkVictoryManager;
}
}
namespace GameCore::Cache::Game {
inline const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Techs & Instance::GetTechs() const {
    return m_kTechs;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Culture & Instance::GetCulture() const {
    return m_kCulture;
}
}
namespace GameCore::Cache::Game {
inline GameCore::Cache::ObjectPairing::Manager & Instance::EditObjectPairingManager() {
    return m_kObjectPairing;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Emergency::Manager & Instance::GetEmergencyManager() {
    return m_kEmergencyManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::History::Manager & Instance::GetHistoryManager() const {
    return m_kHistoryManager;
}
}
namespace GameCore::Cache::Game {
inline const GameCore::Cache::Game::Eras & Instance::GetEras() const {
    return m_kEras;
}
}
namespace GameCore::Cache::Game {
inline GameCore::PlayerTypes Instance::GetLocalPlayer() const { return m_kPlayerManager.GetLocalPlayer(); }
}
namespace GameCore::Cache::Game {
inline GameCore::PlayerTypes Instance::GetLocalObserver() const { return m_kPlayerManager.GetLocalObserver(); }
}
namespace GameCore::Cache::Game {
inline bool Instance::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerManager.ObserverCanSeePlayer(ePlayer);
}
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27247d0
inline int Instance::GetCurrentGameTurn() const {
    return m_kValues.m_kVariants.m_iCurrentTurn;
}

// Linux XP2 RVA 0x278ad20
inline int Instance::GetMaxGameTurns() const {
    return m_kValues.m_kConstants.m_iMaxTurns;
}

// Linux XP2 RVA 0x278ad30
inline int Instance::GetGameEndTurn() const {
    return m_kValues.m_kConstants.m_iGameEndTurn;
}

} // namespace GameCore::Cache::Game

#ifdef _MSC_VER
namespace GameCore::Cache::Game {

inline GameID Instance::GetComponentID() const {
    return GameID(PlayerTypes::NO_PLAYER, 0, GameID::GAME);
}

} // namespace GameCore::Cache::Game
#endif

namespace GameCore::Cache::Game { class Instance; }

namespace GameCore::Cache::Game {

// XP2 declaration 0x2762b70
GameCore::Cache::Game::Instance & EditInstance();
// XP2 declaration 0x2762b60
const GameCore::Cache::Game::Instance & GetInstance();

} // namespace GameCore::Cache::Game
