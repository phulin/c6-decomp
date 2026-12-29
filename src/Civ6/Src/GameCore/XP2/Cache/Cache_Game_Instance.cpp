#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/auto/Data/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_Game_Component.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/YieldMonitor/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Yield_Monitor.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.inl"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerChoices1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerScores1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerThresholds1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Yield_Monitor.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Quests_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.inl"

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

GameCore::Cache::Context::Instance & Instance::EditParent() {
    return *m_pkParent;
}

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
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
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

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2762b70
GameCore::Cache::Game::Instance & EditInstance() { return GameCore::Cache::Context::EditGame(); }

} // namespace GameCore::Cache::Game

#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_Reflection.h"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2763380
void Instance::Fill(const GameCore::Game::Instance* pkGame, GameCore::Game::Reflection::Constants1* pkData) {
    pkData->m_eLocalPlayer = pkGame->GetLocalPlayer();
    pkData->m_iMaxTurns = pkGame->GetMaxGameTurns();
    pkData->m_iGameEndTurn = pkGame->GetGameEndTurn();
}

// Linux XP2 RVA 0x27633c0
void Instance::Fill(const GameCore::Game::Instance* pkGame, GameCore::Game::Reflection::Variants1* pkData, bool) {
    pkData->m_iCurrentTurn = pkGame->GetCurrentGameTurn();
}

// Linux XP2 RVA 0x2763090
const GameCore::Cache::Context::Instance & Instance::GetParent() const {
    return *m_pkParent;
}

} // namespace GameCore::Cache::Game
