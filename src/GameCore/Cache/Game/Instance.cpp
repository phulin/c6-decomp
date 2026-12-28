#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Functions.hpp"
#include "auto/GameCore/Cache/Player/Manager.inl"
#include "GameCore/Cache/Player/Manager.inl"
#include "auto/GameCore/Cache/Game/Instance.inl"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Cache/Game/Component/IInstance.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Techs.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Cache/Context/Instance.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Game/EventStream/GameEntry.hpp"
#include "GameCore/Cache/Game/EventStream/GamePauseEntry.hpp"
#include "GameCore/Cache/Game/VictoryManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/YieldMonitor/Functions.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "au/GameCore/Cache/Game/Instance.cpp.h"

namespace GameCore::Cache::Game {

static const char* const source = "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.cpp";

// Linux XP2 RVA 0x2762b40
bool Instance::IsKindOf(uint uiType) const { return uiType == 0x49ec56a8u; }

// Linux XP2 RVA 0x2762b50
bool Instance::IsFinalKindOf(uint uiType) const { return uiType == 0x49ec56a8u; }

// Linux XP2 RVA 0x2762f30
// Linux XP2 RVA 0x2763070
Instance::~Instance() {
    delete m_pkVictoryManager;
    delete m_pkMap;
}

// Linux XP2 RVA 0x2763940
GameCore::Cache::Map::Instance * Instance::CreateMap() {
    return new (Platform::GetMemBlockType(), source, 0x146, 0x33, 0) GameCore::Cache::Map::Instance(this);
}

// Linux XP2 RVA 0x27639c0
void Instance::RegisterComponents() { EditParent().RegisterComponents(0xbd0269ddu); }

// Linux XP2 RVA 0x2763b10
void Instance::CreateComponents() {
    for (const auto& entry : m_kComponentRegistry) {
        AddComponent(entry.m_kCreator(), entry.m_szID.c_str());
    }
    m_pkMap = CreateMap();
    m_pkMap->RegisterComponents();
    m_pkMap->CreateComponents();
}









// Linux XP2 RVA 0x27247d0
int Instance::GetCurrentGameTurn() const {
    return m_kValues.m_kVariants.m_iCurrentTurn;
}

// Linux XP2 RVA 0x27292a0
GameCore::Cache::Emergency::Manager & Instance::EditEmergencyManager() {
    return m_kEmergencyManager;
}

// Linux XP2 RVA 0x2748d30
GameCore::Cache::Game::Economic::Manager & Instance::EditEconomicManager() {
    return m_kEconomicManager;
}

// Linux XP2 RVA 0x274d820
GameCore::Cache::Game::Eras & Instance::EditEras() {
    return m_kEras;
}

// Linux XP2 RVA 0x2753610
GameCore::Cache::Game::Fallout::Manager & Instance::EditFalloutManager() {
    return m_kFalloutManager;
}

// Linux XP2 RVA 0x2759580
GameCore::Cache::Game::GreatPeople & Instance::EditGreatPeople() {
    return m_kGreatPeople;
}

// Linux XP2 RVA 0x275c820
GameCore::Cache::Game::HeroesManager & Instance::EditHeroesManager() {
    return m_kHeroesManager;
}

// Linux XP2 RVA 0x27600b0
GameCore::Cache::Game::History::Manager & Instance::EditHistoryManager() {
    return m_kHistoryManager;
}

// Linux XP2 RVA 0x2763090
const GameCore::Cache::Context::Instance & Instance::GetParent() const {
    return *m_pkParent;
}

// Linux XP2 RVA 0x27630a0
GameCore::Cache::Context::Instance & Instance::EditParent() {
    return *m_pkParent;
}

// Linux XP2 RVA 0x27633d0
void Instance::Uninitialize() {
    GameCore::YieldMonitor::EditInstance().Uninitialize();
    m_kPlayerManager.Uninitialize();
    m_kTradeManager.Uninitialize();
    m_kGreatPeople.Uninitialize();
    m_kQuestsManager.Uninitialize();
    m_kReligion.Uninitialize();
    m_kHistoryManager.Uninitialize();
    m_kEras.Uninitialize();
    m_pkMap->Uninitialize();
    m_kObjectPairing.Uninitialize();
    m_kGossipManager.Uninitialize();
    m_kFalloutManager.Uninitialize();
    m_kNationalParks.Uninitialize();
    m_pkVictoryManager->Uninitialize();
    m_kGameDiplomacy.Uninitialize();
    m_kEmergencyManager.Uninitialize();
    m_kTechs.Uninitialize();
    m_kCulture.Uninitialize();
    m_kHeroesManager.Uninitialize();
    m_kEconomicManager.Uninitialize();
    m_kBarbarianManager.Uninitialize();
    m_kProperties.Clear(nullptr);

    for (uint uiIndex = 0; uiIndex < GetComponentCount(); ++uiIndex) {
        EditComponentByIndex(uiIndex)->Uninitialize();
    }

    GameCore::Cache::Dispatcher::Uninitialize();
}

// Linux XP2 RVA 0x27657b0
GameCore::Cache::Game::NationalParks & Instance::EditNationalParks() {
    return m_kNationalParks;
}

// Linux XP2 RVA 0x27689a0
GameCore::Cache::Game::Religion & Instance::EditReligion() {
    return m_kReligion;
}

// Linux XP2 RVA 0x276b730
GameCore::Cache::Game::VictoryManager & Instance::EditVictoryManager() {
    return *m_pkVictoryManager;
}

// Linux XP2 RVA 0x2788ac0
const GameCore::Cache::Trade::Manager & Instance::GetTradeManager() const {
    return m_kTradeManager;
}

// Linux XP2 RVA 0x2788d40
const GameCore::Cache::Game::GreatPeople & Instance::GetGreatPeople() const {
    return m_kGreatPeople;
}

// Linux XP2 RVA 0x2788fc0
const GameCore::Cache::Quests::Manager & Instance::GetQuestsManager() const {
    return m_kQuestsManager;
}

// Linux XP2 RVA 0x27894c0
const GameCore::Cache::Game::Fallout::Manager & Instance::GetFalloutManager() const {
    return m_kFalloutManager;
}

// Linux XP2 RVA 0x2789740
const GameCore::Cache::Game::HeroesManager & Instance::GetHeroesManager() const {
    return m_kHeroesManager;
}

// Linux XP2 RVA 0x27899c0
const GameCore::Cache::Game::Economic::Manager & Instance::GetEconomicManager() const {
    return m_kEconomicManager;
}

// Linux XP2 RVA 0x2789c40
const GameCore::Cache::Barbarian::Manager & Instance::GetBarbarianManager() const {
    return m_kBarbarianManager;
}

// Linux XP2 RVA 0x2789ec0
const GameCore::Cache::Game::NationalParks & Instance::GetNationalParks() const {
    return m_kNationalParks;
}

// Linux XP2 RVA 0x278a140
const GameCore::Cache::Game::Religion & Instance::GetReligion() const {
    return m_kReligion;
}

// Linux XP2 RVA 0x278a3c0
const GameCore::Cache::Game::DiplomaticRelations & Instance::GetGameDiplomacy() const {
    return m_kGameDiplomacy;
}

// Linux XP2 RVA 0x278a5a0
const GameCore::Cache::Game::VictoryManager & Instance::GetVictoryManager() const {
    return *m_pkVictoryManager;
}

// Linux XP2 RVA 0x278a5b0
const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}

