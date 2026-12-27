#include "GameCore/Game/Climate/ManagerResourceModel.inl"
#include "GameCore/Definition/RandomEventTypeHash.inl"
#include "GameCore/Definition/RandomEventIndex.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Game/Climate/ResourceModel.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "String/BasicT.hpp"
#include "FixedPointT.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/PossibleEvent.inl"
#include "GameCore/Definition/RandomEvent.inl"
#include "GameCore/Definition/RandomEvent_Damage.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnit.inl"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitRetreat_XP1.inl"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Game/Climate/DroughtModel.hpp"
#include "GameCore/Game/Climate/StormModel.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/District/Instance.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/RandomEventEffectOperatorTypes/TypeHash.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.inl"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Feature/IVolcano.hpp"
#include "GameCore/Map/Feature/Volcano.inl"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/StormID.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "Platform/Functions.hpp"
#include "Types/Vector.inl"
#include "fastdelegate/MakeDelegate.inl"

extern template FixedPointT<8>::FixedPointT(int);

// DamageUnit sees the unit lookup body before iterating the retreat definitions.
template const GameCore::Definition::Unit*
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(uint32_t) const;

// Linux XP2 RVA 0x2a0f450
void GameCore::Game::RandomEvents::Uninitialize() {
}

namespace GameCore::Game {

uint RandomEvents::ms_uiComponentIndex = ~0u;
uint RandomEvents::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a0ef80
const GameCore::Game::RandomEvents & RandomEvents::Get() {
    return *static_cast<const RandomEvents*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a0efa0
GameCore::Game::RandomEvents & RandomEvents::Edit() {
    return *static_cast<RandomEvents*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a0efc0
void RandomEvents::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2a125d0
int RandomEvents::DestroyImprovement(int plot) {
    PlayerTypes owner;
    return DestroyImprovement(plot, owner);
}

// Linux XP2 RVA 0x2a125e0
int RandomEvents::PillageDistrict(int plot) {
    PlayerTypes owner;
    return PillageDistrict(plot, owner);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2a0f300
void RandomEvents::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    ::String::Basic header("Game Turn, Realism, Total CO2, CO2 Bldgs, CO2 Projects, CO2 Routes, CO2 Units, "
                           "Deforestation, ClimateChange, Volcanoes (Total), NW Volcanoes, Volcanoes (Active), "
                           "Eruptions, Floodable Rivers, Floods, NaturalWonderEruptions");
    Context::Globals::GetLogging()->SetLogFileName(0x139cb572u, L"Game_RandomEvents.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x139cb572u, true);
    m_xEruptionPercentChance = 0;
    m_xFloodPercentChance = 0;
    m_xStormPercentChance = 0;
    m_xDroughtPercentChance = 0;
    m_xFirePercentChance = 0;
    m_xOneOffPercentChance = 0;
    m_xEruptionClimateIncreasedChance = 0;
    m_xFloodClimateIncreasedChance = 0;
    m_xStormClimateIncreasedChance = 0;
    m_xDroughtClimateIncreasedChance = 0;
    m_xFireClimateIncreasedChance = 0;
    m_xOneOffClimateIncreasedChance = 0;
    m_eRealismOverride = RealismSettingTypes::NO_REALISM_SETTING;
    m_aHistoricalEvents.clear();
}

// Linux XP2 RVA 0x2a0f040
RandomEvents* RandomEvents::CreateComponent() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.cpp",
                190, 0x33, 0) RandomEvents();
}

// Linux XP2 RVA 0x2a0f0b0
RandomEvents::RandomEvents()
    : m_syncArchive(*this, AutoVariableString("Game::RandomEvents"), AutoVariable::GetSyncManager()) {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_RANDOM_EVENTS).GetBits());
}

// Linux XP2 RVA 0x2a0f280
// Linux XP2 RVA 0x2a0f2e0
RandomEvents::~RandomEvents() = default;

// Linux XP2 RVA 0x2a0f460
void RandomEvents::Reset() {
    RandomEvents::Initialize(m_pkParent);
}

// Linux XP2 RVA 0x2a0f570
GameCore::RealismSettingTypes RandomEvents::GetRealism() const {
    if (m_eRealismOverride != GameCore::RealismSettingTypes::NO_REALISM_SETTING)
        return m_eRealismOverride;
    return Context::Globals::GetConfiguration()->GetRealism();
}

// Linux XP2 RVA 0x2a0f720
void RandomEvents::LogPossibleEvents(GameCore::RealismSettingTypes eRealism) {
    auto& kFeatureManager = Map::Feature::Manager::Edit();
    auto& kRiverManager = Map::River::Manager::Edit();
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x139cb572u);
    if (log) {
        ::String::Basic logMessage;
        const int iTotalCO2 = Climate::Manager::Get().GetTotalCO2Footprint();
        const int iCO2Buildings = Climate::Manager::Get().GetResourceModel().GetCO2ByUsageTypeList()[0];
        const int iCO2Projects = Climate::Manager::Get().GetResourceModel().GetCO2ByUsageTypeList()[1];
        const int iCO2Routes = Climate::Manager::Get().GetResourceModel().GetCO2ByUsageTypeList()[2];
        const int iCO2Units = Climate::Manager::Get().GetResourceModel().GetCO2ByUsageTypeList()[3];
        const int iDeforestation = Climate::Manager::Get().GetCO2FootprintModifier();
        const int iClimateChange = Climate::Manager::Get().GetClimateChangeLevel();
        const int iTotalVolcanoes = kFeatureManager.GetNumNormalVolcanoes(false);
        const int iNWVolcanoes = kFeatureManager.GetNumNaturalWonderVolcanoes();
        const int iActiveVolcanoes = kFeatureManager.GetNumActiveVolcanoes();
        const int iEruptions = kFeatureManager.GetNumEruptions();
        const int iFloodableRivers = kRiverManager.GetNumFloodableRivers();
        const int iFloods = kRiverManager.GetNumFloods();
        const int iNaturalWonderEruptions = kFeatureManager.GetNumNaturalWondersEruptions();

        logMessage.Reserve(128);
        logMessage.Format("%d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d",
                          Context::Globals::GetGame()->GetCurrentGameTurn(), static_cast<int>(eRealism),
                          iTotalCO2, iCO2Buildings, iCO2Projects, iCO2Routes, iCO2Units,
                          iDeforestation, iClimateChange, iTotalVolcanoes, iNWVolcanoes,
                          iActiveVolcanoes, iEruptions, iFloodableRivers, iFloods, iNaturalWonderEruptions);
        log->Message(logMessage.c_str());
    }
}

// Linux XP2 RVA 0x2a0f470
void RandomEvents::DoTurn() {
    const auto* kCapabilities = Context::Globals::GetContext()->GetCapabilities();
    if (!kCapabilities->HasCapability(0x72ce2afbu))
        return;

    GameCore::RealismSettingTypes eRealism = GetRealism();
    int iFirstTurnRandomEvents = Context::Globals::GetParameters()->RANDOM_EVENT_START_TURN();
    int iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (iGameTurn < Context::Globals::GetGame()->GetGameStartTurn() + iFirstTurnRandomEvents - 1)
        return;

    GameCore::Game::Climate::Manager::Edit().ContinueEvents();
    ChangeVolcanoStatus(eRealism);
    GameCore::Game::PossibleEvent kChosenEvent;
    CompilePossibleEvents(eRealism);
    LogPossibleEvents(eRealism);
    if (m_aPossibleEvents.size() > 0) {
        kChosenEvent = ChooseEvent();
        if (kChosenEvent.m_eRandomEvent != GameCore::RandomEventTypes::NO_RANDOM_EVENT)
            ApplyEvent(kChosenEvent);
    }
    GameCore::Game::Climate::Manager::Edit().SendNotifications();
}

