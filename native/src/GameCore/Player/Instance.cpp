#include "GameCore/Message/Signal.inl"
#include "GameCore/ParentPtr.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/EspionageManager.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_GOLD, YIELD_SCIENCE, YIELD_FAITH; }
namespace GameCore::Configuration::Player { extern Data::VariantKey Key_IsAlive; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b31ef0
const GameCore::Map::Player::Visibility::Instance & Instance::GetVisibility() const {
    return Context::Globals::GetPlayerVisibility(GetID());
}

// Linux XP2 RVA 0x2b31f00
GameCore::Map::Player::Visibility::Instance & Instance::EditVisibility() {
    return Context::Globals::EditPlayerVisibility().EditVisibility(GetID());
}

// Linux XP2 RVA 0x2b32ae0
GameCore::AI::Espionage & Instance::GetEspionageAI() {
    return Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager().GetEspionageAi(GetID());
}

// Linux XP2 RVA 0x2b32b20
const GameCore::AI::Espionage & Instance::GetEspionageAI() const {
    return Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager().GetEspionageAi(GetID());
}

} // namespace GameCore::Player

#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariable/Functions.hpp"
#include "GameEffects/Validation.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityManager.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Heroes.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/InitializationParameters.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Quests.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Scoring.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Leader_XP2.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "Data/VariantKey.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameEffects/Instance.hpp"

// Linux XP2 RVA 0x2b30eb0
void GameCore::Player::Instance::InitializeCivilization() {
}

#include "GameCore/Game/Processor.hpp"
#include "GameCore/Phase/Processor.hpp"
#include <algorithm>

#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/PlayerDiploInitParameters.hpp"
#include "GameCore/Player/AdditionalPillaging.hpp"
#include "GameCore/Player/ChopFeatureBehavior.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/IndexList.inl"
#include "RecycledIDContainer.inl"
#include "FixedPointT.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b30cd0
void Instance::InitializeAiSystems() {
    if (!GameCore::AI::GlobalAi::IsInstanced()) return;
    if (!GameCore::AI::GlobalAi::Get().IsInitialized()) return;

    m_pkAiControlManager->Initialize(this);
    m_pkUnitPlanningManager->Initialize(this);
    m_pkInfluenceMap->Initialize(this);
    m_pkCityAIManager->Initialize(this);
    m_pkCultureAi->Initialize(this);
    m_pkDiplomaticAi->Initialize(this);
    m_pkEconomicAI->Initialize(this);
    GameCore::AI::Governors::Edit(this).Initialize(this);
    m_pkGrandStrategicAI->Initialize(this);
    m_pkHomelandAI->Initialize(this);
    m_pkMilitaryAI->Initialize(this);
    m_pkResearchAI->Initialize(this);
    m_pkTacticalAI->Initialize(this);
    m_pkTargetingAI->Initialize(this);
    m_pkBehaviorMonitor->Initialize(this);
}

// Linux XP2 RVA 0x2b2c900
Instance::Instance(GameCore::PlayerTypes eID)
    : m_syncArchive(*this, AutoVariableString("Player"), AutoVariable::GetSyncManager()),
      m_id(AutoVariableString("m_id"), m_syncArchive, eID, false),
      m_iModifiedTiles(AutoVariableString("m_iModifiedTiles"), m_syncArchive),
      m_iScore(AutoVariableString("m_iScore"), m_syncArchive),
      m_iModifiedPillageDistrict(AutoVariableString("m_iModifiedPillageDistrict"), m_syncArchive, 0, false),
      m_iModifiedPillageImprovement(AutoVariableString("m_iModifiedPillageImprovement"), m_syncArchive, 0, false),
      m_iUnitModifiedDistrictPercent(AutoVariableString("m_iUnitModifiedDistrictPercent"), m_syncArchive, 0, false),
      m_iUnitModifiedProjectPercent(AutoVariableString("m_iUnitModifiedProjectPercent"), m_syncArchive, 0, false),
      m_iUnitModifiedWonderPercent(AutoVariableString("m_iUnitModifiedWonderPercent"), m_syncArchive, 0, false),
      m_iModifiedScoringScenario1(AutoVariableString("m_iModifiedScoringScenario1"), m_syncArchive, 0, false),
      m_iModifiedScoringScenario2(AutoVariableString("m_iModifiedScoringScenario2"), m_syncArchive, 0, false),
      m_iModifiedScoringScenario3(AutoVariableString("m_iModifiedScoringScenario3"), m_syncArchive, 0, false),
      m_iModifiedLevyTokens(AutoVariableString("m_iModifiedLevyTokens"), m_syncArchive, 0, false),
      m_iGoldenAgeAddTradeRoute(AutoVariableString("m_iGoldenAgeAddTradeRoute"), m_syncArchive, 0, false),
      m_iFoundForeignContinentCityAddTradeRoute(
          AutoVariableString("m_iFoundForeignContinentCityAddTradeRoute"), m_syncArchive, 0, false),
      m_iIgnoreStrategicResourceLevied(AutoVariableString("m_iIgnoreStrategicResourceLevied"), m_syncArchive, 0, false),
      m_iHealingFromDispersal(AutoVariableString("m_iHealingFromDispersal"), m_syncArchive, 0, false),
      m_bIsAlive(AutoVariableString("m_bIsAlive"), m_syncArchive),
      m_bWasEverAlive(AutoVariableString("m_bWasEverAlive"), m_syncArchive),
      m_bIsTurnActive(AutoVariableString("m_bIsTurnActive"), m_syncArchive),
      m_bDynamicTurnsSimultaneousMode(AutoVariableString("m_bDynamicTurnsSimultaneousMode"), m_syncArchive, true, false),
      m_bCircumnavigatedWorld(AutoVariableString("m_bCircumnavigatedWorld"), m_syncArchive, false, false),
      m_eHandicap(AutoVariableString("m_eHandicap"), m_syncArchive, GameCore::HandicapTypes(-1), false),
      m_eMoveCapitalDistrict(AutoVariableString("m_eMoveCapitalDistrict"), m_syncArchive, GameCore::DistrictTypes(-1), false),
      m_eMoveCapitalProject(AutoVariableString("m_eMoveCapitalProject"), m_syncArchive, GameCore::ProjectTypes(-1), false),
      m_abUnitsEncountered(AutoVariableString("m_abUnitsEncountered"), m_syncArchive),
      m_abRevealedFeatures(AutoVariableString("m_abRevealedFeatures"), m_syncArchive),
      m_abRevealedContinents(AutoVariableString("m_abRevealedContinents"), m_syncArchive),
      m_aAllowedImprovements(AutoVariableString("m_aAllowedImprovements"), m_syncArchive),
      m_goodyHutReplacements(AutoVariableString("m_goodyHutReplacements"), m_syncArchive),
      m_aRandomEventsAvoided(AutoVariableString("m_aRandomEventsAvoided"), m_syncArchive),
      m_aTerrainWorkImpassable(AutoVariableString("m_aTerrainWorkImpassable"), m_syncArchive),
      m_aRandomEventNoUnitDamage(AutoVariableString("m_aRandomEventNoUnitDamage"), m_syncArchive),
      m_aRandomEventModifiedDamageOpposingPlayer(
          AutoVariableString("m_aRandomEventModifiedDamageOpposingPlayer"), m_syncArchive),
      m_aPlayerAgendas(AutoVariableString("m_aPlayerAgendas"), m_syncArchive),
      m_aAgendaVisibilities(AutoVariableString("m_aAgendaVisibilities"), m_syncArchive),
      m_aFoundForeignContinentCityAddUnitClass(
          AutoVariableString("m_aFoundForeignContinentCityAddUnitClass"), m_syncArchive),
      m_aDistrictAddNavalUnit(AutoVariableString("m_aDistrictAddNavalUnit"), m_syncArchive),
      m_kProperties(AutoVariableString("m_kProperties"), m_syncArchive),
      m_viSpecialAllowedProjects(AutoVariableString("m_viSpecialAllowedProjects"), m_syncArchive),
      m_aChopBehaviors(AutoVariableString("m_aChopBehaviors"), m_syncArchive),
      m_aPillageAdditionals(AutoVariableString("m_aPillageAdditionals"), m_syncArchive),
      m_aCO2GenerationReductions(AutoVariableString("m_aCO2GenerationReductions"), m_syncArchive),
      m_bMilitaryCombatAdjacency(AutoVariableString("m_bMilitaryCombatAdjacency"), m_syncArchive, false, false),
      m_pkPlayerSignals(), m_eEndTurnBlockingType(), m_bIsScratch(false), m_bIsObserver(false),
      m_Initialized(false), m_bInUse(false), m_ModifierObject() {
    m_pkTrade = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 202, 51, 0) GameCore::Player::Trade();
    m_pkUnits = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 203, 51, 0) GameCore::Player::Units();
    m_pkCities = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 204, 51, 0) GameCore::Player::Cities(this);
    m_pkNameManager = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 205, 51, 0) GameCore::Player::NameManager(this);
    m_pkDiplomacy = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 206, 51, 0) GameCore::Player::Diplomacy();
    m_pkDistricts = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 207, 51, 0) GameCore::Player::Districts(this);
    m_pkCulture = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 208, 51, 0) GameCore::Player::Culture(this);
    m_pkEspionage = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 209, 51, 0) GameCore::Player::Espionage();
    m_pkResources = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 210, 51, 0) GameCore::Player::Resources(this);
    m_pkScoring = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 211, 51, 0) GameCore::Player::Scoring(this);
    m_pkStats = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 212, 51, 0) GameCore::Player::Stats(this);
    m_pkTechs = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 213, 51, 0) GameCore::Player::Techs(this);
    m_pkReligion = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 214, 51, 0) GameCore::Player::Religion(this);
    m_pkFormations = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 215, 51, 0) GameCore::Player::Formations(this);
    m_pkGoodyHut = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 216, 51, 0) GameCore::Player::Goody_Hut(this);
    m_pkEras = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 217, 51, 0) GameCore::Player::Eras(this);
    m_pkGreatPeoplePoints = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 218, 51, 0) GameCore::Player::GreatPeoplePoints();
    m_pkInfluence = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 219, 51, 0) GameCore::Player::Influence();
    m_pkQuests = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 220, 51, 0) GameCore::Player::Quests();
    m_pkWMDs = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 221, 51, 0) GameCore::Player::WMDs(this);
    m_pkImprovements = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 222, 51, 0) GameCore::Player::Improvements(this);
    m_pkHeroes = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 223, 51, 0) GameCore::Player::Heroes(this);
    m_pkCulturalIdentity = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 224, 51, 0) GameCore::Player::CulturalIdentity();
    m_pkTreasury = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 225, 51, 0) GameCore::Player::Treasury(this);
    m_pkTurnManager = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 226, 51, 0) GameCore::Player::TurnManager(this);
    m_pkEventManager = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 227, 51, 0) GameCore::Player::EventManager(this);
    m_pkCityAIManager = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 229, 51, 0) GameCore::AI::CityManager(this);
    m_pkCultureAi = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 230, 51, 0) GameCore::AI::CultureAi();
    m_pkDiplomaticAi = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 231, 51, 0) GameCore::AI::Diplomatic();
    m_pkEconomicAI = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 232, 51, 0) GameCore::AI::Economic();
    m_pkGrandStrategicAI = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 233, 51, 0) GameCore::AI::GrandStrategic();
    m_pkHomelandAI = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 234, 51, 0) GameCore::AI::Homeland();
    m_pkMilitaryAI = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 235, 51, 0) GameCore::AI::Military();
    m_pkResearchAI = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 236, 51, 0) GameCore::AI::Research();
    m_pkTacticalAI = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 237, 51, 0) GameCore::AI::Tactical();
    m_pkTargetingAI = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 238, 51, 0) GameCore::AI::Targets();
    m_pkUnitPlanningManager = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 239, 51, 0) GameCore::AI::Planning::Manager();
    m_pkBehaviorMonitor = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 240, 51, 0) GameCore::AI::BehaviorTree::Manager();
    m_pkAiControlManager = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 241, 51, 0) GameCore::AI::Control::Manager();
    m_pkInfluenceMap = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 242, 51, 0) GameCore::AI::InfluenceMap();
}