// Linux XP2 RVA 0x278a930
const GameCore::Cache::Game::Techs & Instance::GetTechs() const {
    return m_kTechs;
}

// Linux XP2 RVA 0x278ab90
const GameCore::Cache::Game::Culture & Instance::GetCulture() const {
    return m_kCulture;
}

// Linux XP2 RVA 0x278ad20
int Instance::GetMaxGameTurns() const {
    return m_kValues.m_kConstants.m_iMaxTurns;
}

// Linux XP2 RVA 0x278ad30
int Instance::GetGameEndTurn() const {
    return m_kValues.m_kConstants.m_iGameEndTurn;
}

// Linux XP2 RVA 0x27c5130
GameCore::Cache::ObjectPairing::Manager & Instance::EditObjectPairingManager() {
    return m_kObjectPairing;
}

// Linux XP2 RVA 0x280e2e0
const GameCore::Cache::Emergency::Manager & Instance::GetEmergencyManager() {
    return m_kEmergencyManager;
}

// Linux XP2 RVA 0x280e560
const GameCore::Cache::Game::History::Manager & Instance::GetHistoryManager() const {
    return m_kHistoryManager;
}

// Linux XP2 RVA 0x280e7c0
const GameCore::Cache::Game::Eras & Instance::GetEras() const {
    return m_kEras;
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2762b60
const GameCore::Cache::Game::Instance & GetInstance() { return GameCore::Cache::Context::GetGame(); }

// Linux XP2 RVA 0x2722710
GameCore::PlayerTypes Instance::GetLocalPlayer() const { return m_kPlayerManager.GetLocalPlayer(); }

// Linux XP2 RVA 0x2722720
GameCore::PlayerTypes Instance::GetLocalObserver() const { return m_kPlayerManager.GetLocalObserver(); }

// Linux XP2 RVA 0x2722730
bool Instance::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return m_kPlayerManager.ObserverCanSeePlayer(ePlayer);
}

// Linux XP2 RVA 0x2762b80
Instance::Instance(GameCore::Cache::Context::Instance * pkParent)
    : m_pkParent(pkParent), m_pkMap(nullptr), m_pkVictoryManager(nullptr) {
    m_pkVictoryManager = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.cpp",
        85, 51, 0) VictoryManager;
}