// Linux XP2 RVA 0x2a0f590
bool RandomEvents::ChangeVolcanoStatus(GameCore::RealismSettingTypes eRealism) {
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    bool bReturnValue = false;
    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    const int iTotalVolcanoes = kFeatureManager.GetNumNormalVolcanoes(false);
    const int iTotalNamedVolcanoes = kFeatureManager.GetNumNormalVolcanoes(true);
    int iGameTurns = GetExpectedGameTurns();
    const bool bEnoughActiveVolcanoes = iTotalNamedVolcanoes > 0 && iGameTurns > 0;
    if (bEnoughActiveVolcanoes) {
        const auto* pRealismSetting = Definitions::GetRealismSettingDefinitions().At(
            static_cast<unsigned int>(eRealism));
        if (pRealismSetting) {
            const int iCurrentPercent = kFeatureManager.GetPercentVolcanoesActive();
            const int iDesiredPercent = pRealismSetting->GetPercentVolcanoesActive();
            int iTurnsBetweenChanges = iGameTurns / (iTotalVolcanoes * 2);
            const int iTotalGameChanges = kFeatureManager.GetNumActiveVolcanoes();

            if (iCurrentPercent < iDesiredPercent) {
                const bool bEnoughActiveVolcanoes = iTotalNamedVolcanoes <= iTotalGameChanges;
                if (!bEnoughActiveVolcanoes) {
                    int iActiveVolcanoShortfall = pRealismSetting->GetPercentVolcanoesActive();
                    iActiveVolcanoShortfall -= kFeatureManager.GetPercentVolcanoesActive();
                    iActiveVolcanoShortfall *= iTotalNamedVolcanoes;
                    if (iActiveVolcanoShortfall >= 200)
                        iTurnsBetweenChanges /= iActiveVolcanoShortfall / 100;
                    const int iDieRoll = Context::Globals::GetGame()->GetRandNum(
                        static_cast<unsigned short>(iTurnsBetweenChanges), "Active Volcano Roll");
                    if (iDieRoll == 0) {
                        kFeatureManager.SetVolcanoActive(true);
                        bReturnValue = true;
                    }
                }
            } else if (iTotalGameChanges > 0) {
                const int iDieRoll = Context::Globals::GetGame()->GetRandNum(
                    static_cast<unsigned short>(iTurnsBetweenChanges), "Active Volcano Roll");
                if (iDieRoll == 0) {
                    kFeatureManager.SetVolcanoInactive(true);
                    bReturnValue = true;
                }
            }
        }
    }
    return bReturnValue;
}

// Linux XP2 RVA 0x2a0f990
GameCore::Game::PossibleEvent RandomEvents::ChooseEvent() {
    GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
    const int chosenEventIndex = m_aWeightedEvents.ChooseByWeight(&fcn, "Random Event Roll");
    return m_aPossibleEvents[static_cast<unsigned int>(chosenEventIndex)];
}

// Linux XP2 RVA 0x2a0fa00
void RandomEvents::ApplyEvent(const GameCore::Game::PossibleEvent& kEventIn) {
    GameCore::Game::PossibleEvent kEvent = kEventIn;
    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    auto& kRiverManager = GameCore::Map::River::Manager::Edit();
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    kEvent.m_eRandomEvent = GameCore::Types::GetIndex(kEvent.m_eRandomEvent);
    kEvent.m_eRiver = GameCore::Types::GetIndex(kEvent.m_eRiver);
    kEvent.m_eVolcano = GameCore::Types::GetIndex(kEvent.m_eVolcano);
    kEvent.m_eNaturalWonderVolcano = GameCore::Types::GetIndex(kEvent.m_eNaturalWonderVolcano);
    const auto* pkEvent = pRandomEvents.Find(static_cast<unsigned int>(kEvent.m_eRandomEvent));
    if (!pkEvent || !IsEventAllowed(*pkEvent))
        return;

    const auto* const pNaturalWonderInfo = pkEvent->GetNaturalWonderReference();
    GameCore::Game::HistoricalEvent kThisTurnEvent;
    kThisTurnEvent.m_eRandomEvent = kEvent.m_eRandomEvent;
    kThisTurnEvent.m_eRiver = kEvent.m_eRiver;
    kThisTurnEvent.m_eVolcano = kEvent.m_eVolcano;
    kThisTurnEvent.m_eNaturalWonderVolcano = kEvent.m_eNaturalWonderVolcano;
    kThisTurnEvent.m_iStartTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    kThisTurnEvent.m_iEndTurn = kThisTurnEvent.m_iStartTurn;
    if (kEvent.m_eSeverity == GameCore::RandomEventSeverityTypes(-2))
        kThisTurnEvent.m_bSpread = true;
    if (kEvent.m_eSeverity == GameCore::RandomEventSeverityTypes(-1) ||
        kEvent.m_eSeverity == GameCore::RandomEventSeverityTypes(-2))
        kEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(pkEvent->GetSeverity());

    using Operator = GameCore::RandomEventEffectOperatorTypes::TypeHash;
    Operator eEffectOperator = static_cast<Operator>(pkEvent->GetEffectOperatorTypeHash());
    if (eEffectOperator == Operator::VOLCANO) {
        kFeatureManager.TriggerEvent(kEvent, kThisTurnEvent);
    } else if (eEffectOperator == Operator::FLOODPLAIN) {
        kRiverManager.TriggerEvent(kEvent, kThisTurnEvent);
    } else if (eEffectOperator == Operator::STORM) {
        GameCore::Game::Climate::Manager::Edit().TriggerEvent(kEvent, kThisTurnEvent);
        kThisTurnEvent.m_iEndTurn = kThisTurnEvent.m_iStartTurn + pkEvent->GetDuration();
    } else if (eEffectOperator == Operator::DROUGHT) {
        GameCore::Game::Climate::Manager::Edit().TriggerEvent(kEvent, kThisTurnEvent);
        kThisTurnEvent.m_iEndTurn = kThisTurnEvent.m_iStartTurn +
            Rules::Economic::Get().AdjustForGameSpeed(pkEvent->GetDuration());
    } else if (eEffectOperator == Operator::FIRE || eEffectOperator == Operator::METEOR_SHOWER ||
               eEffectOperator == Operator::SOLAR_FLARE || eEffectOperator == Operator::COMET_STRIKE ||
               eEffectOperator == Operator::ONE_OFF) {
        GameCore::Game::Climate::Manager::Edit().TriggerEvent(kEvent, kThisTurnEvent);
        kThisTurnEvent.m_iEndTurn = kThisTurnEvent.m_iStartTurn + pkEvent->GetDuration();
    } else if (pNaturalWonderInfo && eEffectOperator == Operator::FEATURE) {
        kFeatureManager.TriggerNaturalWonderEvent(kEvent, kThisTurnEvent);
    } else if (eEffectOperator == Operator::NUCLEAR_ACCIDENT) {
        GameCore::Game::Fallout::Manager::GetInstance().TriggerNuclearAccident(kEvent, kThisTurnEvent);
    } else if (eEffectOperator == Operator::SEA_LEVEL) {
        GameCore::Game::Climate::Manager::Edit().TriggerEvent(kEvent, kThisTurnEvent);
    }

    m_aHistoricalEvents.push_back(kThisTurnEvent);
}

// Linux XP2 RVA 0x2a11f30
int RandomEvents::GetExpectedGameTurns() const {
    int iTotalGameTurns = Context::Globals::GetGame()->GetGameEndTurn()
        - Context::Globals::GetGame()->GetGameStartTurn();
    if (iTotalGameTurns <= 0) {
        const auto* kConfig = Context::Globals::GetConfiguration();
        if (kConfig) {
            const GameCore::GameSpeedTypes gameSpeed = kConfig->GetGameSpeedType();
            const auto& definitions = Definitions::GetGameSpeedDefinitions();
            const auto* definition = definitions.Find(static_cast<unsigned int>(gameSpeed));
            if (definition) {
                const auto& turns = definition->GetGameSpeedTurnCollection();
                iTotalGameTurns = 0;
                for (const auto* turn : turns) {
                    if (turn)
                        iTotalGameTurns += turn->GetTurnsPerIncrement();
                }
                if (iTotalGameTurns > 0)
                    return iTotalGameTurns;
            }
        }
        iTotalGameTurns = 500;
    }
    return iTotalGameTurns;
}

// Linux XP2 RVA 0x2a11fe0
float RandomEvents::GetFrequency(GameCore::RealismSettingTypes eRealism,
                                 GameCore::RandomEventTypes eEvent) const {
    float fRtnValue = 0.0f;
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    const auto& pRealismSettings = Definitions::GetRealismSettingDefinitions();
    const auto* pkEvent = pRandomEvents.At(
        static_cast<unsigned int>(GameCore::Types::GetIndex(eEvent)));
    if (pkEvent) {
        const auto& kFrequencies = pkEvent->GetFrequencyCollection();
        for (const auto* const& frequency : kFrequencies) {
            const auto* pSetting = pRealismSettings.Find(frequency->GetRealismSettingTypeHash());
            if (pSetting && pSetting->GetCollectionIndex() == static_cast<unsigned int>(eRealism)) {
                fRtnValue = frequency->GetOccurrencesPerGame();
                break;
            }
        }
    }
    return fRtnValue;
}