// Linux XP2 RVA 0x2b2f450
void Instance::SetModifierObject(GameEffects::ModifierObjectReference object) const {
    const_cast<Instance*>(this)->m_ModifierObject = std::move(object);
}

// Linux XP2 RVA 0x2b2f4a0
// Linux XP2 RVA 0x2b2e9f0
Instance::~Instance() {
    SetModifierObject(nullptr);
    GameEffects::Instance* gameEffects = GameCore::Context::Globals::GetGame()->GetGameEffects();
    if (gameEffects) {
        GameEffects::Validation validation(*gameEffects);
        validation.Check_NoPlayerReferences(this);
    }

    delete m_pkTrade;
    delete m_pkUnits;
    delete m_pkCities;
    delete m_pkNameManager;
    delete m_pkDiplomacy;
    delete m_pkDistricts;
    delete m_pkCulture;
    delete m_pkEspionage;
    delete m_pkResources;
    delete m_pkScoring;
    delete m_pkStats;
    delete m_pkTechs;
    delete m_pkReligion;
    delete m_pkFormations;
    delete m_pkGoodyHut;
    delete m_pkEras;
    delete m_pkGreatPeoplePoints;
    delete m_pkInfluence;
    delete m_pkQuests;
    delete m_pkWMDs;
    delete m_pkImprovements;
    delete m_pkHeroes;
    delete m_pkCulturalIdentity;
    delete m_pkTreasury;
    delete m_pkTurnManager;
    delete m_pkEventManager;
    delete m_pkCityAIManager;
    delete m_pkCultureAi;
    delete m_pkDiplomaticAi;
    delete m_pkEconomicAI;
    delete m_pkGrandStrategicAI;
    delete m_pkHomelandAI;
    delete m_pkMilitaryAI;
    delete m_pkResearchAI;
    delete m_pkTacticalAI;
    delete m_pkTargetingAI;
    delete m_pkUnitPlanningManager;
    delete m_pkBehaviorMonitor;
    delete m_pkAiControlManager;
    delete m_pkInfluenceMap;
}

// Linux XP2 RVA 0x2b2f4c0
bool Instance::Initialize(const GameCore::Player::InitializationParameters& kParams) {
    if (m_Initialized) return true;
    m_bInUse = true;
    CopyAssignment(m_id, kParams.m_ePlayer);
    const auto& handicap = kParams.m_eHandicap;
    CopyAssignment(m_eHandicap, handicap);
    m_bIsScratch = kParams.m_bIsScratch;
    m_bIsObserver = kParams.m_bIsObserver;
    if (!m_bIsScratch && !m_bIsObserver) {
        if (!kParams.m_bSerialization && !kParams.m_bIsCandidate) {
            InitializeAliveState(kParams.m_bAlive);
        }
        m_bWasEverAlive = true;
    }

    auto* syncArchive = &m_syncArchive;
    if (!IsParticipant() || IsScratch()) {
        syncArchive->SetID(0xffffffffu);
    } else {
        syncArchive->SetID(GameCore::Player::ComponentID(
                               m_id.get(), 0, GameCore::Player::ComponentID::PLAYER)
                               .GetBits());
    }

    const auto unitCount = GameCore::Definitions::GetUnitDefinitions().GetCount();
    m_abUnitsEncountered.edit().clear();
    m_abUnitsEncountered.edit().resize(unitCount, false);
    const auto featureCount = GameCore::Definitions::GetFeatureDefinitions().GetCount();
    m_abRevealedFeatures.edit().clear();
    m_abRevealedFeatures.edit().resize(featureCount, false);
    const auto continentCount = GameCore::Definitions::GetContinentDefinitions().GetCount();
    m_abRevealedContinents.edit().clear();
    m_abRevealedContinents.edit().resize(continentCount, false);

    m_pkPlayerSignals.reset(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Instance.cpp", 347, 51, 0)
        GameCore::Player::Signals);
    EditResources().Initialize(this);
    EditStats().Initialize(this);
    EditTechs().Initialize(this);
    EditTreasury().Initialize(this);
    EditEras().Initialize(this);
    EditTurnManager().Initialize(this);
    EditEvents().Initialize(this);
    GameCore::Player::Bonuses::Edit(this).Initialize(this);
    EditEspionage().Initialize(this);
    EditCulture().Initialize(this);
    GameCore::Player::PlayerDiploInitParameters diploParams;
    diploParams.m_bIsScratch = kParams.m_bIsScratch;
    diploParams.m_bSerialization = kParams.m_bSerialization;
    EditDiplomacy().Initialize(this, diploParams);
    EditReligion().Initialize(this, &GameCore::Game::Religion::Edit());
    EditDistricts().Initialize(this);
    EditCities().Initialize(this);
    EditNameManager().Initialize();
    EditUnits().Initialize(this);
    EditFormations().Initialize(this);
    EditGoodyHut().Initialize(this);
    EditTrade().Initialize(this);
    EditGreatPeoplePoints().Initialize(this);
    EditInfluence().Initialize(this);
    EditQuests().Initialize(this);
    EditWMDs().Initialize(this);
    EditHeroes().Initialize(this);
    if (!kParams.m_bIsScratch) {
        EditImprovements().Initialize(this);
        GameCore::Player::Governors::Edit(this).Initialize(this);
        EditCulturalIdentity().Initialize(this);
        GameCore::Player::Congress::Edit(this).Initialize(this);
    }

    const auto terrainCount = GameCore::Definitions::GetTerrainDefinitions().GetCount();
    m_aTerrainWorkImpassable.edit().clear();
    m_aTerrainWorkImpassable.edit().resize(terrainCount, 0);
    const auto randomEventCount = GameCore::Definitions::GetRandomEventDefinitions().GetCount();
    m_aRandomEventNoUnitDamage.edit().clear();
    m_aRandomEventNoUnitDamage.edit().resize(randomEventCount, 0);
    m_aRandomEventModifiedDamageOpposingPlayer.edit().clear();
    m_aRandomEventModifiedDamageOpposingPlayer.edit().resize(randomEventCount, 0);
    m_aPlayerAgendas.edit().assign(
        GameCore::Context::Globals::GetParameters()->AGENDAS_MAJOR_CIV_RANDOM_AGENDAS() +
            GameCore::Context::Globals::GetParameters()->AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS(),
        GameCore::AgendaTypes(-1));
    m_aAgendaVisibilities.edit().assign(
        GameCore::Context::Globals::GetParameters()->AGENDAS_MAJOR_CIV_RANDOM_AGENDAS() +
            GameCore::Context::Globals::GetParameters()->AGENDAS_MAJOR_CIV_HISTORICAL_AGENDAS(),
        GameCore::DiplomaticVisibilityTypes(-1));
    m_viSpecialAllowedProjects.edit().Reset(0);
    m_aChopBehaviors.edit().clear();
    m_aPillageAdditionals.edit().clear();
    m_aCO2GenerationReductions.edit().clear();
    m_aCO2GenerationReductions.edit().resize(4, 0);
    m_goodyHutReplacements.edit().Initialize(GameCore::ImprovementTypes(-1));

    m_kCityDestroyedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnCityDestroyed.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnCityDestroyed));
    m_kCityLiberatedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnCityLiberated.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnCityLiberated));
    m_kCityLoyaltyChangedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnCityLoyaltyChanged.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnCityLiberated));
    m_kPlayerDefeatedHandle = GameCore::Context::Globals::GetGame()->GetSignals().PlayerDefeated.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnPlayerDefeated));
    m_kPlayerLevyMilitaryHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerLevyMilitary.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnPlayerLevyMilitary));
    m_kPlayerGoldenAgeChangedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerGoldenAgeChanged.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnPlayerGoldenAgeChanged));
    m_kCityFoundedNewContinentHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnCityFoundedNewContinent.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnCityFoundedNewContinent));
    m_kDistrictConstructedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnDistrictConstructed.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnDistrictConstructed));
    m_kGreatPersonCreatedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnGreatPersonCreated.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnGreatPersonCreated));
    m_kStartingValues.Initialize();
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x2b30080
void Instance::InitializeAliveState(bool bIsAlive) {
    CopyAssignment(m_bIsAlive, bIsAlive);
    GameCore::Context::Globals::EditConfiguration()->EditPlayerConfiguration(static_cast<uint>(m_id.get())).SetAlive(bIsAlive);
    const uint aliveKey = GameCore::Configuration::Player::Key_IsAlive;
    GameCore::Reporting::ConfigurationEvent::Send(
        GameCore::Reporting::ConfigurationEvent::Type(0x6d134254u, aliveKey), m_id.get(),
        GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues());
}

