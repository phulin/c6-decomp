#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "String/BasicT.inl"
#include "FixedPointT.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Player/CityID.hpp"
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
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "Platform/Functions.hpp"
#include "Types/Vector.inl"
#include "fastdelegate/MakeDelegate.inl"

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

// Linux XP2 RVA 0x2a125c0
int RandomEvents::PillageImprovement(int plot) {
    PlayerTypes owner;
    return PillageImprovement(plot, owner);
}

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
    GameCore::Game::Component::IInstance* pInstance = this;
    pInstance->Initialize(m_pkParent);
}

// Linux XP2 RVA 0x2a0f570
GameCore::RealismSettingTypes RandomEvents::GetRealism() const {
    if (m_eRealismOverride != GameCore::RealismSettingTypes::NO_REALISM_SETTING)
        return m_eRealismOverride;
    return Context::Globals::GetConfiguration()->GetRealism();
}

// Linux XP2 RVA 0x2a0f470
void RandomEvents::DoTurn() {
    const auto* kCapabilities = Context::Globals::GetContext()->GetCapabilities();
    if (!kCapabilities->HasCapability(0x72ce2afbu))
        return;

    const GameCore::RealismSettingTypes eRealism = GetRealism();
    const int iFirstTurnRandomEvents = Context::Globals::GetParameters()->RANDOM_EVENT_START_TURN();
    const int iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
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
    const int iGameTurns = GetExpectedGameTurns();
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

    const auto* pNaturalWonderInfo = pkEvent->GetNaturalWonderReference();
    GameCore::Game::HistoricalEvent kThisTurnEvent;
    kThisTurnEvent.m_eRandomEvent = kEvent.m_eRandomEvent;
    kThisTurnEvent.m_eRiver = kEvent.m_eRiver;
    kThisTurnEvent.m_eVolcano = kEvent.m_eVolcano;
    kThisTurnEvent.m_eNaturalWonderVolcano = kEvent.m_eNaturalWonderVolcano;
    const int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    kThisTurnEvent.m_iStartTurn = iCurrentTurn;
    kThisTurnEvent.m_iEndTurn = iCurrentTurn;
    if (kEvent.m_eSeverity == GameCore::RandomEventSeverityTypes(-2))
        kThisTurnEvent.m_bSpread = true;
    if (kEvent.m_eSeverity == GameCore::RandomEventSeverityTypes(-1) ||
        kEvent.m_eSeverity == GameCore::RandomEventSeverityTypes(-2))
        kEvent.m_eSeverity = static_cast<GameCore::RandomEventSeverityTypes>(pkEvent->GetSeverity());

    const unsigned int eEffectOperator = pkEvent->GetEffectOperatorTypeHash();
    using Operator = GameCore::RandomEventEffectOperatorTypes::TypeHash;
    switch (eEffectOperator) {
    case static_cast<unsigned int>(Operator::VOLCANO):
        kFeatureManager.TriggerEvent(kEvent, kThisTurnEvent);
        break;
    case static_cast<unsigned int>(Operator::FLOODPLAIN):
        kRiverManager.TriggerEvent(kEvent, kThisTurnEvent);
        break;
    case static_cast<unsigned int>(Operator::FEATURE):
        if (pNaturalWonderInfo)
            kFeatureManager.TriggerNaturalWonderEvent(kEvent, kThisTurnEvent);
        break;
    case static_cast<unsigned int>(Operator::FIRE):
    case static_cast<unsigned int>(Operator::METEOR_SHOWER):
    case static_cast<unsigned int>(Operator::SOLAR_FLARE):
    case static_cast<unsigned int>(Operator::COMET_STRIKE):
    case static_cast<unsigned int>(Operator::STORM):
    case static_cast<unsigned int>(Operator::ONE_OFF): {
        auto& kClimateManager = GameCore::Game::Climate::Manager::Edit();
        kClimateManager.TriggerEvent(kEvent, kThisTurnEvent);
        kThisTurnEvent.m_iEndTurn = iCurrentTurn + pkEvent->GetDuration();
        break;
    }
    case static_cast<unsigned int>(Operator::SEA_LEVEL): {
        auto& kClimateManager = GameCore::Game::Climate::Manager::Edit();
        kClimateManager.TriggerEvent(kEvent, kThisTurnEvent);
        break;
    }
    case static_cast<unsigned int>(Operator::DROUGHT): {
        auto& kClimateManager = GameCore::Game::Climate::Manager::Edit();
        kClimateManager.TriggerEvent(kEvent, kThisTurnEvent);
        kThisTurnEvent.m_iEndTurn = iCurrentTurn +
            Rules::Economic::Get().AdjustForGameSpeed(pkEvent->GetDuration());
        break;
    }
    case static_cast<unsigned int>(Operator::NUCLEAR_ACCIDENT):
        GameCore::Game::Fallout::Manager::GetInstance().TriggerNuclearAccident(kEvent, kThisTurnEvent);
        break;
    default:
        break;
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
    const auto eOwner = pkTile->GetOwner();
    if (!kPlayer.GetDiplomacy().IsAtWarWith(eOwner) &&
        eOwner != eTriggerPlayer && eOwner != GameCore::PlayerTypes(-1))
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

    const auto eOwner = pkTile->GetOwner();
    if (eOwner != eTriggerPlayer && eOwner != GameCore::PlayerTypes(-1)) {
        const auto& kPlayer = GameCore::Player::Manager::Get().GetPlayer(eTriggerPlayer);
        if (!kPlayer.GetDiplomacy().IsAtWarWith(eOwner))
            return kOutputEvents;
    }
    for (const auto& possibleEvent : m_aPossibleTriggerableEvents) {
        auto kPossibleEvent = possibleEvent;
        if (IsPossibleEventOkayForTile(kPossibleEvent, iTileLocation))
            kOutputEvents.push_back(kPossibleEvent);
    }
    return kOutputEvents;
}

// Linux XP2 RVA 0x2a102b0
int RandomEvents::PillageImprovement(int iPlotIndex, GameCore::PlayerTypes& iAffectedPlayer) {
    int iReturnValue = 0;
    auto* pkPlot = Context::Globals::EditMap()->EditPlot(iPlotIndex);
    if (pkPlot->IsOwned() &&
        pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
        const auto cityID = pkPlot->GetCityAttributes().GetOwningCity();
        auto* city = GameCore::City::CManager::EditCity(cityID);
        if (city) {
            auto& kPlayer = Context::Globals::GetPlayer(city->GetOwner());
            const auto& kPlayerGovernors = GameCore::Player::Governors::Get(kPlayer);
            const auto* pkGovernor = kPlayerGovernors.GetAssignedGovernor(city);
            if (!pkGovernor || !pkGovernor->IsEstablished() ||
                !pkGovernor->GetPreventStructuralDamage()) {
                auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
                iReturnValue = 1;
                kBuilder.SetImprovementPillaged(pkPlot, true, GameCore::PlayerTypes(-1));
                iAffectedPlayer = pkPlot->GetOwner();
            }
        }
    }
    return iReturnValue;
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