// Linux XP2 RVA 0x2a12090
bool RandomEvents::IsEventAllowed(const GameCore::Definition::RandomEvent& kEvent) {
    const unsigned int eEffectOperator = kEvent.GetEffectOperatorTypeHash();
    bool bReturnValue = true;
    if (eEffectOperator != 0x91b41b84u && eEffectOperator != 0x91ddd92eu &&
        eEffectOperator != 0x312a5e66u && eEffectOperator != 0x7784fe95u)
        return bReturnValue;

    const auto& kCapabilities = GameCore::Game::Capabilities::Manager::Get();
    const GameCore::PlayerTypes eLocalPlayer = GameCore::Game::GetInstance().GetLocalPlayer();
    if (eLocalPlayer != GameCore::PlayerTypes(-1)) {
        const GameCore::AllowanceTypes eAllowance =
            GameCore::Game::Capabilities::Manager::Get().GetAllowance(eLocalPlayer, 0x5fbfd802u);
        const bool bAnyMultiplayer =
            Context::Globals::GetConfiguration()->IsAnyMultiplayer();
        bReturnValue = eAllowance > GameCore::AllowanceTypes::None &&
            eAllowance <= GameCore::AllowanceTypes::View;
        const bool bFullAllowance = eAllowance == GameCore::AllowanceTypes::Full;
        if (!bAnyMultiplayer)
            bReturnValue = bFullAllowance;
    }
    return bReturnValue;
}

// Linux XP2 RVA 0x2a121a0
eastl::vector<GameCore::Game::HistoricalEvent*, eastl::allocator>
RandomEvents::GetEventsForTurn(int iTurn) {
    eastl::vector<GameCore::Game::HistoricalEvent*, eastl::allocator> output;
    for (auto& kEvent : m_aHistoricalEvents) {
        if (kEvent.m_iStartTurn == iTurn)
            output.push_back(&kEvent);
    }
    return output;
}

