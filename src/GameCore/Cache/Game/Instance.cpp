#include "GameCore/TurnPhaseTypes.hpp"
#include "GameCore/TurnSegmentTypes.hpp"
#include "GameCore/Cache/Game/Gossip/Manager.hpp"
#include "auto/GameCore/Game/Culture.inl"
#include "GameCore/GreatWorkTypes.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "auto/Data/TypedVariantMap.inl"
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

static const char* const source = C6_SRC_XP2_CACHE("Cache_Game_Instance.cpp");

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



































// Linux XP2 RVA 0x278ad20
int Instance::GetMaxGameTurns() const {
    return m_kValues.m_kConstants.m_iMaxTurns;
}

// Linux XP2 RVA 0x278ad30
int Instance::GetGameEndTurn() const {
    return m_kValues.m_kConstants.m_iGameEndTurn;
}









} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2762b60
const GameCore::Cache::Game::Instance & GetInstance() { return GameCore::Cache::Context::GetGame(); }







// Linux XP2 RVA 0x2762b80
Instance::Instance(GameCore::Cache::Context::Instance * pkParent)
    : m_pkParent(pkParent), m_pkMap(nullptr), m_pkVictoryManager(nullptr) {
    m_pkVictoryManager = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Game_Instance.cpp"),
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
    if (playerManager.IsValid(localPlayer)) playerManager.EditPlayer(localPlayer).EditUnits().Update(kEntry, true);
}

// Linux XP2 RVA 0x2763820
void Instance::Update(const GameCore::Cache::Game::EventStream::GameEntry & kEntry) {
    m_kValues.m_kConstants.m_eLocalPlayer = kEntry.m_kValues.m_kConstants.m_eLocalPlayer;
    m_kProperties = kEntry.m_kProperties;
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

GameCore::Cache::Context::Instance & Instance::EditParent() {
    return *m_pkParent;
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27638f0
GameCore::TurnPhaseTypes Instance::GetCurrentTurnPhase() const {
    return static_cast<GameCore::TurnPhaseTypes>(GameCore::Phase::Processor::GetCurrentPhase());
}

// Linux XP2 RVA 0x2763900
const char * Instance::GetCurrentTurnPhaseName() const {
    return GameCore::Phase::Processor::GetPhaseName();
}

// Linux XP2 RVA 0x2763920
GameCore::TurnSegmentTypes Instance::GetCurrentTurnSegment() const {
    return GameCore::Phase::Processor::GetCurrentTurnSegment();
}

// Linux XP2 RVA 0x2763930
const char * Instance::GetCurrentTurnSegmentName() const {
    return GameCore::Phase::Processor::GetCurrentTurnSegmentName();
}

// Linux XP2 RVA 0x27638c0
GameCore::GreatWorkTypes Instance::GetGreatWorkTypeFromIndex(GameCore::GreatWorkListIndex iIndex) const {
    if (iIndex != static_cast<GameCore::GreatWorkListIndex>(-1)) return GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<unsigned int>(iIndex)].m_eType;
    return static_cast<GameCore::GreatWorkTypes>(-1);
}

// Linux XP2 RVA 0x27638a0
bool Instance::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) {
    return GameCore::Phase::Processor::IsAllowStrategicCommands(ePlayer);
}

// Linux XP2 RVA 0x27638b0
bool Instance::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) {
    return GameCore::Phase::Processor::IsAllowTacticalCommands(ePlayer);
}

} // namespace GameCore::Cache::Game

#ifdef _MSC_VER
#include "GameCore/Cache/Dispatcher.hpp"
namespace GameCore::Cache::Game {

void Instance::Initialize(const GameCore::Game::Instance* pkGame, bool children) {
    Dispatcher::Initialize();
    Fill(pkGame, &m_kValues.m_kConstants);
    Fill(pkGame, &m_kValues.m_kVariants, false);
    if (children) {
        m_kPlayerManager.Initialize(&pkGame->GetPlayerManager(), true);
        m_kTradeManager.Initialize(&GameCore::Trade::Manager::Get(), true);
        m_kGreatPeople.Initialize(&GameCore::Game::GreatPeople::Get(), true);
        m_kQuestsManager.Initialize(&GameCore::Quests::Manager::Get(), true);
        m_kReligion.Initialize(&GameCore::Game::Religion::Get(), true);
        m_kHistoryManager.Initialize(&GameCore::Game::History::Manager::Get(), true);
        m_kEras.Initialize(&GameCore::Game::Eras::Get(), true);
        m_pkMap->Initialize(&pkGame->GetMap(), true);
        m_kObjectPairing.Initialize(&GameCore::ObjectPairing::Manager::Get(), true);
        m_kGossipManager.Initialize(&GameCore::Game::Gossip::Manager::Get());
        m_kFalloutManager.Initialize(&GameCore::Game::Fallout::Manager::Get());
        m_kNationalParks.Initialize(&GameCore::Game::NationalParks::Get(), true);
        m_pkVictoryManager->Initialize(&pkGame->GetVictoryManager(), true);
        m_kGameDiplomacy.Initialize(&GameCore::Game::DiplomaticRelations::Get(), true);
        m_kEmergencyManager.Initialize(&GameCore::Emergency::Manager::Get(), true);
        m_kTechs.Initialize(&GameCore::Game::Techs::Get(), true);
        m_kCulture.Initialize(&GameCore::Game::Culture::Get(), true);
        m_kHeroesManager.Initialize(&GameCore::Game::HeroesManager::Get());
        m_kEconomicManager.Initialize(&GameCore::Game::Economic::Manager::Get(), true);
        m_kBarbarianManager.Initialize(&GameCore::Barbarian::Manager::Get(), true);
        m_kProperties.Copy(pkGame->GetDynamicProperties(), nullptr, false);
        for (uint i = 0; i < GetComponentCount(); ++i)
            static_cast<Component::IInstance *>(EditComponentByIndex(i))->InitializeCache(true);
        GameCore::YieldMonitor::EditInstance().Initialize();
    }
}

} // namespace GameCore::Cache::Game
#endif