// Linux XP2 RVA 0x2763530
void Instance::Update(const GameCore::Game::Instance * pkGame, bool bUpdateChildObjects, bool bSyncCheck) {
    Fill(pkGame, &m_kValues.m_kVariants, C6_CACHE_FULL);
    Fill(pkGame, &m_kValues.m_kConstants);
    if (bUpdateChildObjects) {
        m_kPlayerManager.Update(&pkGame->GetPlayerManager(), bUpdateChildObjects, bSyncCheck);
        m_kTradeManager.Update(&GameCore::Trade::Manager::Get(), bUpdateChildObjects, bSyncCheck);
        m_kGreatPeople.Update(&GameCore::Game::GreatPeople::Get(), bUpdateChildObjects, bSyncCheck);
        m_kQuestsManager.Update(&GameCore::Quests::Manager::Get(), bUpdateChildObjects, bSyncCheck);
        m_kReligion.Update(&GameCore::Game::Religion::Get(), bUpdateChildObjects, bSyncCheck);
        m_kHistoryManager.Update(&GameCore::Game::History::Manager::Get(), bUpdateChildObjects, bSyncCheck);
        m_kEras.Update(&GameCore::Game::Eras::Get(), bUpdateChildObjects, bSyncCheck);
        m_pkMap->Update(&pkGame->GetMap(), bUpdateChildObjects, bSyncCheck);
        m_kObjectPairing.Update(&GameCore::ObjectPairing::Manager::Get(), bUpdateChildObjects, bSyncCheck);
        m_kGossipManager.Update(&GameCore::Game::Gossip::Manager::Get(), bUpdateChildObjects, bSyncCheck);
        m_kFalloutManager.Update(&GameCore::Game::Fallout::Manager::Get(), bUpdateChildObjects, bSyncCheck);
        m_kNationalParks.Update(&GameCore::Game::NationalParks::Get(), bUpdateChildObjects, bSyncCheck);
        m_pkVictoryManager->Update(&pkGame->GetVictoryManager(), bUpdateChildObjects, bSyncCheck);
        m_kGameDiplomacy.Update(&GameCore::Game::DiplomaticRelations::Get(), bUpdateChildObjects, bSyncCheck);
        m_kEmergencyManager.Update(&GameCore::Emergency::Manager::Get(), bUpdateChildObjects, bSyncCheck);
        m_kTechs.Update(&GameCore::Game::Techs::Get(), bUpdateChildObjects, bSyncCheck);
        m_kCulture.Update(&GameCore::Game::Culture::Get(), bUpdateChildObjects, bSyncCheck);
        m_kHeroesManager.Update(&GameCore::Game::HeroesManager::Get(), bUpdateChildObjects, bSyncCheck);
        m_kEconomicManager.Update(&GameCore::Game::Economic::Manager::Get(), bUpdateChildObjects, bSyncCheck);
        m_kBarbarianManager.Update(&GameCore::Barbarian::Manager::Get(), bUpdateChildObjects, bSyncCheck);
        m_kProperties.Copy(pkGame->GetDynamicProperties(), nullptr, false);
        for (uint i = 0; i < GetComponentCount(); ++i)
            static_cast<Component::IInstance *>(EditComponentByIndex(i))->UpdateCache(true, false);
    }
}

// Linux XP2 RVA 0x27639e0
uint Instance::RegisterComponent(const char* pszComponentName, GameCore::Game::CreateComponentFunc kFunc) {
    if (pszComponentName) {
        const uint uiComponentID = GameCore::Utilities::MakeHash(pszComponentName);
        auto itr = m_kComponentRegistry.begin();
        uint uiIndex = 0;
        for (; itr != m_kComponentRegistry.end(); ++itr, ++uiIndex) {
            if (itr->m_uiID == uiComponentID) break;
        }
        if (itr != m_kComponentRegistry.end()) {
            itr->m_uiID = uiComponentID;
            itr->m_szID = pszComponentName;
            itr->m_kCreator = kFunc;
        } else {
            ComponentEntry kEntry;
            kEntry.m_uiID = uiComponentID;
            kEntry.m_szID = pszComponentName;
            kEntry.m_kCreator = kFunc;
            uiIndex = m_kComponentRegistry.size();
            m_kComponentRegistry.push_back(std::move(kEntry));
        }
        return uiIndex;
    }
    return UINT32_MAX;
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2763910
const char * Instance::GetCurrentTurnPhaseSound() const {
    return GameCore::Phase::Processor::GetPhaseSound();
}

// Linux XP2 RVA 0x2763840
void Instance::Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEntry) {
    auto& playerManager = EditPlayerManager();
    const auto localPlayer = GetLocalPlayer();
    if (playerManager.IsValid(localPlayer)) {
        playerManager.EditPlayer(localPlayer).EditUnits().Update(kEntry, true);
        return;
    }
}

// Linux XP2 RVA 0x2763820
void Instance::Update(const GameCore::Cache::Game::EventStream::GameEntry & kEntry) {
    m_kValues.m_kConstants.m_eLocalPlayer = kEntry.m_kValues.m_kConstants.m_eLocalPlayer;
    m_kProperties = kEntry.m_kProperties;
}

} // namespace GameCore::Cache::Game