// Linux XP2 RVA 0x2b30110
void Instance::OnCityDestroyed(const GameCore::City::Instance* city) {
    GameCore::Rules::Players::Get().CityDestroyed(this, city);
}

// Linux XP2 RVA 0x2b30140
void Instance::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance* city) {
    (void)liberator;
    GameCore::Rules::Players::Get().CityLiberated(this, city, 0xd2022433);
}

// Linux XP2 RVA 0x2b30170
void Instance::OnPlayerDefeated(GameCore::PlayerTypes player, GameCore::DefeatTypes defeatType) {
    GameCore::Rules::Players::Get().PlayerDefeated(this, player, defeatType);
}

// Linux XP2 RVA 0x2b301a0
void Instance::OnPlayerLevyMilitary(GameCore::PlayerTypes player1, GameCore::PlayerTypes player2) {
    if (m_iModifiedLevyTokens.get() > 0 && m_id.get() == player1) {
        for (int i = 0; i < m_iModifiedLevyTokens.get(); ++i) {
            m_pkInfluence->GiveFreeTokenToPlayer(player2);
        }
    }
}

// Linux XP2 RVA 0x2b301f0
void Instance::OnPlayerGoldenAgeChanged(GameCore::PlayerTypes player, bool bStarted) {
    if (m_iGoldenAgeAddTradeRoute.get() > 0 && bStarted && m_id.get() == player) {
        m_pkTrade->ChangeOutgoingRouteCapacity(m_iGoldenAgeAddTradeRoute.get());
    }
}

// Linux XP2 RVA 0x2b30220
void Instance::OnCityFoundedNewContinent(GameCore::City::Instance* city,
                                         GameCore::ContinentTypes eContinentType) {
    if (!city || GetCapitalContinent() == eContinentType || city->GetOwner() != m_id.get()) return;
    if (m_iFoundForeignContinentCityAddTradeRoute.get() > 0) {
        m_pkTrade->ChangeOutgoingRouteCapacity(m_iFoundForeignContinentCityAddTradeRoute.get());
    }
    const int size = static_cast<int>(GetFoundForeignContinentCityAddUnitClasses().size());
    if (size > 0) {
        auto aClasses = GetFoundForeignContinentCityAddUnitClasses();
        for (int i = 0; i < size; ++i) {
            const auto& stats = GetStats();
            const auto unitClass = aClasses[static_cast<unsigned>(i)];
            GameCore::UnitTypes eBestUnit = stats.GetBestUnitOfPromotionClass(unitClass);
            GameCore::Unit::Instance* pUnit = GameCore::City::Manager::CreateUnit(
                city, eBestUnit, city->GetLocation(), GameCore::MilitaryFormationTypes(0), false);
            static_cast<void>(pUnit);
        }
    }
}

// Linux XP2 RVA 0x2b30340
void Instance::OnDistrictConstructed(GameCore::District::Instance* district, bool bFirst) {
    if (!district || district->GetOwner() != m_id.get() || !bFirst) return;
    if (GetDistrictAddNavalUnitsArray().size() == 0) return;
    if (!GetDistrictAddNavalUnits(district->GetType())) return;
    const auto unit = GetStats().GetBestUnitOfDomain(GameCore::DomainTypes(0));
    GameCore::City::Manager::CreateUnit(district->EditCity(), unit, district->GetLocation(),
                                        GameCore::MilitaryFormationTypes(0), false);
}

// Linux XP2 RVA 0x2b30400
void Instance::OnGreatPersonCreated(GameCore::Unit::Instance* pUnit,
                                    GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int) {
    if (!pUnit || pUnit->GetOwner() != m_id.get()) return;
    auto& congress = GameCore::Player::Congress::Edit(GetID());
    if (congress.GetGreatPersonFavorModifier() <= 0) return;
    const int adjusted = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
        congress.GetGreatPersonFavorModifier());
    congress.ChangeDiplomaticFavor(adjusted, static_cast<GameCore::FavorChangeReason>(8));
}

// Linux XP2 RVA 0x2b304e0
void Instance::SetAlive(bool bIsAlive) {
    const bool changed = m_bIsAlive != bIsAlive;
    InitializeAliveState(bIsAlive);
    GameCore::Player::Manager::GetInstance().InitializeLists();
    if (bIsAlive && changed) {
        GameCore::Player::Processor::SetPlayerRevived(*this);
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerRevived.Dispatch(this);
    }
    if (changed) {
        GameCore::Reporting::Event::Type eventType(0xa0a8f479u);
        GameCore::Reporting::Value player(0xf06a2af2u, static_cast<int>(GetID()));
        GameCore::Reporting::Value alive(0x15808e44u, m_bIsAlive.get());
        GameCore::Reporting::Event::Send(eventType, player, alive);
    }
}

// Linux XP2 RVA 0x2b305f0
void Instance::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_kCityDestroyedHandle.Unsubscribe();
    m_kCityLiberatedHandle.Unsubscribe();
    m_kCityLoyaltyChangedHandle.Unsubscribe();
    m_kPlayerDefeatedHandle.Unsubscribe();
    m_kPlayerLevyMilitaryHandle.Unsubscribe();
    m_kPlayerGoldenAgeChangedHandle.Unsubscribe();
    m_kCityFoundedNewContinentHandle.Unsubscribe();
    m_kDistrictConstructedHandle.Unsubscribe();
    m_kGreatPersonCreatedHandle.Unsubscribe();
    m_syncArchive.SetID(0xffffffffu);
    SharedClears();
    m_pkBehaviorMonitor->Uninitialize();
    m_pkCultureAi->Uninitialize();
    m_pkDiplomaticAi->Uninitialize();
    m_pkEconomicAI->Uninitialize();
    GameCore::AI::Governors::Edit(this).Uninitialize();
    m_pkGrandStrategicAI->Uninitialize();
    m_pkHomelandAI->Uninitialize();
    m_pkMilitaryAI->Uninitialize();
    m_pkResearchAI->Uninitialize();
    m_pkHomelandAI->Uninitialize();
    m_pkTacticalAI->Uninitialize();
    m_pkTargetingAI->Uninitialize();
    m_pkUnitPlanningManager->Uninitialize();
    m_pkInfluenceMap->Uninitialize();
    m_pkAiControlManager->Uninitialize();
    m_pkCityAIManager->Uninitialize();
    m_abUnitsEncountered.edit().clear();
    m_abRevealedFeatures.edit().clear();
    m_abRevealedContinents.edit().clear();
    EditFormations().Uninitialize();
    EditCities().Uninitialize();
    EditNameManager().Uninitialize();
    EditDistricts().Uninitialize();
    EditUnits().Uninitialize();
    EditDiplomacy().Uninitialize();
    EditCulture().Uninitialize();
    EditReligion().Uninitialize();
    EditResources().Uninitialize();
    EditStats().Uninitialize();
    EditTechs().Uninitialize();
    EditTreasury().Uninitialize();
    EditEras().Uninitialize();
    EditTurnManager().Uninitialize();
    EditEvents().Uninitialize();
    EditGoodyHut().Uninitialize();
    EditTrade().Uninitialize();
    EditGreatPeoplePoints().Uninitialize();
    EditInfluence().Uninitialize();
    EditQuests().Uninitialize();
    EditWMDs().Uninitialize();
    EditHeroes().Uninitialize();
    EditImprovements().Uninitialize();
    GameCore::Player::Governors::Edit(this).Uninitialize();
    EditCulturalIdentity().Uninitialize();
    GameCore::Player::Bonuses::Edit(this).Uninitialize();
    EditEspionage().Uninitialize();
    EditEvents().Uninitialize();
    m_aAllowedImprovements.edit().clear();
    m_goodyHutReplacements.edit().Reset(GameCore::ImprovementTypes(-1));
    m_aRandomEventsAvoided.edit().clear();
    m_aFoundForeignContinentCityAddUnitClass.edit().clear();
    m_aDistrictAddNavalUnit.edit().clear();
    m_viSpecialAllowedProjects.edit().Reset(0);
    m_aChopBehaviors.edit().clear();
    m_aPillageAdditionals.edit().clear();
    m_aPlayerAgendas.edit().clear();
    m_aAgendaVisibilities.edit().clear();
    m_pkPlayerSignals.reset();
    m_kStartingValues.Uninitialize();
}

// Linux XP2 RVA 0x2b30a70
void Instance::SharedClears() {
    m_bIsAlive = false;
    m_bWasEverAlive = false;
    m_bIsScratch = false;
    m_bIsObserver = false;
    m_iScore = 0;
    m_bIsTurnActive = false;
    m_bDynamicTurnsSimultaneousMode = true;
    m_bCircumnavigatedWorld = false;
    m_bMilitaryCombatAdjacency = false;
    m_eEndTurnBlockingType = GameCore::EndTurnBlockingTypes(0);
    m_eHandicap = GameCore::HandicapTypes(-1);
    m_eMoveCapitalDistrict = GameCore::DistrictTypes(-1);
    m_iModifiedTiles = 0;
    m_iModifiedPillageDistrict = 0;
    m_iModifiedPillageImprovement = 0;
    m_iUnitModifiedDistrictPercent = 0;
    m_iUnitModifiedProjectPercent = 0;
    m_iUnitModifiedWonderPercent = 0;
    m_iModifiedScoringScenario1 = 0;
    m_iModifiedScoringScenario2 = 0;
    m_iModifiedScoringScenario3 = 0;
    m_iModifiedLevyTokens = 0;
    m_iGoldenAgeAddTradeRoute = 0;
    m_iFoundForeignContinentCityAddTradeRoute = 0;
    m_iIgnoreStrategicResourceLevied = 0;
    m_iHealingFromDispersal = 0;
}