// Linux XP2 RVA 0x2a12120
GameCore::Game::HistoricalEvent* RandomEvents::GetCurrentTurnEventAtPlot(int kPlotIndex) {
    auto pEvents = GetEventsForTurn(Context::Globals::GetGame()->GetCurrentGameTurn());
    for (auto* pEvent : pEvents) {
        if (pEvent->m_iStartPlot == kPlotIndex)
            return pEvent;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a12240
GameCore::Game::HistoricalEvent* RandomEvents::GetCurrentTurnEvent() {
    auto pEvents = GetEventsForTurn(Context::Globals::GetGame()->GetCurrentGameTurn());
    for (auto* pEvent : pEvents) {
        const auto* pEventDef = Definitions::GetRandomEventDefinitions().Find(
            static_cast<unsigned int>(pEvent->m_eRandomEvent));
        if (pEventDef && !pEventDef->IsUnitTriggered() && !pEvent->m_bSpread)
            return pEvent;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a12d20
void RandomEvents::SetRealism(GameCore::RealismSettingTypes newRealism) {
    const auto* pRealismDef = Definitions::GetRealismSettingDefinitions().Find(
        static_cast<unsigned int>(newRealism));
    if (pRealismDef) {
        m_eRealismOverride = static_cast<GameCore::RealismSettingTypes>(pRealismDef->GetCollectionIndex());
        CompilePossibleEvents(m_eRealismOverride);
    }
}

// Linux XP2 RVA 0x2a12a00
void RandomEvents::GetLocationsForPossibleTriggerableEvents(
    GameCore::PlayerTypes eTriggerPlayer,
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& possibleLocations,
    GameCore::PlayerTypes eTargetPlayer) const {
    if (eTriggerPlayer == GameCore::PlayerTypes(-1))
        return;
    possibleLocations.clear();
    const auto* map = Context::Globals::GetMap();
    for (int i = 0; i < map->GetPlotCount(); ++i) {
        if (!IsPossibleToTriggerEventForTile(eTriggerPlayer, i))
            continue;
        if (eTargetPlayer != GameCore::PlayerTypes(-1)) {
            const auto* pkTile = map->GetPlot(i);
            if (!pkTile || pkTile->GetOwner() != eTargetPlayer)
                continue;
        }
        possibleLocations.push_back(i);
    }
}

// Linux XP2 RVA 0x2a12ac0
bool RandomEvents::IsPossibleToTriggerEventForTile(GameCore::PlayerTypes eTriggerPlayer,
                                                    int iTileLocation) const {
    if (eTriggerPlayer == GameCore::PlayerTypes(-1))
        return false;
    const auto& kPlayer = GameCore::Player::Manager::Get().GetPlayer(eTriggerPlayer);
    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    auto& kRiverManager = GameCore::Map::River::Manager::Edit();
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    (void)kFeatureManager;
    (void)kRiverManager;
    (void)pRandomEvents;
    const auto* pkMap = Context::Globals::GetMap();
    const auto* pkTile = pkMap->GetPlot(iTileLocation);
    if (!pkTile || pkTile->IsImpassable() || !kPlayer.IsValid() ||
        kPlayer.GetVisibility().GetRevealedState(static_cast<unsigned int>(iTileLocation)) ==
            GameCore::RevealedState(0))
        return false;
    if (!kPlayer.GetDiplomacy().IsAtWarWith(pkTile->GetOwner()) &&
        pkTile->GetOwner() != eTriggerPlayer &&
        pkTile->GetOwner() != GameCore::PlayerTypes(-1))
        return false;

    for (const auto& possibleEvent : m_aPossibleTriggerableEvents) {
        auto kPossibleEvent = possibleEvent;
        if (IsPossibleEventOkayForTile(kPossibleEvent, iTileLocation))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a12c00
GameCore::Game::PossibleEventList RandomEvents::GetPossibleTriggerableEventsForTile(
    GameCore::PlayerTypes eTriggerPlayer, int iTileLocation) const {
    GameCore::Game::PossibleEventList kOutputEvents;
    if (eTriggerPlayer == GameCore::PlayerTypes(-1))
        return kOutputEvents;

    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    auto& kRiverManager = GameCore::Map::River::Manager::Edit();
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    (void)kFeatureManager;
    (void)kRiverManager;
    (void)pRandomEvents;
    const auto* pkMap = Context::Globals::GetMap();
    const auto* pkTile = pkMap->GetPlot(iTileLocation);
    if (!pkTile)
        return kOutputEvents;

    if (pkTile->GetOwner() != eTriggerPlayer &&
        pkTile->GetOwner() != GameCore::PlayerTypes(-1)) {
        if (!GameCore::Player::Manager::Get().GetPlayer(eTriggerPlayer)
                 .GetDiplomacy().IsAtWarWith(pkTile->GetOwner()))
            return kOutputEvents;
    }
    for (auto kPossibleEvent : m_aPossibleTriggerableEvents) {
        if (IsPossibleEventOkayForTile(kPossibleEvent, iTileLocation))
            kOutputEvents.push_back(kPossibleEvent);
    }
    return kOutputEvents;
}

// Linux XP2 RVA 0x2a102b0
int RandomEvents::PillageImprovement(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    if (pkPlot->IsOwned() &&
        pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city) {
            auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
            if (!pkGovernor || !pkGovernor->IsEstablished() ||
                !pkGovernor->GetPreventStructuralDamage()) {
                auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
                kBuilder.SetImprovementPillaged(pkPlot, true, GameCore::PlayerTypes(-1));
                iAffectedPlayer = pkPlot->GetOwner();
                return 1;
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a125c0
int RandomEvents::PillageImprovement(int plot) {
    PlayerTypes owner;
    return PillageImprovement(plot, owner);
}

// Linux XP2 RVA 0x2a0fcb0
void RandomEvents::DealEventDamage(uint eRandomEvent_Damage_Index, int iPlotIndex,
                                   GameCore::Game::PlayerRandomDamageArray& vPlayerDamages) {
    const auto* pDamageDefinition =
        Definitions::GetRandomEvent_DamageDefinitions().At(eRandomEvent_Damage_Index);
    if (!pDamageDefinition)
        return;

    GameCore::PlayerTypes eDamagePlayer = GameCore::PlayerTypes(-1);
    if (pDamageDefinition->GetDamageTypeHash() == 0x8400a083u) {
        const int iDamaged = PillageImprovement(iPlotIndex, eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][0] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x33c793b8u) {
        const int iDamaged = DestroyImprovement(iPlotIndex, eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][1] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x02593f1fu) {
        const int iDamaged = PillageSpecifiedImprovement(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][2] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xb8eaa363u) {
        const int iDamaged = DestroySpecifiedBuilding(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][18] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x94d0056fu) {
        const int iDamaged = PillageSpecifiedDistrict(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][17] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xfdf34e62u) {
        const int iDamaged = DamageSpecifiedUnit(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer,
            pDamageDefinition->GetMinHP(), pDamageDefinition->GetMaxHP());
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][16] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xcaf81548u) {
        const int iDamaged = DestroySpecifiedImprovement(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][3] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x940c14e1u) {
        const int iDamaged = PillageBuilding(iPlotIndex, eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][4] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x17548057u) {
        const int iDamaged = PillageDistrict(iPlotIndex, eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][5] += iDamaged;
        vPlayerDamages.m_DistrictsPillaged.emplace_back(iPlotIndex);
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x24424839u) {
        const int iDamaged = DestroyCity(iPlotIndex, eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][14] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x5c2e7a7du) {
        const int iDamaged = LosePopulation(iPlotIndex, eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][6] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xb1e8a5d9u) {
        const int iDamaged = KillCivilian(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][7] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xe8571d69u) {
        const int iDamaged = DamageUnit(iPlotIndex, GameCore::DomainTypes(2),
            pDamageDefinition->GetMinHP(), pDamageDefinition->GetMaxHP(),
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventReference()->GetCollectionIndex()),
            eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][8] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x5e6ed6b7u) {
        const int iDamaged = DamageUnit(iPlotIndex, GameCore::DomainTypes(0),
            pDamageDefinition->GetMinHP(), pDamageDefinition->GetMaxHP(),
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventReference()->GetCollectionIndex()),
            eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][9] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xef4e980bu) {
        const int iFalloutTurnDuration = pDamageDefinition->GetFalloutDuration();
        if (iFalloutTurnDuration > 0)
            GameCore::Game::Fallout::Manager::GetInstance().AddFallout(iPlotIndex, iFalloutTurnDuration);
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xd1597c97u) {
        const int iDamaged = DamageGarrison(iPlotIndex, pDamageDefinition->GetMinHP(),
            pDamageDefinition->GetMaxHP(),
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][11] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0xff852d6cu) {
        const int iDamaged = DamageOuterDefenses(iPlotIndex, pDamageDefinition->GetMinHP(),
            pDamageDefinition->GetMaxHP(),
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][12] += iDamaged;
        return;
    }
    if (pDamageDefinition->GetDamageTypeHash() == 0x73b29801u) {
        const int iDamaged = SpreadEvent(iPlotIndex,
            GameCore::RandomEventTypes(pDamageDefinition->GetRandomEventTypeHash()), eDamagePlayer);
        if (static_cast<unsigned long long>(eDamagePlayer) <= 63ul)
            vPlayerDamages.vValues[static_cast<unsigned long long>(eDamagePlayer)][15] += iDamaged;
    }
}

// Linux XP2 RVA 0x2a103a0
int RandomEvents::DestroyImprovement(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    int iReturnValue = 0;
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    if (pkPlot->IsOwned() && pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city) {
            auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
            if (!pkGovernor || !pkGovernor->IsEstablished() || !pkGovernor->GetPreventStructuralDamage()) {
                const auto& kImprovementInfo = Definitions::GetImprovementDefinitions();
                const auto& kImprovementXP2Info = Definitions::GetImprovement_XP2Definitions();
                const auto* pkInfo = kImprovementInfo.Find(static_cast<unsigned int>(pkPlot->GetImprovementType()));
                if (pkInfo) {
                    const auto* pkXP2Info = kImprovementXP2Info.Find(pkInfo->GetImprovementTypeHash());
                    if (pkXP2Info && pkXP2Info->IsDisasterResistant())
                        iReturnValue = PillageImprovement(iPlotIndex);
                    else {
                        auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
                        kBuilder.SetImprovementType(pkPlot, GameCore::ImprovementTypes(-1), GameCore::PlayerTypes(-1),
                            GameCore::DirectionTypes(-1), false);
                        iAffectedPlayer = pkPlot->GetOwner();
                        iReturnValue = 1;
                    }
                }
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a10500
int RandomEvents::PillageSpecifiedImprovement(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                                               GameCore::PlayerTypes& iAffectedPlayer) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    const auto eImprovement = pkPlot->GetImprovementType();
    if (pkPlot->IsOwned() && eImprovement != GameCore::ImprovementTypes(-1)) {
        auto& kClimateManager = GameCore::Game::Climate::Manager::Edit();
        if (!kClimateManager.GetDroughtModel().IsDroughtRelatedImprovement(eEvent, eImprovement))
            return 0;
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (!city)
            return 0;
        auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
        const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
        const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
        if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
            return 0;
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(
            pkPlot, true, GameCore::PlayerTypes(-1));
        iAffectedPlayer = pkPlot->GetOwner();
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2a10e40
int RandomEvents::DestroySpecifiedImprovement(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                                               GameCore::PlayerTypes& iAffectedPlayer) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    const auto eImprovement = pkPlot->GetImprovementType();
    if (pkPlot->IsOwned() && eImprovement != GameCore::ImprovementTypes(-1)) {
        auto& kClimateManager = GameCore::Game::Climate::Manager::Edit();
        if (!kClimateManager.GetDroughtModel().IsDroughtRelatedImprovement(eEvent, eImprovement))
            return 0;
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (!city)
            return 0;
        auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
        const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
        const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
        if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
            return 0;
        auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
        kBuilder.SetImprovementType(pkPlot, GameCore::ImprovementTypes(-1), GameCore::PlayerTypes(-1),
            GameCore::DirectionTypes(-1), false);
        iAffectedPlayer = pkPlot->GetOwner();
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2a10f70
int RandomEvents::PillageBuilding(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (!pkPlot->IsOwned()) return 0;
    if (pkPlot->GetDistrictType() == GameCore::DistrictTypes(-1) || pkPlot->IsCity()) return 0;
    auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (!city) return 0;
    auto* pkDistrict = GameCore::City::CManager::EditDistrictAt(pkPlot->GetLocation());
    if (!pkDistrict) return 0;
    const auto eBuildingToPillage = pkDistrict->GetFirstPillagableBuilding();
    if (eBuildingToPillage == GameCore::BuildingTypes(-1)) return 0;

    const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
    // XP2 checks governor protection separately for buildings with and without an XP2 row.
    const auto* buildingDefXp2 = Definitions::GetBuilding_XP2Definitions().Find(
        buildingDefinitions.Find(static_cast<unsigned int>(eBuildingToPillage))->GetBuildingTypeHash());
    if (buildingDefXp2) {
        if (buildingDefXp2->IsPillage()) {
            auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
            const auto* pkGovernor = GameCore::Player::Governors::Get(kPlayer).GetAssignedGovernor(city);
            if (!pkGovernor || !pkGovernor->IsEstablished() || !pkGovernor->GetPreventStructuralDamage()) {
                city->EditBuildings().SetPillaged(eBuildingToPillage, true, false, GameCore::PlayerTypes(-1));
                iAffectedPlayer = city->GetOwner();
                return 1;
            }
        }
    } else {
        auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
        const auto* pkGovernor = GameCore::Player::Governors::Get(kPlayer).GetAssignedGovernor(city);
        if (!pkGovernor || !pkGovernor->IsEstablished() || !pkGovernor->GetPreventStructuralDamage()) {
            city->EditBuildings().SetPillaged(eBuildingToPillage, true, false, GameCore::PlayerTypes(-1));
            iAffectedPlayer = city->GetOwner();
            return 1;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a110f0
int RandomEvents::PillageDistrict(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    int iReturnValue = 0;
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pkPlot->IsOwned() && pkPlot->GetDistrictType() != GameCore::DistrictTypes(-1) && !pkPlot->IsCity()) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city) {
            if (city->GetBuildings().GetWonderAtLocation(
                    Context::Globals::GetMap()->GetPlotIndex(pkPlot->GetLocation())) == GameCore::BuildingTypes(-1)) {
                auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
                const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
                const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
                if (!pkGovernor || !pkGovernor->IsEstablished() || !pkGovernor->GetPreventStructuralDamage()) {
                    auto& kDistricts = city->EditDistricts();
                    auto* pkDistrict = kDistricts.EditDistrictAt(pkPlot->GetLocation());
                    if (pkDistrict && pkDistrict->IsComplete() && pkDistrict->GetTypeHash() != 0x62f1b509u) {
                        for (auto* const& building : Definitions::GetBuildingDefinitions()) {
                            const GameCore::BuildingTypes eBuilding =
                                static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex());
                            if (city->GetBuildings().HasBuilding(eBuilding) &&
                                city->GetBuildings().GetBuildingLocation(eBuilding) == iPlotIndex) {
                                [[maybe_unused]] const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
                                const auto* buildingDefXp2 = Definitions::GetBuilding_XP2Definitions().Find(
                                    building->GetBuildingTypeHash());
                                if (!buildingDefXp2 || buildingDefXp2->IsPillage())
                                    city->EditBuildings().SetPillaged(eBuilding, true, false, GameCore::PlayerTypes(-1));
                            }
                        }
                        city->EditDistricts().SetPillaged(pkDistrict, true, GameCore::PlayerTypes(-1),
                            GameCore::CityTransferTypes(-1));
                        iAffectedPlayer = city->GetOwner();
                        iReturnValue = 1;
                    }
                }
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a107f0
int RandomEvents::PillageSpecifiedDistrict(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                                            GameCore::PlayerTypes& iAffectedPlayer) {
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    auto eDistrict = pkPlot->GetDistrictType();
    const auto* pkEventDef = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned int>(eEvent));
    const auto* pkDistrictDef = Definitions::GetDistrictDefinitions().Find(static_cast<unsigned int>(eDistrict));
    if (!pkEventDef || !pkDistrictDef)
        return 0;

    for (const auto* pDistrictPillageDef : Definitions::GetRandomEvent_PillagedDistrictDefinitions()) {
        if (pDistrictPillageDef->GetRandomEventTypeHash() != pkEventDef->GetTypeHash() ||
            pkDistrictDef->GetTypeHash() != pDistrictPillageDef->GetDistrictTypeHash())
            continue;
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (!city)
            continue;
        if (city->GetBuildings().GetWonderAtLocation(Context::Globals::GetMap()->GetPlotIndex(
                pkPlot->GetLocation())) != GameCore::BuildingTypes(-1))
            continue;
        auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
        const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
        const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
        if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
            continue;
        auto& kDistricts = city->EditDistricts();
        auto* pkDistrict = kDistricts.EditDistrictAt(pkPlot->GetLocation());
        if (!pkDistrict || !pkDistrict->IsComplete() || pkDistrict->GetTypeHash() == 0x62f1b509u)
            continue;
        const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
        for (auto* const& building : buildingDefinitions) {
            const GameCore::BuildingTypes eBuilding =
                static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex());
            if (city->GetBuildings().HasBuilding(eBuilding) &&
                city->GetBuildings().GetBuildingLocation(eBuilding) == iPlotIndex)
                city->EditBuildings().SetPillaged(eBuilding, true, false, GameCore::PlayerTypes(-1));
        }
        city->EditDistricts().SetPillaged(pkDistrict, true, GameCore::PlayerTypes(-1),
            GameCore::CityTransferTypes(-1));
        iAffectedPlayer = city->GetOwner();
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2a10620
int RandomEvents::DestroySpecifiedBuilding(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                                            GameCore::PlayerTypes& iAffectedPlayer) {
    int iReturnValue = 0;
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    if (pkPlot->IsOwned() && pkPlot->IsCity()) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city) {
            auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
            if (!pkGovernor || !pkGovernor->IsEstablished() || !pkGovernor->GetPreventStructuralDamage()) {
                const auto* pkEventDef = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned int>(eEvent));
                if (pkEventDef) {
                    const auto& kPillagedBuildings = Definitions::GetRandomEvent_PillagedBuildingDefinitions();
                    for (const auto* pDamageDef : kPillagedBuildings) {
                        const auto* pkBuildingDef = Definitions::GetBuildingDefinitions().Find(
                            pDamageDef->GetBuildingTypeHash());
                        if (pkBuildingDef && pDamageDef->GetRandomEventTypeHash() == pkEventDef->GetTypeHash()) {
                            if (city->EditBuildings().HasBuilding(static_cast<GameCore::BuildingTypes>(
                                    pkBuildingDef->GetCollectionIndex())))
                                city->EditBuildings().RemoveBuilding(static_cast<GameCore::BuildingTypes>(
                                    pkBuildingDef->GetCollectionIndex()));
                        }
                    }
                    iAffectedPlayer = city->GetOwner();
                    iReturnValue = 1;
                }
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a11380
int RandomEvents::DestroyCity(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    int iReturnValue = 0;
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pkPlot->IsOwned()) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city->GetPlot()->GetIndex() == iPlotIndex) {
            iAffectedPlayer = city->GetOwner();
            Context::Globals::GetGame()->GetSignals().OnCityRazed.Dispatch(city->GetOwner(), city);
            GameCore::City::Manager::DestroyCityAndMoveCapital(city, false);
            iReturnValue = 1;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a11440
int RandomEvents::LosePopulation(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    int iReturnValue = 0;
    const auto* pkPlot = Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pkPlot->IsOwned()) {
        auto* city = GameCore::City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (city && city->GetPopulation() >= 2) {
            city->ChangePopulation(-1);
            iAffectedPlayer = city->GetOwner();
            iReturnValue = 1;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a114d0
int RandomEvents::KillCivilian(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                               GameCore::PlayerTypes& iAffectedPlayer) {
    const auto* pkMap = Context::Globals::GetMap();
    const auto& kPlotUnits = pkMap->GetUnits().GetUnits(pkMap->GetPlot(iPlotIndex)->GetLocation(), 0u);
    ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0>> aUnitsToKill;
    aUnitsToKill.reserve(kPlotUnits.size());
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        const auto& kUnitID = *itr;
        auto* pkUnit = GameCore::Unit::CManager::EditUnit(kUnitID);
        if (!pkUnit || pkUnit->IsDelayedDeath() || pkUnit->GetFormationClass() != GameCore::FormationClassTypes(2) ||
            pkUnit->GetDefinition()->IsCanRetreatWhenCaptured())
            continue;
        const auto& kEvents = Definitions::GetRandomEventDefinitions();
        const auto* pkEventDef = kEvents.Find(static_cast<unsigned int>(eEvent));
        if (!pkEventDef)
            continue;
        const auto eEventIndex = static_cast<GameCore::RandomEventTypes>(pkEventDef->GetCollectionIndex());
        auto& kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (kPlayer.GetRandomEventNoUnitDamage(eEventIndex))
            continue;
        aUnitsToKill.push_back(kUnitID);
        iAffectedPlayer = pkUnit->GetOwner();
    }
    for (const auto& kUnitID : aUnitsToKill)
        GameCore::Unit::Manager::Edit().Kill(GameCore::Unit::CManager::EditUnit(kUnitID), true,
            GameCore::PlayerTypes(-1));
    return static_cast<int>(aUnitsToKill.size());
}

// Linux XP2 RVA 0x2a10af0
int RandomEvents::DamageSpecifiedUnit(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                                      GameCore::PlayerTypes& iAffectedPlayer, int iMin, int iMax) {
    int iNumKilled = 0;
    const auto* pkMap = Context::Globals::GetMap();
    const auto* pkEventDef = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned int>(eEvent));
    if (!pkEventDef)
        return iNumKilled;
    const auto kPlotUnits = pkMap->GetUnits().GetUnits(pkMap->GetPlot(iPlotIndex)->GetLocation(), 0u);
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        auto* pkLoopUnit = GameCore::Unit::CManager::EditUnit(*itr);
        if (!pkLoopUnit || pkLoopUnit->IsDelayedDeath())
            continue;
        for (const auto* pDamageDef : Definitions::GetRandomEvent_DamagedUnitDefinitions()) {
            const auto* pUnitDef = Definitions::GetUnitDefinitions().Find(pDamageDef->GetUnitTypeHash());
            if (!pUnitDef || pDamageDef->GetRandomEventTypeHash() != pkEventDef->GetTypeHash() ||
                pkLoopUnit->GetType() != static_cast<GameCore::UnitTypes>(pUnitDef->GetCollectionIndex()))
                continue;
            GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
            int iDieRoll = Context::Globals::GetGame()->GetRandNum(
                static_cast<unsigned short>(iMax - iMin), "Random Event Unit Damage Roll");
            int iDamage = iMin + iDieRoll;
            if (pkLoopUnit->GetOwner() != GameCore::PlayerTypes(-1)) {
                auto& kUnitPlayer = Context::Globals::GetPlayer(pkLoopUnit->GetOwner());
                if (pkMap->GetPlot(iPlotIndex)->GetOwner() != GameCore::PlayerTypes(-1)) {
                    auto& kPlotPlayer = Context::Globals::GetPlayer(
                        pkMap->GetPlot(iPlotIndex)->GetOwner());
                    if (kUnitPlayer.GetDiplomacy().IsAtWarWith(kPlotPlayer.GetID())) {
                        int iModified = kPlotPlayer.GetRandomEventModifiedDamageOpposingPlayer(eEvent);
                        iDamage = iDamage * (100 + iModified) / 100;
                    }
                }
                if (kUnitPlayer.GetRandomEventNoUnitDamage(eEvent))
                    iDamage = 0;
                iAffectedPlayer = pkLoopUnit->GetOwner();
            }
            GameCore::Unit::Manager::Edit().ChangeDamage(pkLoopUnit, iDamage, GameCore::PlayerTypes(-1));
            if (pkLoopUnit->IsDead())
                ++iNumKilled;
        }
    }
    return iNumKilled;
}

// Linux XP2 RVA 0x2a116e0
int RandomEvents::DamageUnit(int iPlotIndex, GameCore::DomainTypes eDomain, int iMin, int iMax,
                             GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes& iAffectedPlayer) {
    int iNumKilled = 0;
    const auto* pkMap = Context::Globals::GetMap();
    const auto kPlotUnits = pkMap->GetUnits().GetUnits(pkMap->GetPlot(iPlotIndex)->GetLocation(), 0u);
    for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr) {
        auto* pkLoopUnit = GameCore::Unit::CManager::EditUnit(*itr);
        if (!pkLoopUnit || pkLoopUnit->IsDelayedDeath() ||
            pkLoopUnit->GetFormationClass() == GameCore::FormationClassTypes(2) || pkLoopUnit->GetDomain() != eDomain)
            continue;
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
        int iDieRoll = Context::Globals::GetGame()->GetRandNum(
            static_cast<unsigned short>(iMax - iMin), "Random Event Unit Damage Roll");
        int iDamage = iMin + iDieRoll;
        if (pkLoopUnit->GetOwner() != GameCore::PlayerTypes(-1)) {
            auto& kUnitPlayer = Context::Globals::GetPlayer(pkLoopUnit->GetOwner());
            if (pkMap->GetPlot(iPlotIndex)->GetOwner() != GameCore::PlayerTypes(-1)) {
                auto& kPlotPlayer = Context::Globals::GetPlayer(
                    pkMap->GetPlot(iPlotIndex)->GetOwner());
                if (kUnitPlayer.GetDiplomacy().IsAtWarWith(kPlotPlayer.GetID())) {
                    int iModified = kPlotPlayer.GetRandomEventModifiedDamageOpposingPlayer(eEvent);
                    iDamage = iDamage * (100 + iModified) / 100;
                }
            }
            if (kUnitPlayer.GetRandomEventNoUnitDamage(eEvent))
                iDamage = 0;
            if (pkLoopUnit->GetDisasterCharges() > 0)
                iDamage = 0;
            const auto& unitRetreatDefinitions = Definitions::GetUnitRetreat_XP1Definitions();
            const auto& unitDefs = Definitions::GetUnitDefinitions();
            const auto* pUnitDef = unitDefs.At(static_cast<unsigned int>(pkLoopUnit->GetType()));
            if (pUnitDef) {
                for (const auto* pRetreatDef : unitRetreatDefinitions) {
                    if (pRetreatDef->GetUnitTypeHash() == pUnitDef->GetTypeHash()) {
                        iDamage = 0;
                        break;
                    }
                }
            }
            iAffectedPlayer = pkLoopUnit->GetOwner();
        }
        GameCore::Unit::Manager::Edit().ChangeDamage(pkLoopUnit, iDamage, GameCore::PlayerTypes(-1));
        if (pkLoopUnit->IsDead()) {
            ++iNumKilled;
        } else {
            GameCore::Unit::Operations::Manager::Edit().Clear(pkLoopUnit);
            GameCore::Unit::Operations::Manager::Edit().SetActivityType(
                pkLoopUnit, GameCore::UnitActivityTypes::ACTIVITY_AWAKE);
        }
    }
    return iNumKilled;
}

// Linux XP2 RVA 0x2a11a50
int RandomEvents::DamageGarrison(int iPlotIndex, int iMin, int iMax, GameCore::RandomEventTypes,
                                 GameCore::PlayerTypes&) {
    const auto* pkMap = Context::Globals::GetMap();
    if (pkMap->GetPlot(iPlotIndex)->IsDistrict()) {
        auto* pkCity = GameCore::City::CManager::EditCity(
            pkMap->GetPlot(iPlotIndex)->GetCityAttributes().GetOwningCity());
        if (pkCity) {
            auto& kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(pkCity);
            if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
                return 0;
            auto* pkDistrict = pkCity->EditDistricts().EditDistrictAt(iPlotIndex);
            if (pkDistrict && pkDistrict->IsComplete() &&
                pkDistrict->GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0) {
                GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                    Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                const int iDieRoll = Context::Globals::GetGame()->GetRandNum(
                    static_cast<unsigned short>(iMax - iMin), "Random Event Unit Damage Roll");
                const int iDamage = iMin + iDieRoll;
                pkDistrict->ChangeDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON, iDamage,
                    GameCore::PlayerTypes(-1));
                return 1;
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a11bb0
int RandomEvents::DamageOuterDefenses(int iPlotIndex, int iMin, int iMax, GameCore::RandomEventTypes,
                                      GameCore::PlayerTypes&) {
    const auto* pkMap = Context::Globals::GetMap();
    if (pkMap->GetPlot(iPlotIndex)->IsDistrict()) {
        auto* pkCity = GameCore::City::CManager::EditCity(
            pkMap->GetPlot(iPlotIndex)->GetCityAttributes().GetOwningCity());
        if (pkCity) {
            auto& kPlayer = Context::Globals::GetPlayer(pkCity->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(pkCity);
            if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
                return 0;
            auto* pkDistrict = pkCity->EditDistricts().EditDistrictAt(iPlotIndex);
            const auto eDefenseType = GameCore::DefenseTypes::DISTRICT_DEFENSE_OUTER;
            if (pkDistrict && pkDistrict->IsComplete() && pkDistrict->GetMaxDamage(eDefenseType) > 0 &&
                pkDistrict->GetMaxDamage(eDefenseType) > pkDistrict->GetDamage(eDefenseType)) {
                GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
                    Context::Globals::GetGame(), &GameCore::Game::Instance::GetRandNum);
                const int iDieRoll = Context::Globals::GetGame()->GetRandNum(
                    static_cast<unsigned short>(iMax - iMin), "Random Event Unit Damage Roll");
                const int iDamage = iMin + iDieRoll;
                pkDistrict->ChangeDamage(eDefenseType, iDamage, GameCore::PlayerTypes(-1));
                return 1;
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a11d30
int RandomEvents::SpreadEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent,
                              GameCore::PlayerTypes&) {
    const auto* pkMap = Context::Globals::GetMap();
    const auto* pEventDef = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned int>(eEvent));
    if (eEvent == GameCore::RandomEventTypes(0))
        return 0;

    GameCore::Game::PossibleEventList kPossibleEvents;
    const auto* pkStartPlot = pkMap->GetPlot(iPlotIndex);
    const auto processAffectedPlotsInternalFcn = [this, &kPossibleEvents, eEvent](
        const GameCore::Map::Plot::Instance* pkPlot) {
        GameCore::Game::PossibleEvent kEvent;
        kEvent.m_eRandomEvent = eEvent;
        kEvent.m_eRiver = GameCore::NamedRiverTypes(-1);
        kEvent.m_eVolcano = GameCore::NamedVolcanoTypes(-1);
        kEvent.m_eNaturalWonderVolcano = GameCore::FeatureTypes(-1);
        kEvent.m_iLocationPlotIndex = -1;
        kEvent.m_eSeverity = GameCore::RandomEventSeverityTypes(-2);
        if (IsPossibleEventOkayForTile(kEvent, pkPlot->GetIndex())) {
            kEvent.m_iLocationPlotIndex = pkPlot->GetIndex();
            kPossibleEvents.push_back(kEvent);
        }
    };
    (void)pEventDef;
    pkMap->IterateRing(pkStartPlot, 1, processAffectedPlotsInternalFcn);

    for (auto kEvent : kPossibleEvents) {
        const auto* pkPlot = Context::Globals::GetMap()->GetPlot(kEvent.m_iLocationPlotIndex);
        if (pkPlot) {
            const auto kCityID = pkPlot->GetCityAttributes().GetOwningCity();
            const auto* city = GameCore::City::CManager::GetCity(kCityID);
            if (city) {
                auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
                const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
                const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
                if (pkGovernor && pkGovernor->IsEstablished() && pkGovernor->GetPreventStructuralDamage())
                    continue;
            }
            if (IsPossibleEventOkayForTile(kEvent, kEvent.m_iLocationPlotIndex))
                ApplyEvent(kEvent);
        }
    }
    return static_cast<int>(kPossibleEvents.size());
}

// Linux XP2 RVA 0x2a0e190
void RandomEvents::CompilePossibleEvents(GameCore::RealismSettingTypes eRealism) {
    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    auto& kRiverManager = GameCore::Map::River::Manager::Edit();
    m_xEruptionPercentChance = 0;
    m_xFloodPercentChance = 0;
    m_xStormPercentChance = 0;
    m_xDroughtPercentChance = 0;
    m_xFirePercentChance = 0;
    m_xOneOffPercentChance = 0;
    m_xEruptionClimateIncreasedChance = 0;
    m_xFloodClimateIncreasedChance = 0;
    m_xStormClimateIncreasedChance = 0;
    m_xDroughtClimateIncreasedChance = 0;
    m_xFireClimateIncreasedChance = 0;
    m_xOneOffClimateIncreasedChance = 0;
    m_aPossibleTriggerableEvents.clear();
    m_aPossibleEvents.clear();
    GameCore::Utilities::WeightedVector<int, 1> aWeightedEvents_scratch;
    m_aWeightedEvents.clear();
    const int iGameTurns = GetExpectedGameTurns();
    int iTotalWeight = iGameTurns * 10;
    int iNukeChance = 0;
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    for (auto* const& kEvent : pRandomEvents) {
        float fOccurrences = GetFrequency(eRealism,
            static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()));
        const auto* const pNaturalWonderInfo = kEvent->GetNaturalWonderReference();
        int iClimateIncreasedWeight = 0;
        if (fOccurrences <= 0.0f) continue;
        if (!IsEventAllowed(*kEvent))
            continue;
        GameCore::RandomEventEffectOperatorTypes::TypeHash eEffectOperator =
            static_cast<GameCore::RandomEventEffectOperatorTypes::TypeHash>(
                kEvent->GetEffectOperatorTypeHash());
        if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::VOLCANO) {
            int iWeightAllocated;
            if (!kEvent->IsUnitTriggered()) {
                iWeightAllocated = kFeatureManager.PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xEruptionPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xEruptionClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                kFeatureManager.PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FLOODPLAIN) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = kRiverManager.PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xFloodPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xFloodClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                kRiverManager.PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::STORM) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xStormPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xStormClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::DROUGHT) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xDroughtPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xDroughtClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::ONE_OFF ||
                   eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::METEOR_SHOWER ||
                   eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::SOLAR_FLARE ||
                   eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::COMET_STRIKE) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xOneOffPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xOneOffClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FIRE) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents, iClimateIncreasedWeight);
                m_xFirePercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xFireClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                GameCore::Game::Climate::Manager::Get().PopulatePossibleEvents(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch, iClimateIncreasedWeight);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::NUCLEAR_ACCIDENT) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = GameCore::Game::Fallout::Manager::GetInstance().PopulatePossibleNuclearAccidents(
                    eRealism, static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()),
                    &m_aPossibleEvents, &m_aWeightedEvents);
                iNukeChance += iWeightAllocated;
            } else {
                GameCore::Game::Fallout::Manager::GetInstance().PopulatePossibleNuclearAccidents(
                    eRealism, static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()),
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch);
            }
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::SEA_LEVEL) {
            continue;
        } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FEATURE && pNaturalWonderInfo) {
            if (!kEvent->IsUnitTriggered()) {
                int iWeightAllocated = kFeatureManager.PopulatePossibleEventsNaturalWonders(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleEvents, &m_aWeightedEvents,
                    static_cast<GameCore::FeatureTypes>(pNaturalWonderInfo->GetCollectionIndex()),
                    iClimateIncreasedWeight);
                m_xEruptionPercentChance += GameCore::FixedPoint(iWeightAllocated);
                if (iClimateIncreasedWeight > 0)
                    m_xEruptionClimateIncreasedChance += GameCore::FixedPoint(iClimateIncreasedWeight);
            } else {
                kFeatureManager.PopulatePossibleEventsNaturalWonders(eRealism,
                    static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()), fOccurrences,
                    &m_aPossibleTriggerableEvents, &aWeightedEvents_scratch,
                    static_cast<GameCore::FeatureTypes>(pNaturalWonderInfo->GetCollectionIndex()),
                    iClimateIncreasedWeight);
            }
        }
    }

    bool bForceFlood = false;
    for (auto* const& kEvent : pRandomEvents) {
        float fOccurrences = GetFrequency(eRealism,
            static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex()));
        if (fOccurrences <= 0.0f) continue;
        GameCore::RandomEventEffectOperatorTypes::TypeHash eEffectOperator =
            static_cast<GameCore::RandomEventEffectOperatorTypes::TypeHash>(
                    kEvent->GetEffectOperatorTypeHash());
        if (eEffectOperator !=
                GameCore::RandomEventEffectOperatorTypes::TypeHash::SEA_LEVEL)
            continue;
        int iClimateChangeForLastSeaLevelEvent =
            GameCore::Game::Climate::Manager::Get().GetClimateChangeForLastSeaLevelEvent();
        if (iClimateChangeForLastSeaLevelEvent >= kEvent->GetClimateChangePoints()) continue;
        int iCurrentClimateChangePoints = GameCore::Game::Climate::Manager::Get().GetClimateChangeLevel();
        if (iCurrentClimateChangePoints < kEvent->GetClimateChangePoints()) continue;
        m_aPossibleEvents.clear();
        m_aWeightedEvents.clear();
        GameCore::Game::PossibleEvent kNewEvent;
        kNewEvent.m_eRandomEvent = static_cast<GameCore::RandomEventTypes>(kEvent->GetCollectionIndex());
        kNewEvent.m_eRiver = GameCore::NamedRiverTypes(-1);
        kNewEvent.m_eVolcano = GameCore::NamedVolcanoTypes(-1);
        kNewEvent.m_eNaturalWonderVolcano = GameCore::FeatureTypes(-1);
        kNewEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(kEvent->GetSeverity());
        m_aPossibleEvents.push_back(kNewEvent);
        m_aWeightedEvents.push_back(static_cast<int>(m_aPossibleEvents.size()) - 1, 1);
        bForceFlood = true;
        break;
    }

    if (m_aPossibleEvents.size() == 0)
        return;
    int iChanceOfSomething = m_xDroughtPercentChance.AsInt() + m_xEruptionPercentChance.AsInt() +
        m_xStormPercentChance.AsInt() + m_xFloodPercentChance.AsInt() + m_xOneOffPercentChance.AsInt() +
        m_xFirePercentChance.AsInt() + iNukeChance;
    if (iTotalWeight > iChanceOfSomething) {
        if (!bForceFlood) {
            GameCore::Game::PossibleEvent kNewEvent;
            kNewEvent.m_eRandomEvent = GameCore::RandomEventTypes(-1);
            kNewEvent.m_eRiver = GameCore::NamedRiverTypes(-1);
            kNewEvent.m_eVolcano = GameCore::NamedVolcanoTypes(-1);
            kNewEvent.m_eNaturalWonderVolcano = GameCore::FeatureTypes(-1);
            kNewEvent.m_eSeverity = GameCore::RandomEventSeverityTypes(-1);
            m_aPossibleEvents.push_back(kNewEvent);
            const int iWeightAllocated = iTotalWeight - iChanceOfSomething;
            m_aWeightedEvents.push_back(static_cast<int>(m_aPossibleEvents.size()) - 1, iWeightAllocated);
        }
        if (iTotalWeight == 0) iTotalWeight = 1;
        m_xEruptionPercentChance = m_xEruptionPercentChance.AsInt() * 100 / iTotalWeight;
        m_xFloodPercentChance = m_xFloodPercentChance.AsInt() * 100 / iTotalWeight;
        m_xStormPercentChance = m_xStormPercentChance.AsInt() * 100 / iTotalWeight;
        m_xDroughtPercentChance = m_xDroughtPercentChance.AsInt() * 100 / iTotalWeight;
        m_xFirePercentChance = m_xFirePercentChance.AsInt() * 100 / iTotalWeight;
        m_xOneOffPercentChance = m_xOneOffPercentChance.AsInt() * 100 / iTotalWeight;
        m_xEruptionClimateIncreasedChance = m_xEruptionClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
        m_xFloodClimateIncreasedChance = m_xFloodClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
        m_xStormClimateIncreasedChance = m_xStormClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
        m_xDroughtClimateIncreasedChance = m_xDroughtClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
        m_xFireClimateIncreasedChance = m_xFireClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
        m_xOneOffClimateIncreasedChance = m_xOneOffClimateIncreasedChance.AsInt() * 100 / iTotalWeight;
    } else {
        if (iChanceOfSomething == 0) iChanceOfSomething = 1;
        m_xEruptionPercentChance = m_xEruptionPercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xFloodPercentChance = m_xFloodPercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xStormPercentChance = m_xStormPercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xDroughtPercentChance = m_xDroughtPercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xFirePercentChance = m_xFirePercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xOneOffPercentChance = m_xOneOffPercentChance.AsInt() * 100 / iChanceOfSomething;
        m_xEruptionClimateIncreasedChance = m_xEruptionClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
        m_xFloodClimateIncreasedChance = m_xFloodClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
        m_xStormClimateIncreasedChance = m_xStormClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
        m_xDroughtClimateIncreasedChance = m_xDroughtClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
        m_xFireClimateIncreasedChance = m_xFireClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
        m_xOneOffClimateIncreasedChance = m_xOneOffClimateIncreasedChance.AsInt() * 100 / iChanceOfSomething;
    }
}

// Linux XP2 RVA 0x2a122f0
eastl::vector<GameCore::Player::CityID, eastl::allocator> RandomEvents::GetCurrentAffectedCities() {
    eastl::vector<GameCore::Player::CityID, eastl::allocator> aReturnValue;
    auto* pkEvent = GetCurrentTurnEvent();
    if (pkEvent) {
        const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
        const auto& pMap = Context::Globals::GetMap();
        const auto* pkRandomEvent = pRandomEvents.Find(static_cast<unsigned int>(pkEvent->m_eRandomEvent));
        if (pkRandomEvent) {
            eastl::vector<int, eastl::allocator> aAffectedPlots;
            GameCore::RandomEventEffectOperatorTypes::TypeHash eEffectOperator =
                static_cast<GameCore::RandomEventEffectOperatorTypes::TypeHash>(
                pkRandomEvent->GetEffectOperatorTypeHash());
            if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::STORM) {
                auto& kClimateManager = GameCore::Game::Climate::Manager::Edit();
                GameCore::StormID kStormID = kClimateManager.GetStormModel().GetFirstActiveStorm();
                kClimateManager.GetStormModel().GetStormPlots(kStormID, aAffectedPlots);
            } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FLOODPLAIN) {
                auto& kRiverManager = GameCore::Map::River::Manager::Edit();
                const auto* pRiver = kRiverManager.GetRiverInstanceForFloodplain(pkEvent->m_iCurrentPlot);
                if (pRiver)
                    aAffectedPlots = pRiver->GetFloodplains();
            } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::VOLCANO) {
                auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
                const auto* pVolcano = kFeatureManager.GetVolcanoAt(pkEvent->m_iCurrentPlot);
                if (pVolcano) {
                    if (pVolcano->IsNaturalWonder()) {
                        auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
                        const auto eNaturalWonder = pkEvent->m_eNaturalWonderVolcano;
                        aAffectedPlots = kFeatureManager.GetAffectedNaturalWonderPlots(eNaturalWonder);
                    } else {
                        aAffectedPlots = static_cast<const GameCore::Map::Feature::Volcano*>(pVolcano)->GetAffectedPlots();
                    }
                }
            } else if (eEffectOperator == GameCore::RandomEventEffectOperatorTypes::TypeHash::FEATURE &&
                       pkRandomEvent->GetNaturalWonderReference()) {
                auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
                const auto eNaturalWonder = pkEvent->m_eNaturalWonderVolcano;
                aAffectedPlots = kFeatureManager.GetAffectedNaturalWonderPlots(eNaturalWonder);
            }

            for (int& plotIndex : aAffectedPlots) {
                const auto* pkPlot = pMap->GetPlot(plotIndex);
                if (pkPlot->IsOwned()) {
                    GameCore::Player::CityID id = pkPlot->GetCityAttributes().GetOwningCity();
                    if (eastl::find(aReturnValue.begin(), aReturnValue.end(), id) == aReturnValue.end())
                        aReturnValue.push_back(id);
                }
            }
        }
    }
    return aReturnValue;
}

// Linux XP2 RVA 0x2a12620
bool RandomEvents::IsPossibleEventOkayForTile(GameCore::Game::PossibleEvent& kPossibleEvent,
                                               int iTileLocation) const {
    auto& kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    auto& kRiverManager = GameCore::Map::River::Manager::Edit();
    const auto& pRandomEvents = Definitions::GetRandomEventDefinitions();
    const auto* pkMap = Context::Globals::GetMap();
    kPossibleEvent.m_eRandomEvent = GameCore::Types::GetIndex(kPossibleEvent.m_eRandomEvent);
    kPossibleEvent.m_eRiver = GameCore::Types::GetIndex(kPossibleEvent.m_eRiver);
    kPossibleEvent.m_eVolcano = GameCore::Types::GetIndex(kPossibleEvent.m_eVolcano);
    kPossibleEvent.m_eNaturalWonderVolcano = GameCore::Types::GetIndex(kPossibleEvent.m_eNaturalWonderVolcano);
    const auto* pkEvent = pRandomEvents.Find(static_cast<unsigned int>(kPossibleEvent.m_eRandomEvent));
    if (!pkEvent)
        return false;
    const auto eEffectOperator = static_cast<GameCore::RandomEventEffectOperatorTypes::TypeHash>(
        pkEvent->GetEffectOperatorTypeHash());
    switch (eEffectOperator) {
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::FEATURE: {
        if (kPossibleEvent.m_eNaturalWonderVolcano == GameCore::FeatureTypes(-1))
            break;
        auto iVolcanoPlots = kFeatureManager.GetNaturalWonderVolcanoLocation(
            kPossibleEvent.m_eNaturalWonderVolcano);
        const auto* pTile = pkMap->GetPlot(iTileLocation);
        if (!pTile)
            break;
        for (int iVolcanoPlot : iVolcanoPlots) {
            const auto* pOtherTile = pkMap->GetPlot(iVolcanoPlot);
            if (pOtherTile && pTile->IsAdjacent(pOtherTile))
                return true;
        }
        break;
    }
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::VOLCANO: {
        if (kPossibleEvent.m_eVolcano == GameCore::NamedVolcanoTypes(-1))
            break;
        const auto iVolcanoPlot = kFeatureManager.GetVolcanoLocation(kPossibleEvent.m_eVolcano);
        const auto* pTile = pkMap->GetPlot(iTileLocation);
        const auto* pVolcanoTile = pkMap->GetPlot(iVolcanoPlot);
        if (pTile && pVolcanoTile && pTile->IsAdjacent(pVolcanoTile))
            return true;
        break;
    }
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::FLOODPLAIN: {
        if (kPossibleEvent.m_eRiver == GameCore::NamedRiverTypes(-1))
            break;
        const auto* pRiver = kRiverManager.GetRiver(kPossibleEvent.m_eRiver);
        if (!pRiver)
            break;
        const auto kRiverFloodplains = pRiver->GetFloodplains();
        for (const int iFloodplainLocation : kRiverFloodplains) {
            if (iFloodplainLocation == iTileLocation)
                return true;
        }
        break;
    }
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::NUCLEAR_ACCIDENT:
        if (kPossibleEvent.m_iLocationPlotIndex != -1 && kPossibleEvent.m_iLocationPlotIndex == iTileLocation)
            return true;
        break;
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::DROUGHT: {
        const auto* pkPlot = pkMap->GetPlot(iTileLocation);
        if (!pkPlot)
            break;
        if (!GameCore::Game::Climate::Manager::Get().IsValidDroughtTile(
                kPossibleEvent.m_eRandomEvent, pkPlot))
            break;
        if (GameCore::Game::Climate::Manager::Get().ScoreDroughtPlot(
                kPossibleEvent, pkPlot, pkEvent->GetHexes(), 0) != 0)
            return true;
        break;
    }
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::STORM: {
        const auto* pkPlot = pkMap->GetPlot(iTileLocation);
        if (!pkPlot)
            break;
        if (!GameCore::Game::Climate::Manager::Get().IsTerrainValid(
                kPossibleEvent.m_eRandomEvent, pkPlot->GetTerrainType()))
            break;
        if (GameCore::Game::Climate::Manager::Get().ScoreStormPlot(
                kPossibleEvent, pkPlot, pkEvent->GetHexes(), 0) != 0)
            return true;
        break;
    }
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::FIRE:
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::METEOR_SHOWER:
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::SOLAR_FLARE:
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::COMET_STRIKE:
    case GameCore::RandomEventEffectOperatorTypes::TypeHash::ONE_OFF: {
        const auto* pkPlot = pkMap->GetPlot(iTileLocation);
        if (!pkPlot)
            break;
        if (!GameCore::Game::Climate::Manager::Get().IsValidOneOffTile(
                kPossibleEvent.m_eRandomEvent, pkPlot))
            break;
        if (GameCore::Game::Climate::Manager::Get().ScoreOneOffPlot(
                kPossibleEvent, pkPlot, pkEvent->GetHexes(), 0) != 0)
            return true;
        break;
    }
    }
    return false;
}

// Linux XP2 RVA 0x2cb7340
GameCore::FixedPoint RandomEvents::GetStormPercentChance() const { return m_xStormPercentChance; }
// Linux XP2 RVA 0x2cb7360
GameCore::FixedPoint RandomEvents::GetDroughtPercentChance() const { return m_xDroughtPercentChance; }
// Linux XP2 RVA 0x2cb7380
GameCore::FixedPoint RandomEvents::GetFloodPercentChance() const { return m_xFloodPercentChance; }
// Linux XP2 RVA 0x2cb73a0
GameCore::FixedPoint RandomEvents::GetEruptionPercentChance() const { return m_xEruptionPercentChance; }
// Linux XP2 RVA 0x2cb73c0
GameCore::FixedPoint RandomEvents::GetFirePercentChance() const { return m_xFirePercentChance; }
// Linux XP2 RVA 0x2cb73e0
GameCore::FixedPoint RandomEvents::GetStormClimateIncreasedChance() const { return m_xStormClimateIncreasedChance; }
// Linux XP2 RVA 0x2cb7400
GameCore::FixedPoint RandomEvents::GetDroughtClimateIncreasedChance() const { return m_xDroughtClimateIncreasedChance; }
// Linux XP2 RVA 0x2cb7420
GameCore::FixedPoint RandomEvents::GetFloodClimateIncreasedChance() const { return m_xFloodClimateIncreasedChance; }
// Linux XP2 RVA 0x2cb7440
GameCore::FixedPoint RandomEvents::GetEruptionClimateIncreasedChance() const { return m_xEruptionClimateIncreasedChance; }
// Linux XP2 RVA 0x2cb7460
GameCore::FixedPoint RandomEvents::GetFireClimateIncreasedChance() const { return m_xFireClimateIncreasedChance; }

} // namespace GameCore::Game