// Linux XP2 RVA 0x2b31610
GameCore::MinorCivBonusTypes Instance::GetMinorCivBonus() const {
    const GameCore::LeaderTypes leaderID = GetConfiguration().GetLeaderTypeID();
    if (leaderID == GameCore::LeaderTypes(-1)) return GameCore::MinorCivBonusTypes(-1);
    const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<unsigned>(leaderID));
    if (!leader) return GameCore::MinorCivBonusTypes(-1);
    const auto* xp2Leader = GameCore::Definitions::GetLeader_XP2Definitions().Find(leader->GetLeaderTypeHash());
    if (!xp2Leader) return GameCore::MinorCivBonusTypes(-1);
    const auto* bonus = GameCore::Definitions::GetMinorCivBonusDefinitions().Find(xp2Leader->GetMinorCivBonusType());
    return bonus ? static_cast<GameCore::MinorCivBonusTypes>(bonus->GetCollectionIndex())
                 : GameCore::MinorCivBonusTypes(-1);
}

// Linux XP2 RVA 0x2b31b00
void Instance::GrantYield(GameCore::YieldTypes eYield, GameCore::FixedPoint xAmount) {
    if (eYield == YIELD_CULTURE) EditCulture().ChangeCurrentCulturalProgress(xAmount);
    else if (eYield == YIELD_GOLD) EditTreasury().ChangeGoldBalance(xAmount);
    else if (eYield == YIELD_SCIENCE) EditTechs().ChangeCurrentResearchProgress(xAmount);
    else if (eYield == YIELD_FAITH) EditReligion().ChangeFaithBalance(xAmount);
}

// Linux XP2 RVA 0x2b31be0
GameCore::FixedPoint Instance::GetYieldRate(GameCore::YieldTypes eYield) const {
    const int index = GameCore::Definitions::GetYieldDefinitions().FindIndex(static_cast<unsigned>(eYield));
    if (index == static_cast<int>(YIELD_CULTURE)) return GetCulture().GetCultureYield();
    if (index == static_cast<int>(YIELD_GOLD)) return GetTreasury().GetGoldYield();
    if (index == static_cast<int>(YIELD_SCIENCE)) return GetTechs().GetScienceYield();
    if (index == static_cast<int>(YIELD_FAITH)) return GetReligion().GetFaithYield();
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2b32220
void Instance::AddChopFeatureBehavior(GameCore::FeatureTypes eFeature, bool bBan,
                                      GameCore::YieldTypes eYield, int iAmount) {
    GameCore::Player::ChopFeatureBehavior behavior;
    behavior.m_eFeatureType = eFeature;
    behavior.m_bBan = bBan;
    if (!bBan) {
        behavior.m_eYield = eYield;
        behavior.m_iAmount = iAmount;
    }
    m_aChopBehaviors.edit().push_back(behavior);
}

// Linux XP2 RVA 0x2b32e30
int Instance::GetCO2GenerationReduction(GameCore::ResourceUsageType eUsageType) const {
    int reduction = 0;
    if (static_cast<unsigned>(eUsageType) <= 3) {
        reduction = m_aCO2GenerationReductions.get()[static_cast<int>(eUsageType)];
    }
    return reduction;
}

} // namespace GameCore::Player

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_GOLD, YIELD_SCIENCE, YIELD_FAITH; }

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe5110
const GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() const {
    return *m_pkDiplomaticAi;
}

// Linux XP2 RVA 0x2020280
GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() {
    return *m_pkDiplomaticAi;
}

// Linux XP2 RVA 0x20204a0
GameCore::AI::Homeland & Instance::GetHomelandAI() {
    return *m_pkHomelandAI;
}

// Linux XP2 RVA 0x2020570
GameCore::AI::Tactical & Instance::GetTacticalAI() {
    return *m_pkTacticalAI;
}

// Linux XP2 RVA 0x208ea40
const GameCore::Player::WMDs & Instance::GetWMDs() const {
    return *m_pkWMDs;
}

// Linux XP2 RVA 0x2421ef0
GameCore::Player::WMDs & Instance::EditWMDs() {
    return *m_pkWMDs;
}

// Linux XP2 RVA 0x24245b0
GameCore::Player::Heroes & Instance::EditHeroes() {
    return *m_pkHeroes;
}

// Linux XP2 RVA 0x265a690
const GameCore::Player::Heroes & Instance::GetHeroes() const {
    return *m_pkHeroes;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcc140
GameCore::PlayerTypes Instance::GetID() const {
    return m_id.get();
}

// Linux XP2 RVA 0x1fcc8d0
GameCore::AI::GrandStrategic & Instance::GetGrandStrategicAI() {
    return *m_pkGrandStrategicAI;
}

// Linux XP2 RVA 0x1fcca90
GameCore::AI::Control::Manager & Instance::GetAiControlManager() {
    return *m_pkAiControlManager;
}

// Linux XP2 RVA 0x1fccc20
const GameCore::Player::Cities & Instance::GetCities() const {
    return *m_pkCities;
}

// Linux XP2 RVA 0x1fccc70
const GameCore::Player::Units & Instance::GetUnits() const {
    return *m_pkUnits;
}

// Linux XP2 RVA 0x1fcccd0
const GameCore::Player::Districts & Instance::GetDistricts() const {
    return *m_pkDistricts;
}

// Linux XP2 RVA 0x1fccde0
GameCore::AI::BehaviorTree::Manager & Instance::GetBehaviorTreeManager() {
    return *m_pkBehaviorMonitor;
}

// Linux XP2 RVA 0x1fcce80
GameCore::AI::Military & Instance::GetMilitaryAI() {
    return *m_pkMilitaryAI;
}

// Linux XP2 RVA 0x1fcd0f0
const GameCore::Player::Trade & Instance::GetTrade() const {
    return *m_pkTrade;
}

// Linux XP2 RVA 0x1fcd110
const GameCore::Player::Techs & Instance::GetTechs() const {
    return *m_pkTechs;
}

// Linux XP2 RVA 0x1fcd150
const GameCore::AI::Targets & Instance::GetTargets() const {
    return *m_pkTargetingAI;
}

// Linux XP2 RVA 0x1fcd190
const GameCore::Player::Resources & Instance::GetResources() const {
    return *m_pkResources;
}

// Linux XP2 RVA 0x1fceb10
GameCore::AI::CultureAi & Instance::GetCultureAI() {
    return *m_pkCultureAi;
}

// Linux XP2 RVA 0x1fcebf0
GameCore::AI::Research & Instance::GetResearchAI() {
    return *m_pkResearchAI;
}

// Linux XP2 RVA 0x1fd02a0
GameCore::Player::Signals & Instance::GetSignals() {
    return *m_pkPlayerSignals;
}

// Linux XP2 RVA 0x1fd0e40
GameCore::AI::CityManager & Instance::GetCityManager() {
    return *m_pkCityAIManager;
}

// Linux XP2 RVA 0x1fe23c0
const GameCore::AI::GrandStrategic & Instance::GetGrandStrategicAI() const {
    return *m_pkGrandStrategicAI;
}

// Linux XP2 RVA 0x1fe2560
const GameCore::AI::Research & Instance::GetResearchAI() const {
    return *m_pkResearchAI;
}

// Linux XP2 RVA 0x1fe2580
const GameCore::AI::CultureAi & Instance::GetCultureAI() const {
    return *m_pkCultureAi;
}

// Linux XP2 RVA 0x1fe2640
const GameCore::AI::Military & Instance::GetMilitaryAI() const {
    return *m_pkMilitaryAI;
}

// Linux XP2 RVA 0x1fe27b0
const GameCore::Player::Stats & Instance::GetStats() const {
    return *m_pkStats;
}

// Linux XP2 RVA 0x1fe28b0
const GameCore::Player::Culture & Instance::GetCulture() const {
    return *m_pkCulture;
}

// Linux XP2 RVA 0x1fe4d90
GameCore::Player::Units & Instance::EditUnits() {
    return *m_pkUnits;
}

// Linux XP2 RVA 0x1fe50a0
GameCore::AI::Economic & Instance::GetEconomicAI() {
    return *m_pkEconomicAI;
}

// Linux XP2 RVA 0x1fe51f0
const GameCore::Player::Religion & Instance::GetReligion() const {
    return *m_pkReligion;
}

// Linux XP2 RVA 0x1fe5670
const GameCore::Player::Diplomacy & Instance::GetDiplomacy() const {
    return *m_pkDiplomacy;
}

// Linux XP2 RVA 0x1fe58f0
const GameCore::AI::Control::Manager & Instance::GetAiControlManager() const {
    return *m_pkAiControlManager;
}

// Linux XP2 RVA 0x2020230
GameCore::AI::Planning::Manager & Instance::EditUnitPlanning() {
    return *m_pkUnitPlanningManager;
}

// Linux XP2 RVA 0x2020310
GameCore::AI::Targets & Instance::EditTargets() {
    return *m_pkTargetingAI;
}

// Linux XP2 RVA 0x2020890
bool Instance::IsParticipant() const {
    return m_bWasEverAlive.get();
}

// Linux XP2 RVA 0x2036930
const GameCore::Player::Eras & Instance::GetEras() const {
    return *m_pkEras;
}

// Linux XP2 RVA 0x2037910
GameCore::Player::Culture & Instance::EditCulture() {
    return *m_pkCulture;
}

// Linux XP2 RVA 0x206da80
GameCore::Player::Diplomacy & Instance::EditDiplomacy() {
    return *m_pkDiplomacy;
}

// Linux XP2 RVA 0x206f260
const GameCore::Player::Espionage & Instance::GetEspionage() const {
    return *m_pkEspionage;
}

// Linux XP2 RVA 0x206f340
const GameCore::Player::Treasury & Instance::GetTreasury() const {
    return *m_pkTreasury;
}

// Linux XP2 RVA 0x208ec20
const GameCore::Player::Influence & Instance::GetInfluence() const {
    return *m_pkInfluence;
}

// Linux XP2 RVA 0x208ec80
GameCore::Player::Influence & Instance::EditInfluence() {
    return *m_pkInfluence;
}

// Linux XP2 RVA 0x20a1090
const GameCore::Player::GreatPeoplePoints & Instance::GetGreatPeoplePoints() const {
    return *m_pkGreatPeoplePoints;
}

// Linux XP2 RVA 0x20a8cb0
GameCore::Player::Cities & Instance::EditCities() {
    return *m_pkCities;
}

// Linux XP2 RVA 0x20e0980
const GameCore::Player::Improvements & Instance::GetImprovements() const {
    return *m_pkImprovements;
}

// Linux XP2 RVA 0x20f31f0
const GameCore::AI::BehaviorTree::Manager & Instance::GetBehaviorTreeManager() const {
    return *m_pkBehaviorMonitor;
}

// Linux XP2 RVA 0x2103f00
const GameCore::Player::StartingValues & Instance::GetStartingValues() {
    return m_kStartingValues;
}

// Linux XP2 RVA 0x2103ff0
bool Instance::WasEverAlive() const {
    return m_bWasEverAlive.get();
}

// Linux XP2 RVA 0x21269d0
const GameCore::AI::InfluenceMap & Instance::GetInfluenceMap() const {
    return *m_pkInfluenceMap;
}

// Linux XP2 RVA 0x2189e70
GameCore::Player::Techs & Instance::EditTechs() {
    return *m_pkTechs;
}

// Linux XP2 RVA 0x21de240
const ::Types::Vector<GameCore::AgendaTypes, ::Types::LinearAlloc::Default<1, 0> > & Instance::GetAgendas() const {
    return m_aPlayerAgendas.get();
}

// Linux XP2 RVA 0x21e3b30
bool Instance::IsObserver() const {
    return m_bIsObserver;
}

// Linux XP2 RVA 0x21e3b40
bool Instance::IsScratch() const {
    return m_bIsScratch;
}

// Linux XP2 RVA 0x241f780
GameCore::Player::Religion & Instance::EditReligion() {
    return *m_pkReligion;
}

// Linux XP2 RVA 0x24204c0
GameCore::Player::Trade & Instance::EditTrade() {
    return *m_pkTrade;
}

// Linux XP2 RVA 0x24212e0
GameCore::Player::Treasury & Instance::EditTreasury() {
    return *m_pkTreasury;
}

// Linux XP2 RVA 0x2421350
GameCore::Player::GreatPeoplePoints & Instance::EditGreatPeoplePoints() {
    return *m_pkGreatPeoplePoints;
}

// Linux XP2 RVA 0x24215a0
void Instance::ChangeNumberOfModifiedCityTiles(int iModifier) {
    m_iModifiedTiles = m_iModifiedTiles.get() + iModifier;
}

// Linux XP2 RVA 0x24215d0
GameCore::Player::Espionage & Instance::EditEspionage() {
    return *m_pkEspionage;
}

// Linux XP2 RVA 0x2421650
GameCore::Player::Resources & Instance::EditResources() {
    return *m_pkResources;
}

// Linux XP2 RVA 0x2421a10
const ::Data::TypedVariantMap & Instance::GetDynamicProperties() const {
    return m_kProperties.get();
}

// Linux XP2 RVA 0x2421bf0
void Instance::EditUnitModifiedDistrictPercent(int iChange) {
    m_iUnitModifiedDistrictPercent = m_iUnitModifiedDistrictPercent.get() + iChange;
}

// Linux XP2 RVA 0x2421c40
void Instance::EditUnitModifiedWonderPercent(int iChange) {
    m_iUnitModifiedWonderPercent = m_iUnitModifiedWonderPercent.get() + iChange;
}

// Linux XP2 RVA 0x2423c00
void Instance::SetCombatAdjacency(bool bNewValue) {
    m_bMilitaryCombatAdjacency.edit() = bNewValue;
}

// Linux XP2 RVA 0x2423e20
GameCore::Player::Stats & Instance::EditStats() {
    return *m_pkStats;
}

// Linux XP2 RVA 0x24243d0
GameCore::Player::Districts & Instance::EditDistricts() {
    return *m_pkDistricts;
}

// Linux XP2 RVA 0x2428ac0
GameCore::Player::CulturalIdentity & Instance::EditCulturalIdentity() {
    return *m_pkCulturalIdentity;
}

// Linux XP2 RVA 0x2428e10
void Instance::EditUnitModifiedProjectPercent(int iChange) {
    m_iUnitModifiedProjectPercent = m_iUnitModifiedProjectPercent.get() + iChange;
}

// Linux XP2 RVA 0x2429020
void Instance::ChangePillageDistrictModifiers(int iChange) {
    m_iModifiedPillageDistrict.edit() += iChange;
}

// Linux XP2 RVA 0x2429050
void Instance::ChangePillageImprovementModifiers(int iChange) {
    m_iModifiedPillageImprovement.edit() += iChange;
}

// Linux XP2 RVA 0x242b600
void Instance::SetDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict) {
    m_aDistrictAddNavalUnit.edit().push_back(eDistrict);
}

// Linux XP2 RVA 0x242c280
void Instance::SetMoveCapitalDistrict(GameCore::DistrictTypes eDistrict) {
    m_eMoveCapitalDistrict = eDistrict;
}

// Linux XP2 RVA 0x242c2a0
void Instance::SetMoveCapitalProject(GameCore::ProjectTypes eProject) {
    m_eMoveCapitalProject = eProject;
}

// Linux XP2 RVA 0x242c4f0
void Instance::ChangeHealingFromDispersal(int iChange) {
    m_iHealingFromDispersal = m_iHealingFromDispersal.get() + iChange;
}

// Linux XP2 RVA 0x242c960
void Instance::ChangeTerrainWorkImpassable(int iDelta, GameCore::TerrainTypes eTerrain) {
    m_aTerrainWorkImpassable.edit()[static_cast<size_t>(eTerrain)] += iDelta;
}

// Linux XP2 RVA 0x242cc50
void Instance::SetFoundForeignContinentCityAddUnitClasses(GameCore::UnitPromotionClassTypes eUnitClass) {
    m_aFoundForeignContinentCityAddUnitClass.edit().push_back(eUnitClass);
}

// Linux XP2 RVA 0x242cf30
void Instance::ChangeIgnoreStrategicResourceLevied(int iChange) {
    m_iIgnoreStrategicResourceLevied = m_iIgnoreStrategicResourceLevied.get() + iChange;
}

// Linux XP2 RVA 0x242d2b0
bool Instance::HasCircumnavigatedWorld() const {
    return m_bCircumnavigatedWorld.get();
}

// Linux XP2 RVA 0x242d410
void Instance::ChangeFoundForeignContinentCityTradeRoute(int iChange) {
    m_iFoundForeignContinentCityAddTradeRoute = m_iFoundForeignContinentCityAddTradeRoute.get() + iChange;
}

// Linux XP2 RVA 0x242d440
void Instance::ChangeGoldenAgeAddTradeRoute(int iChange) {
    m_iGoldenAgeAddTradeRoute = m_iGoldenAgeAddTradeRoute.get() + iChange;
}

// Linux XP2 RVA 0x242d490
void Instance::ChangeModifiedLevyTokens(int iChange) {
    m_iModifiedLevyTokens = m_iModifiedLevyTokens.get() + iChange;
}

// Linux XP2 RVA 0x263d320
GameCore::Player::Goody_Hut & Instance::EditGoodyHut() {
    return *m_pkGoodyHut;
}

// Linux XP2 RVA 0x263d8d0
GameCore::Player::StartingValues & Instance::EditStartingValues() {
    return m_kStartingValues;
}

// Linux XP2 RVA 0x263d8e0
GameCore::Player::Eras & Instance::EditEras() {
    return *m_pkEras;
}

// Linux XP2 RVA 0x26b0d20
GameCore::Player::Formations & Instance::EditFormations() {
    return *m_pkFormations;
}

// Linux XP2 RVA 0x26d4550
int Instance::GetUnitModifiedWonderPercent() const {
    return m_iUnitModifiedWonderPercent.get();
}

// Linux XP2 RVA 0x26d4560
int Instance::GetUnitModifiedDistrictPercent() const {
    return m_iUnitModifiedDistrictPercent.get();
}

// Linux XP2 RVA 0x27a30a0
const GameCore::Player::NameManager & Instance::GetNameManager() const {
    return *m_pkNameManager;
}

// Linux XP2 RVA 0x27e3600
const GameCore::Player::CulturalIdentity & Instance::GetCulturalIdentity() const {
    return *m_pkCulturalIdentity;
}

// Linux XP2 RVA 0x27ffd10
const GameCore::Player::Formations & Instance::GetFormations() const {
    return *m_pkFormations;
}

// Linux XP2 RVA 0x285fdb0
GameCore::ProjectTypes Instance::GetMoveCapitalProject() const {
    return m_eMoveCapitalProject.get();
}

// Linux XP2 RVA 0x28607b0
GameCore::DistrictTypes Instance::GetMoveCapitalDistict() const {
    return m_eMoveCapitalDistrict.get();
}

// Linux XP2 RVA 0x2882d20
int Instance::GetNumberOfModifiedCityTiles() const {
    return m_iModifiedTiles.get();
}

// Linux XP2 RVA 0x28e0b60
int Instance::GetPillageDistrictModifiers() const {
    return m_iModifiedPillageDistrict.get();
}

// Linux XP2 RVA 0x28e0b70
int Instance::GetPillageImprovementModifiers() const {
    return m_iModifiedPillageImprovement.get();
}

// Linux XP2 RVA 0x2907230
GameCore::Player::Scoring & Instance::EditScoring() {
    return *m_pkScoring;
}

// Linux XP2 RVA 0x2974bb0
GameCore::Player::NameManager & Instance::EditNameManager() {
    return *m_pkNameManager;
}

// Linux XP2 RVA 0x299e450
GameCore::Player::TurnManager & Instance::EditTurnManager() {
    return *m_pkTurnManager;
}

// Linux XP2 RVA 0x2b30480
bool Instance::IsInitialized() const {
    return m_Initialized;
}

// Linux XP2 RVA 0x2b31f30
bool Instance::HasEncountered(GameCore::UnitTypes eUnit) const {
    return m_abUnitsEncountered.get()[static_cast<size_t>(eUnit)];
}

// Linux XP2 RVA 0x2b31f50
void Instance::SetHasEncountered(GameCore::UnitTypes eUnit, bool bNewValue) {
    m_abUnitsEncountered.edit()[static_cast<size_t>(eUnit)] = bNewValue;
}

// Linux XP2 RVA 0x2b31f80
void Instance::AddSpecialAllowedImprovement(GameCore::ImprovementTypes eImprovement) {
    m_aAllowedImprovements.edit().push_back(eImprovement);
}

// Linux XP2 RVA 0x2b34bb0
GameCore::Player::EventManager & Instance::EditEvents() {
    return *m_pkEventManager;
}

// Linux XP2 RVA 0x2b34bc0
GameCore::Player::Quests & Instance::EditQuests() {
    return *m_pkQuests;
}

// Linux XP2 RVA 0x2b34bd0
GameCore::Player::Improvements & Instance::EditImprovements() {
    return *m_pkImprovements;
}

// Linux XP2 RVA 0x2b502f0
const GameCore::Player::Goody_Hut & Instance::GetGoodyHut() const {
    return *m_pkGoodyHut;
}

// Linux XP2 RVA 0x2b50300
const GameCore::Player::Quests & Instance::GetQuests() const {
    return *m_pkQuests;
}

// Linux XP2 RVA 0x2bc5860
void Instance::SetHasCircumnavigatedWorld(bool bValue) {
    m_bCircumnavigatedWorld = bValue;
}

// Linux XP2 RVA 0x2be2330
bool Instance::HasCombatAdjacency() const {
    return m_bMilitaryCombatAdjacency.get();
}

// Linux XP2 RVA 0x2c49690
bool Instance::GetIgnoreStrategicResourceLevied() const {
    return m_iIgnoreStrategicResourceLevied.get() > 0;
}

// Linux XP2 RVA 0x2d8f8d0
int Instance::GetUnitModifiedProjectPercent() const {
    return m_iUnitModifiedProjectPercent.get();
}

// Linux XP2 RVA 0x24213b0
void Instance::SetModifiedGoody(GameCore::ImprovementTypes eBaseImprovement, GameCore::ImprovementTypes eGoodyHutImprovement) {
    m_goodyHutReplacements.edit()[static_cast<int>(eBaseImprovement)] = eGoodyHutImprovement;
}

// Linux XP2 RVA 0x24213e0
void Instance::RemoveModifiedGoody(GameCore::ImprovementTypes eImprovement) {
    m_goodyHutReplacements.edit()[static_cast<int>(eImprovement)] = ImprovementTypes::NO_IMPROVEMENT;
}

// Linux XP2 RVA 0x263d2f0
GameCore::ImprovementTypes Instance::GetModifiedGoody(GameCore::ImprovementTypes eImprovement) const {
    return m_goodyHutReplacements.get()[static_cast<int>(eImprovement)];
}

// Linux XP2 RVA 0x2b30490
bool Instance::IsValid() const {
    return IsInitialized() && GetCivilizationType() != CivilizationTypes::NO_CIVILIZATION;
}

// Linux XP2 RVA 0x2b304c0
GameCore::CivilizationTypes Instance::GetCivilizationType() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get())).GetCivilizationTypeID();
}

// Linux XP2 RVA 0x2b30ec0
void Instance::InitializeListeners() {
    auto *game = Context::Globals::EditGame();
    EditEvents().InitializeListeners(game);
}

// Linux XP2 RVA 0x2b31290
bool Instance::GetDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict) const {
    const auto &values = m_aDistrictAddNavalUnit.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (values[i] != eDistrict) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b31550
bool Instance::IsAI() const {
    return !Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get())).IsHuman();
}

// Linux XP2 RVA 0x2b31590
bool Instance::IsBarbarian() const {
    return GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_TRIBE;
}

// Linux XP2 RVA 0x2b315a0
GameCore::CivilizationLevelTypes Instance::GetLevel() const {
    return GetConfiguration().GetCivilizationLevelTypeID();
}

// Linux XP2 RVA 0x2b315b0
bool Instance::IsFreeCities() const {
    return GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_FREE_CITIES;
}

// Linux XP2 RVA 0x2b315c0
bool Instance::IsMajor() const {
    return GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV;
}

// Linux XP2 RVA 0x2b31770
GameCore::EraTypes Instance::GetEra() const {
    return GetEras().GetEra();
}

// Linux XP2 RVA 0x2b31a00
GameCore::DiplomaticVisibilityTypes Instance::GetVisibilityForAgenda(GameCore::AgendaTypes agenda) const {
    const auto &agendas = m_aPlayerAgendas.get();
    for (size_t i = 0; i < agendas.size(); ++i) {
        if (agendas.at(i) == agenda) return m_aAgendaVisibilities.get().at(i);
    }
    return DiplomaticVisibilityTypes::NO_VISIBILITY;
}

// Linux XP2 RVA 0x2b31a80
void Instance::UpdateInfluenceMap() {
    m_pkInfluenceMap->UpdateInfluenceMap();
}

// Linux XP2 RVA 0x2b31a90
const char * Instance::GetName() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get())).GetPlayerName();
}

// Linux XP2 RVA 0x2b31ad0
const char * Instance::GetCivilizationAdjective() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get())).GetCivilizationAdjective();
}

// Linux XP2 RVA 0x2b31d70
bool Instance::HasFoundAnyNewContinent() const {
    const auto &revealed = m_abRevealedContinents.get();
    unsigned count = 0;
    for (size_t i = 0; i < revealed.size(); ++i) count += revealed[i];
    return count > 1;
}

// Linux XP2 RVA 0x2b31dd0
bool Instance::HasFoundContinent(GameCore::ContinentTypes eContinentType) const {
    const int index = static_cast<int>(eContinentType);
    return eContinentType != ContinentTypes::NO_CONTINENT &&
           static_cast<unsigned>(index) < m_abRevealedContinents.get().size() && m_abRevealedContinents.get()[index];
}

// Linux XP2 RVA 0x2b31e10
void Instance::SetHasFoundContinent(GameCore::ContinentTypes eContinentType, bool bRevealed) {
    const auto index = static_cast<unsigned>(eContinentType);
    if (eContinentType != ContinentTypes::NO_CONTINENT && index < m_abRevealedContinents.get().size())
        m_abRevealedContinents.edit()[index] = bRevealed;
}

// Linux XP2 RVA 0x2b31e60
bool Instance::GetRevealedFeature(GameCore::FeatureTypes eFeatureType) const {
    const int index = static_cast<int>(eFeatureType);
    return eFeatureType != FeatureTypes::NO_FEATURE &&
           static_cast<unsigned>(index) < m_abRevealedFeatures.get().size() && m_abRevealedFeatures.get()[index];
}

// Linux XP2 RVA 0x2b31ea0
void Instance::SetRevealedFeature(GameCore::FeatureTypes eFeatureType, bool bRevealed) {
    const auto index = static_cast<unsigned>(eFeatureType);
    if (eFeatureType != FeatureTypes::NO_FEATURE && index < m_abRevealedFeatures.get().size())
        m_abRevealedFeatures.edit()[index] = bRevealed;
}

// Linux XP2 RVA 0x2b32080
bool Instance::GetSpecialAllowedImprovement(GameCore::ImprovementTypes eImprovement) const {
    const auto &allowed = m_aAllowedImprovements.get();
    for (auto it = allowed.begin(); it != allowed.end(); ++it) {
        if (*it == eImprovement) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b320e0
void Instance::AddSpecialAllowedProject(GameCore::ProjectTypes eImprovement) {
    ++m_viSpecialAllowedProjects.edit()[static_cast<int>(Types::GetIndex(eImprovement))];
}

// Linux XP2 RVA 0x2b321f0
bool Instance::GetSpecialAllowedProject(GameCore::ProjectTypes eImprovement) const {
    return m_viSpecialAllowedProjects.get()[static_cast<int>(Types::GetIndex(eImprovement))] > 0;
}

// Linux XP2 RVA 0x2b32350
bool Instance::IsChopBanned(GameCore::FeatureTypes eFeature) const {
    for (const auto &entry : m_aChopBehaviors.get()) {
        if (entry.m_eFeatureType == eFeature && entry.m_bBan) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b323a0
int Instance::GetChopExtraYield(GameCore::FeatureTypes eFeature, GameCore::YieldTypes eYield) const {
    for (const auto &entry : m_aChopBehaviors.get()) {
        if (entry.m_eFeatureType == eFeature && entry.m_eYield == eYield) return entry.m_iAmount;
    }
    return 0;
}

// Linux XP2 RVA 0x2b32410
bool Instance::GetAvoidedRandomEvents(GameCore::RandomEventTypes eEvent) const {
    const auto &values = m_aRandomEventsAvoided.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (values[i] != eEvent) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b32470
void Instance::RemoveAvoidedRandomEvents(GameCore::RandomEventTypes eEventRemove) {
    const auto &values = m_aRandomEventsAvoided.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (values[i] != eEventRemove) continue;
        // XP2 removes the last element after finding a match.
        m_aRandomEventsAvoided.edit().pop_back();
        return;
    }
}

// Linux XP2 RVA 0x2b324e0
void Instance::SetAvoidedRandomEvents(GameCore::RandomEventTypes eEvent) {
    if (eEvent != RandomEventTypes::NO_RANDOM_EVENT) m_aRandomEventsAvoided.edit().push_back(eEvent);
}

// Linux XP2 RVA 0x2b32510
void Instance::ChangeRandomEventNoUnitDamage(int iDelta, GameCore::RandomEventTypes eRandomEvent) {
    if (eRandomEvent == RandomEventTypes::NO_RANDOM_EVENT) return;
    const int index = static_cast<int>(Types::GetIndex(eRandomEvent));
    if (static_cast<unsigned>(index) < m_aRandomEventNoUnitDamage.get().size())
        m_aRandomEventNoUnitDamage.edit()[index] += iDelta;
}

// Linux XP2 RVA 0x2b32560
bool Instance::GetRandomEventNoUnitDamage(GameCore::RandomEventTypes eRandomEvent) const {
    if (eRandomEvent == RandomEventTypes::NO_RANDOM_EVENT) return false;
    const int index = static_cast<int>(Types::GetIndex(eRandomEvent));
    return static_cast<unsigned>(index) < m_aRandomEventNoUnitDamage.get().size() &&
           m_aRandomEventNoUnitDamage.get()[index] > 0;
}

// Linux XP2 RVA 0x2b325b0
void Instance::ChangeRandomEventModifiedDamageOpposingPlayer(int iDelta, GameCore::RandomEventTypes eRandomEvent) {
    if (eRandomEvent == RandomEventTypes::NO_RANDOM_EVENT) return;
    const int index = static_cast<int>(Types::GetIndex(eRandomEvent));
    if (static_cast<unsigned>(index) < m_aRandomEventModifiedDamageOpposingPlayer.get().size())
        m_aRandomEventModifiedDamageOpposingPlayer.edit()[index] += iDelta;
}

// Linux XP2 RVA 0x2b32600
int Instance::GetRandomEventModifiedDamageOpposingPlayer(GameCore::RandomEventTypes eRandomEvent) const {
    if (eRandomEvent == RandomEventTypes::NO_RANDOM_EVENT) return 0;
    const int index = static_cast<int>(Types::GetIndex(eRandomEvent));
    return static_cast<unsigned>(index) < m_aRandomEventModifiedDamageOpposingPlayer.get().size()
        ? m_aRandomEventModifiedDamageOpposingPlayer.get()[index] : 0;
}

// Linux XP2 RVA 0x2b32640
void Instance::RemoveFoundForeignContinentCityAddUnitClasses(GameCore::UnitPromotionClassTypes eUnitClass) {
    const auto &values = m_aFoundForeignContinentCityAddUnitClass.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (values[i] != eUnitClass) continue;
        // XP2 removes the last element after finding a match.
        m_aFoundForeignContinentCityAddUnitClass.edit().pop_back();
        return;
    }
}

// Linux XP2 RVA 0x2b326b0
void Instance::RemoveDistrictAddNavalUnits(GameCore::DistrictTypes eDistrict) {
    const auto &values = m_aDistrictAddNavalUnit.get();
    const int count = static_cast<int>(values.size());
    for (int i = 0; i < count; ++i) {
        if (values[i] != eDistrict) continue;
        // XP2 removes the last element after finding a match.
        m_aDistrictAddNavalUnit.edit().pop_back();
        return;
    }
}

// Linux XP2 RVA 0x2b32720
void Instance::AddAdditionalPillaging(GameCore::PlunderTypes ePlunder, GameCore::ImprovementTypes eImprovement, GameCore::DistrictTypes eDistrict, int iAmount) {
    if (ePlunder == PlunderTypes::NO_PLUNDER) return;
    if (eImprovement == ImprovementTypes::NO_IMPROVEMENT && eDistrict == DistrictTypes::NO_DISTRICT) return;
    if (iAmount <= 0) return;
    const AdditionalPillaging extra{ePlunder, eImprovement, eDistrict, iAmount};
    m_aPillageAdditionals.edit().push_back(extra);
}

// Linux XP2 RVA 0x2b32b60
GameCore::AI::Religious & Instance::GetReligiousAI() {
    return Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager().GetReligiousAi(GetID());
}

// Linux XP2 RVA 0x2b32ba0
const GameCore::AI::Religious & Instance::GetReligiousAI() const {
    return Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager().GetReligiousAi(GetID());
}

// Linux XP2 RVA 0x2b32de0
GameEffects::ModifierObjectReference Instance::GetModifierObject() const {
    return m_ModifierObject;
}

// Linux XP2 RVA 0x2b32e10
int Instance::GetFavor() const {
    return Congress::Get(GetID()).GetDiplomaticFavor();
}

// Linux XP2 RVA 0x2b32e50
void Instance::ChangeCO2GenerationReduction(GameCore::ResourceUsageType eUsageType, int iDiscount) {
    const int index = static_cast<int>(eUsageType);
    if (static_cast<unsigned>(index) < static_cast<unsigned>(ResourceUsageType::NUM_RESOURCE_USAGE_TYPES))
        m_aCO2GenerationReductions.edit()[index] += iDiscount;
}

// Linux XP2 RVA 0x2b35270
::Types::Vector<GameCore::UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetFoundForeignContinentCityAddUnitClasses() const {
    return m_aFoundForeignContinentCityAddUnitClass.get();
}

// Linux XP2 RVA 0x2b35290
::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetDistrictAddNavalUnitsArray() const {
    return m_aDistrictAddNavalUnit.get();
}

// Linux XP2 RVA 0x2cd3630
GameCore::Player::PlayerID Instance::GetComponentID() const {
    return ComponentID(m_id.get(), 0, ComponentID::PLAYER);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2003cb0
bool GameCore::Player::Instance::IsAlive() const { return m_bIsAlive.get(); }

// Linux XP2 RVA 0x2021030
bool GameCore::Player::Instance::IsTurnActive() const { return m_bIsTurnActive.get(); }

// Linux XP2 RVA 0x1fcc600
GameCore::HandicapTypes GameCore::Player::Instance::GetHandicap() const { return m_eHandicap.get(); }

// Linux XP2 RVA 0x2b7c690
int GameCore::Player::Instance::GetScoringScenario1() const { return m_iModifiedScoringScenario1.get(); }

// Linux XP2 RVA 0x2b7c6b0
int GameCore::Player::Instance::GetScoringScenario2() const { return m_iModifiedScoringScenario2.get(); }

// Linux XP2 RVA 0x2b7c6d0
int GameCore::Player::Instance::GetScoringScenario3() const { return m_iModifiedScoringScenario3.get(); }

// Linux XP2 RVA 0x263d330
int GameCore::Player::Instance::GetHealingFromDispersal() const { return m_iHealingFromDispersal.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2427bd0
const Scoring & Instance::GetScoring() const {
    return *m_pkScoring;
}

// Linux XP2 RVA 0x2870f70
bool Instance::GetTerrainWorkImpassable(TerrainTypes eTerrain) const {
    return m_aTerrainWorkImpassable.get()[static_cast<int>(eTerrain)] > 0;
}

// Linux XP2 RVA 0x2b31280
ContinentTypes Instance::GetCapitalContinent() const {
    return GetCities().GetHomeContinent();
}

// Linux XP2 RVA 0x2b31530
bool Instance::IsHuman() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(m_id.get())).IsHuman();
}

// Linux XP2 RVA 0x2b31580
PlayerControlTypes Instance::GetControlType() const {
    return IsHuman() ? PlayerControlTypes::HUMAN_CONTROL : PlayerControlTypes::AI_CONTROL;
}

// Linux XP2 RVA 0x2b315d0
bool Instance::IsMinor() const {
    return GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE;
}

// Linux XP2 RVA 0x2b315e0
const Configuration::Player::Instance & Instance::GetConfiguration() const {
    return Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(GetID()));
}

// Linux XP2 RVA 0x2b316e0
bool Instance::IsTurnActiveComplete() const {
    return IsTurnActive() && !Processor::NeedsTurnActivateUpdate(*this);
}

// Linux XP2 RVA 0x2b31760
int Instance::GetScore() const {
    return GetScoring().GetScore();
}

// Linux XP2 RVA 0x2b31af0
TeamTypes Instance::GetTeam() const {
    return GetConfiguration().GetTeam();
}

// Linux XP2 RVA 0x2b31fa0
void Instance::RemoveSpecialAllowedImprovement(ImprovementTypes eImprovement) {
    ::Types::Vector<ImprovementTypes, ::Types::LinearAlloc::Default<1, 0>> kept;
    bool removed = false;
    const auto& allowed = m_aAllowedImprovements.get();
    for (auto it = allowed.begin(); it != allowed.end(); ++it) {
        const auto entry = *it;
        if (!removed && entry == eImprovement) removed = true;
        else kept.push_back(entry);
    }
    m_aAllowedImprovements.edit() = kept;
}

// Linux XP2 RVA 0x2b32860
::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetAdditionalPillagingPlunderTypesImprovement(ImprovementTypes eImprovement) const {
    const auto& entries = m_aPillageAdditionals.get();
    const int count = static_cast<int>(entries.size());
    ::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int i = 0; i < count; ++i) {
        if (entries.at(i).m_eImprovementType == eImprovement) {
            result.push_back(entries.at(i).m_ePlunderType);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2b328f0
::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0> > Instance::GetAdditionalPillagingPlunderTypesDistrict(DistrictTypes eDistrict) const {
    const auto& entries = m_aPillageAdditionals.get();
    const int count = static_cast<int>(entries.size());
    ::Types::Vector<PlunderTypes, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int i = 0; i < count; ++i) {
        if (entries.at(i).m_eDistrictType == eDistrict) {
            result.push_back(entries.at(i).m_ePlunderType);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2b32980
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > Instance::GetAdditionalPillagingAmountImprovement(ImprovementTypes eImprovement, PlunderTypes ePlunderType) const {
    const auto& entries = m_aPillageAdditionals.get();
    const int count = static_cast<int>(entries.size());
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int i = 0; i < count; ++i) {
        if (entries.at(i).m_eImprovementType == eImprovement && entries.at(i).m_ePlunderType == ePlunderType) {
            result.push_back(entries.at(i).m_iAmount);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2b32a30
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > Instance::GetAdditionalPillagingAmountDistrict(DistrictTypes eDistrict, PlunderTypes ePlunderType) const {
    const auto& entries = m_aPillageAdditionals.get();
    const int count = static_cast<int>(entries.size());
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> result;
    for (int i = 0; i < count; ++i) {
        if (entries.at(i).m_eDistrictType == eDistrict && entries.at(i).m_ePlunderType == ePlunderType) {
            result.push_back(entries.at(i).m_iAmount);
        }
    }
    return result;
}

// Linux XP2 RVA 0x2cd60b0
void Instance::ChangeScoringScenario1(int iDelta) {
    m_iModifiedScoringScenario1 = static_cast<int>(
        static_cast<uint>(m_iModifiedScoringScenario1.get()) + iDelta);
}

// Linux XP2 RVA 0x2cd60d0
void Instance::ChangeScoringScenario2(int iDelta) {
    m_iModifiedScoringScenario2 = static_cast<int>(
        static_cast<uint>(m_iModifiedScoringScenario2.get()) + iDelta);
}

// Linux XP2 RVA 0x2cd60f0
void Instance::ChangeScoringScenario3(int iDelta) {
    m_iModifiedScoringScenario3 = static_cast<int>(
        static_cast<uint>(m_iModifiedScoringScenario3.get()) + iDelta);
}

// Linux XP2 RVA 0x2b316a0
bool Instance::IsSimultaneousTurns() const {
    if (!IsHuman()) return false;
    const auto mode = Phase::Processor::GetPhaseTurnMode();
    return mode == TurnModeTypes::TURNMODE_DYNAMIC ? m_bDynamicTurnsSimultaneousMode.get()
                                                : mode == TurnModeTypes::TURNMODE_SIMULTANEOUS;
}

// Linux XP2 RVA 0x2b31700
bool Instance::CanUnreadyTurn() const {
    return !IsTurnActive() && IsSimultaneousTurns() && !Processor::NeedsTurnActivate(*this) &&
           !Game::Processor::IsTurnProcessing();
}

// Linux XP2 RVA 0x2b31740
bool Instance::IsAtWarWith(PlayerTypes ePlayer) const {
    return GetDiplomacy().IsAtWarWith(ePlayer);
}

// Linux XP2 RVA 0x2b30ef0
bool Instance::Reset() {
    SharedClears();
    const auto units = Definitions::GetUnitDefinitions().GetCount();
    m_abUnitsEncountered.edit().clear();
    m_abUnitsEncountered.edit().resize(units, false);
    const auto features = Definitions::GetFeatureDefinitions().GetCount();
    m_abRevealedFeatures.edit().clear();
    m_abRevealedFeatures.edit().resize(features, false);
    const auto continents = Definitions::GetContinentDefinitions().GetCount();
    m_abRevealedContinents.edit().clear();
    m_abRevealedContinents.edit().resize(continents, false);

    EditFormations().Reset();
    EditCities().Reset();
    EditDistricts().Reset();
    EditUnits().Reset();
    PlayerDiploInitParameters params;
    params.m_bIsScratch = IsScratch();
    EditDiplomacy().Reset(params);
    EditCulture().Reset();
    EditReligion().Reset();
    Bonuses::Edit(this).Reset();
    EditEspionage().Reset();
    EditResources().Reset();
    EditStats().Reset();
    EditTechs().Reset();
    EditTreasury().Reset();
    EditEras().Reset();
    EditTurnManager().Reset();
    EditEvents().Reset();
    EditGoodyHut().Reset();
    EditTrade().Reset();
    EditGreatPeoplePoints().Reset();
    EditInfluence().Reset();
    EditQuests().Reset();
    EditWMDs().Reset();
    EditHeroes().Reset();
    EditImprovements().Reset();
    Governors::Edit(this).Reset();
    EditCulturalIdentity().Reset();
    m_pkBehaviorMonitor->Reset();

    m_aAllowedImprovements.edit().clear();
    m_goodyHutReplacements.edit().Reset(ImprovementTypes::NO_IMPROVEMENT);
    m_aRandomEventsAvoided.edit().clear();
    m_aFoundForeignContinentCityAddUnitClass.edit().clear();
    m_aDistrictAddNavalUnit.edit().clear();
    m_viSpecialAllowedProjects.edit().Reset();
    m_aChopBehaviors.edit().clear();
    const auto terrains = Definitions::GetTerrainDefinitions().GetCount();
    m_aTerrainWorkImpassable.edit().clear();
    m_aTerrainWorkImpassable.edit().resize(terrains, 0);
    return true;
}

// Linux XP2 RVA 0x2b31c90
void Instance::ChangeYieldRate(YieldTypes yield, int amount) {
    if (yield == YIELD_CULTURE) EditCulture().ChangeCultureRateChange(FixedPoint(amount));
    else if (yield == YIELD_GOLD) EditTreasury().ChangeGoldRateChange(FixedPoint(amount));
    else if (yield == YIELD_SCIENCE) EditTechs().ChangeScienceRateChange(FixedPoint(amount));
    else if (yield == YIELD_FAITH) EditReligion().ChangeFaithRateChange(FixedPoint(amount));
}

// Linux XP2 RVA 0x2b32110
void Instance::RemoveSpecialAllowedProject(ProjectTypes project) {
    auto& count = m_viSpecialAllowedProjects.edit()[static_cast<int>(Types::GetIndex(project))];
    count = static_cast<int>(static_cast<unsigned>(count) - 1u);
    if (m_viSpecialAllowedProjects.edit()[static_cast<int>(Types::GetIndex(project))]) return;
    for (auto& city : EditCities()) city.EditBuildQueue().RemoveProject(project);
}

// Linux XP2 RVA 0x2b32260
void Instance::RemoveChopFeatureBehavior(FeatureTypes feature, bool ban, YieldTypes yield) {
    auto previous = m_aChopBehaviors.get();
    m_aChopBehaviors.edit().clear();
    for (const auto& entry : previous) {
        if (entry.m_eFeatureType == feature) {
            if (entry.m_bBan != ban && entry.m_eYield != yield)
                m_aChopBehaviors.edit().push_back(entry);
        } else {
            m_aChopBehaviors.edit().push_back(entry);
        }
    }
}

// Linux XP2 RVA 0x2b32770
void Instance::RemoveAdditionalPillaging(PlunderTypes plunder, ImprovementTypes improvement,
                                         DistrictTypes district, int amount) {
    auto previous = m_aPillageAdditionals.get();
    m_aPillageAdditionals.edit().clear();
    bool removeFirst = true;
    for (const auto& entry : previous) {
        if (removeFirst && entry.m_ePlunderType == plunder && entry.m_eImprovementType == improvement &&
            entry.m_eDistrictType == district && entry.m_iAmount == amount) {
            removeFirst = false;
        } else {
            m_aPillageAdditionals.edit().push_back(entry);
        }
    }
}

// Linux XP2 RVA 0x2b32be0
void Instance::InitializePostLoad() {
    EditTargets().InitializePostLoad();
    GetBehaviorTreeManager().InitializePostLoad();
    GetCultureAI().InitializePostLoad();
    GetDiplomaticAI().InitializePostLoad();
    GetEconomicAI().InitializePostLoad();
    GetGrandStrategicAI().InitializePostLoad();
    GetReligiousAI().InitializePostLoad();
    GetResearchAI().InitializePostLoad();
    GetAiControlManager().InitializePostLoad();

    for (auto& unit : EditUnits()) {
        if (!unit.IsDead() && unit.GetLocation().IsValid() && unit.GetSightPlots().size() == 0)
            Unit::Sight::Manager::PolulateSight(&unit, unit.GetLocation());
    }
    for (auto& city : EditCities()) {
        city.EditBuildings().InitializePostLoad();
        city.EditCitizens().InitializePostLoad();
    }
}

// Linux XP2 RVA 0x2b30de0
void Instance::InitializeAgenda(GameCore::AgendaTypes agenda) {
    if (!GameCore::AI::GlobalAi::IsInstanced()) return;
    if (!GameCore::AI::GlobalAi::Get().IsInitialized()) return;

    m_pkCityAIManager->AddPlayerAgenda(agenda);
    m_pkCultureAi->AddPlayerAgenda(agenda);
    m_pkDiplomaticAi->AddPlayerAgenda(agenda);
    m_pkEconomicAI->AddPlayerAgenda(agenda);
    m_pkGrandStrategicAI->AddPlayerAgenda(agenda);
    m_pkHomelandAI->AddPlayerAgenda(agenda);
    m_pkMilitaryAI->AddPlayerAgenda(agenda);
    m_pkResearchAI->AddPlayerAgenda(agenda);
    m_pkTacticalAI->AddPlayerAgenda(agenda);
    m_pkBehaviorMonitor->AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x2b31780
bool Instance::IsAgendaAllowed(GameCore::AgendaTypes agenda) const {
    for (const GameCore::AgendaTypes& currentAgenda : m_aPlayerAgendas.get()) {
        if (currentAgenda == GameCore::AgendaTypes::NO_AGENDUM) continue;
        const GameCore::Definition::Agenda* const& curAgendaDef =
            GameCore::Definitions::GetAgendaDefinitions().At(static_cast<unsigned>(currentAgenda));
        for (const GameCore::Definition::Agenda* const& excludedAgenda : curAgendaDef->GetFirstExclusions()) {
            if (excludedAgenda && excludedAgenda->GetCollectionIndex() == static_cast<unsigned>(agenda)) return false;
        }
        for (const GameCore::Definition::Agenda* const& excludedAgenda : curAgendaDef->GetSecondExclusions()) {
            if (excludedAgenda && excludedAgenda->GetCollectionIndex() == static_cast<unsigned>(agenda)) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2b318a0
bool Instance::AddAgenda(GameCore::AgendaTypes agenda, GameCore::DiplomaticVisibilityTypes visibility) {
    if (!IsAgendaAllowed(agenda)) return false;

    auto currentVisibility = m_aAgendaVisibilities.edit().begin();
    for (GameCore::AgendaTypes& currentAgenda : m_aPlayerAgendas.edit()) {
        if (currentAgenda == agenda) return false;
        if (currentAgenda == GameCore::AgendaTypes::NO_AGENDUM) {
            currentAgenda = agenda;
            *currentVisibility = visibility;
            InitializeAgenda(agenda);
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x7124e66b),
                                             static_cast<int>(GetID()), static_cast<int>(agenda));
            auto& agendaAdded = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerAgendaAdded;
            agendaAdded.Dispatch(this, agenda, visibility);
            return true;
        }
        ++currentVisibility;
    }

    m_aPlayerAgendas.edit().push_back(agenda);
    m_aAgendaVisibilities.edit().push_back(visibility);
    InitializeAgenda(agenda);
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x7124e66b),
                                     static_cast<int>(GetID()), static_cast<int>(agenda));
    auto& agendaAdded = GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerAgendaAdded;
    agendaAdded.Dispatch(this, agenda, visibility);
    return true;
}

} // namespace GameCore::Player
