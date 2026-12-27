#include "FAutoVariableAccess.inl"
#include "GameCore/Player/PromiseData.hpp"
#include "c6elems.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationCitizenName.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Reporting/Status/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Gossip.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Random.hpp"
#include "Platform/Memory.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Game/Gossip/AgendaKudos/Functions.hpp"
#include "GameCore/Game/Gossip/AgendaWarning/Functions.hpp"
#include "GameCore/Game/Gossip/Allied/Functions.hpp"
#include "GameCore/Game/Gossip/AnarchyBegins/Functions.hpp"
#include "GameCore/Game/Gossip/ArtifactExtracted/Functions.hpp"
#include "GameCore/Game/Gossip/BarbarianInvasionStarted/Functions.hpp"
#include "GameCore/Game/Gossip/BarbarianRaidStarted/Functions.hpp"
#include "GameCore/Game/Gossip/BeachResortCreated/Functions.hpp"
#include "GameCore/Game/Gossip/BuildingConstructed/Functions.hpp"
#include "GameCore/Game/Gossip/CampDestroyed/Functions.hpp"
#include "GameCore/Game/Gossip/CityBesieged/Functions.hpp"
#include "GameCore/Game/Gossip/CityFounded/Functions.hpp"
#include "GameCore/Game/Gossip/CityLiberated/Functions.hpp"
#include "GameCore/Game/Gossip/CityRazed/Functions.hpp"
#include "GameCore/Game/Gossip/CityStateInfluence/Functions.hpp"
#include "GameCore/Game/Gossip/ConquerCity/Functions.hpp"
#include "GameCore/Game/Gossip/CulturevateCivic/Functions.hpp"
#include "GameCore/Game/Gossip/DeclaredFriendship/Functions.hpp"
#include "GameCore/Game/Gossip/Delegation/Functions.hpp"
#include "GameCore/Game/Gossip/Denounced/Functions.hpp"
#include "GameCore/Game/Gossip/DistrictConstructed/Functions.hpp"
#include "GameCore/Game/Gossip/DOWMade/Functions.hpp"
#include "GameCore/Game/Gossip/DOWReceived/Functions.hpp"
#include "GameCore/Game/Gossip/Embassy/Functions.hpp"
#include "GameCore/Game/Gossip/EraChanged/Functions.hpp"
#include "GameCore/Game/Gossip/GovernmentChanged/Functions.hpp"
#include "GameCore/Game/Gossip/GreatPersonCreated/Functions.hpp"
#include "GameCore/Game/Gossip/InquisitionLaunched/Functions.hpp"
#include "GameCore/Game/Gossip/LandUnitPromoted/Functions.hpp"
#include "GameCore/Game/Gossip/LaunchingAttack/Functions.hpp"
#include "GameCore/Game/Gossip/NationalParkCreated/Functions.hpp"
#include "GameCore/Game/Gossip/NaturalWonderFound/Functions.hpp"
#include "GameCore/Game/Gossip/NavalUnitPromoted/Functions.hpp"
#include "GameCore/Game/Gossip/NewReligiousMajority/Functions.hpp"
#include "GameCore/Game/Gossip/PantheonCreated/Functions.hpp"
#include "GameCore/Game/Gossip/Pillage/Functions.hpp"
#include "GameCore/Game/Gossip/PolicyEnacted/Functions.hpp"
#include "GameCore/Game/Gossip/PoweredCity/Functions.hpp"
#include "GameCore/Game/Gossip/ProjectStarted/Functions.hpp"
#include "GameCore/Game/Gossip/RandomEvent/Functions.hpp"
#include "GameCore/Game/Gossip/RelicReceived/Functions.hpp"
#include "GameCore/Game/Gossip/ReligionFounded/Functions.hpp"
#include "GameCore/Game/Gossip/ResearchAgreement/Functions.hpp"
#include "GameCore/Game/Gossip/ResearchedTech/Functions.hpp"
#include "GameCore/Game/Gossip/RockConcert/Functions.hpp"
#include "GameCore/Game/Gossip/SpaceRaceProjectCompleted/Functions.hpp"
#include "GameCore/Game/Gossip/SpyBreachDam/Functions.hpp"
#include "GameCore/Game/Gossip/SpyDisruptRocketry/Functions.hpp"
#include "GameCore/Game/Gossip/SpyGreatWorkHeist/Functions.hpp"
#include "GameCore/Game/Gossip/SpyRecruitPartisans/Functions.hpp"
#include "GameCore/Game/Gossip/SpySabotageProduction/Functions.hpp"
#include "GameCore/Game/Gossip/SpySiphonFunds/Functions.hpp"
#include "GameCore/Game/Gossip/SpyStealTechBoost/Functions.hpp"
#include "GameCore/Game/Gossip/TradeDeal/Functions.hpp"
#include "GameCore/Game/Gossip/TradeRenege/Functions.hpp"
#include "GameCore/Game/Gossip/SettlerCreated/Functions.hpp"
#include "GameCore/Game/Gossip/UnitCreated/Functions.hpp"
#include "GameCore/Game/Gossip/VictoryStrategyChanged/Functions.hpp"
#include "GameCore/Game/Gossip/WarPreparation/Functions.hpp"
#include "GameCore/Game/Gossip/WMDCityStrike/Functions.hpp"
#include "GameCore/Game/Gossip/WMDStrike/Functions.hpp"
#include "GameCore/Game/Gossip/WonderStarted/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/Occurrence.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "Localization/String.hpp"
#include "GameCore/Game/Gossip/TurnVisibility.inl"

namespace GameCore::Game::Gossip {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29b2c60
GameCore::Game::Gossip::Occurrence * Manager::CreateOccurrence(GameCore::GossipTypes type) {
    const auto it = m_kRegisteredHandlers.find(type);
    if (it != m_kRegisteredHandlers.end()) {
        return (*it).second.m_pCreate();
    }
    return nullptr;
}

// Linux XP2 RVA 0x29b13d0
const GameCore::Game::Gossip::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29b13f0
GameCore::Game::Gossip::Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29b1410
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game::Gossip


namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29b1490
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Game_GossipManager.cpp",
        0x7e, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x29b1500
Manager::Manager()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("GameGossipManager"), AutoVariable::GetSyncManager()),
      m_kRegisteredHandlers(eastl::allocator("EASTL hash_map")),
      m_turnStartHandle(),
      m_queuedGossips(),
      m_emptyVisibility(),
      m_gossipItems(),
      m_turnVisibilities(AutoVariableString("m_turnVisibilities"), m_syncArchive) {
#ifndef C6_HEADLESS
    AgendaKudos::Register(*this);
    AgendaWarning::Register(*this);
    Allied::Register(*this);
    AnarchyBegins::Register(*this);
    ArtifactExtracted::Register(*this);
    BarbarianInvasionStarted::Register(*this);
    BarbarianRaidStarted::Register(*this);
    BeachResortCreated::Register(*this);
    BuildingConstructed::Register(*this);
    CampDestroyed::Register(*this);
    CityBesieged::Register(*this);
    CityFounded::Register(*this);
    CityLiberated::Register(*this);
    CityRazed::Register(*this);
    CityStateInfluence::Register(*this);
    ConquerCity::Register(*this);
    CulturevateCivic::Register(*this);
    DeclaredFriendship::Register(*this);
    Delegation::Register(*this);
    Denounced::Register(*this);
    DistrictConstructed::Register(*this);
    DOWMade::Register(*this);
    DOWReceived::Register(*this);
    Embassy::Register(*this);
    EraChanged::Register(*this);
    GovernmentChanged::Register(*this);
    GreatPersonCreated::Register(*this);
    InquisitionLaunched::Register(*this);
    LandUnitPromoted::Register(*this);
    LaunchingAttack::Register(*this);
    NationalParkCreated::Register(*this);
    NaturalWonderFound::Register(*this);
    NavalUnitPromoted::Register(*this);
    NewReligiousMajority::Register(*this);
    PantheonCreated::Register(*this);
    Pillage::Register(*this);
    PolicyEnacted::Register(*this);
    PoweredCity::Register(*this);
    ProjectStarted::Register(*this);
    RandomEvent::Register(*this);
    RelicReceived::Register(*this);
    ReligionFounded::Register(*this);
    ResearchAgreement::Register(*this);
    ResearchedTech::Register(*this);
    RockConcert::Register(*this);
    SpaceRaceProjectCompleted::Register(*this);
    SpyBreachDam::Register(*this);
    SpyDisruptRocketry::Register(*this);
    SpyGreatWorkHeist::Register(*this);
    SpyRecruitPartisans::Register(*this);
    SpySabotageProduction::Register(*this);
    SpySiphonFunds::Register(*this);
    SpyStealTechBoost::Register(*this);
    TradeDeal::Register(*this);
    TradeRenege::Register(*this);
    SettlerCreated::Register(*this);
    UnitCreated::Register(*this);
    VictoryStrategyChanged::Register(*this);
    WarPreparation::Register(*this);
    WMDCityStrike::Register(*this);
    WMDStrike::Register(*this);
    WonderStarted::Register(*this);
#endif
}

// Linux XP2 RVA 0x29b1890
// Linux XP2 RVA 0x29b18f0
Manager::~Manager() = default;

// Linux XP2 RVA 0x29b1910
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME_GOSSIP).GetBits());
    m_gossipItems.clear();
    m_queuedGossips.clear();
    m_turnVisibilities.edit().clear();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x29b1990
void Manager::SubscribeToSignals() {
    for (auto itr = m_kRegisteredHandlers.begin(); itr != m_kRegisteredHandlers.end(); ++itr) {
        (*itr).second.m_pSubscribe();
    }
    m_turnStartHandle = GameCore::Game::GetInstance().GetSignals().OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x29b2e70
        [this](GameCore::Player::Instance * pkPlayer) {
            OnTurnStart(pkPlayer);
        });
}

// Linux XP2 RVA 0x29b1aa0
void Manager::Uninitialize() {
    m_syncArchive.SetID(0xffffffff);
    UnsubscribeToSignals();
}

// Linux XP2 RVA 0x29b1ac0
void Manager::UnsubscribeToSignals() {
    for (auto itr = m_kRegisteredHandlers.begin(); itr != m_kRegisteredHandlers.end(); ++itr) {
        (*itr).second.m_pUnsubscribe();
    }
    if (GameCore::Game::IsInstanced()) {
        GameCore::Game::GetInstance().GetSignals().OnPlayerTurnStarted.Unsubscribe(m_turnStartHandle);
    }
}

// Linux XP2 RVA 0x29b1b80
void Manager::Reset() {
    GameCore::Game::IInstance * pkParent = m_pkParent;
    Uninitialize();
    Initialize(pkParent);
}

// Linux XP2 RVA 0x29b1bb0
void Manager::AddTurnVisibility(GameCore::Game::Gossip::TurnVisibility kTurnRecord) {
    const auto & kSources = GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions();
    const auto & mostRecent = GetMostRecent(kTurnRecord.GetViewingPlayer(), kTurnRecord.GetViewedPlayer());
    if (mostRecent.GetSource() == kTurnRecord.GetSource() &&
        mostRecent.GetVisibility() == kTurnRecord.GetVisibility()) {
        return;
    }

    int iNameIndex;
    if (kTurnRecord.GetSource() != static_cast<GameCore::DiplomaticVisibilitySources>(-1) &&
        kSources.At(static_cast<unsigned>(kTurnRecord.GetSource()))->IsSpy()) {
        iNameIndex = GameCore::Context::Globals::GetPlayer(kTurnRecord.GetViewingPlayer())
            .GetEspionage().GetSpyNameIndex(kTurnRecord.GetViewedPlayer());
        kTurnRecord.SetSourceNameIndex(iNameIndex);
    } else {
        GameCore::DiplomaticSourceTypes eNameType = static_cast<GameCore::DiplomaticSourceTypes>(0);
        if (kTurnRecord.GetSource() != static_cast<GameCore::DiplomaticVisibilitySources>(-1)) {
            if (kSources.At(static_cast<unsigned>(kTurnRecord.GetSource()))->GetPrereqTechReference() ||
                kSources.At(static_cast<unsigned>(kTurnRecord.GetSource()))->GetTraitReference()) {
                auto aList = GameCore::Context::Globals::GetPlayer(kTurnRecord.GetViewingPlayer())
                    .GetDiplomacy().GetDynamicVisibility(kTurnRecord.GetSource());
                for (auto & kItem : aList) {
                    if (kItem.m_eSource == kTurnRecord.GetSource()) {
                        eNameType = kItem.m_eSourceType;
                    }
                }
            }
        }
        iNameIndex = ChooseNewSource(kTurnRecord.GetViewingPlayer(), eNameType);
    }
    if (kTurnRecord.GetVisibility() > 0) {
        kTurnRecord.SetSourceNameIndex(iNameIndex);
    }
    m_turnVisibilities.edit().push_back(kTurnRecord);
    GameCore::Context::Globals::GetGame()->GetSignals().OnDiplomaticVisibilityChanged.Dispatch(
        &GameCore::Player::Manager::GetInstance().GetPlayer(kTurnRecord.GetViewingPlayer()),
        &GameCore::Player::Manager::GetInstance().GetPlayer(kTurnRecord.GetViewedPlayer()));
}

// Linux XP2 RVA 0x29b1e10
const GameCore::Game::Gossip::TurnVisibility & Manager::GetMostRecent(
    GameCore::PlayerTypes eViewingPlayer, GameCore::PlayerTypes eViewedPlayer) const {
    if (eViewedPlayer != eViewingPlayer) {
        const auto & kTurnVisibilities = m_turnVisibilities.get();
        for (auto it = kTurnVisibilities.rbegin(); it != kTurnVisibilities.rend(); ++it) {
            if (it->GetViewingPlayer() == eViewingPlayer && it->GetViewedPlayer() == eViewedPlayer) {
                return *it;
            }
        }
    }
    return m_emptyVisibility;
}

// Linux XP2 RVA 0x29b1ef0
int Manager::ChooseNewSource(GameCore::PlayerTypes ePlayer, GameCore::DiplomaticSourceTypes eSourceType) {
    auto * pGame = GameCore::Context::Globals::GetGame();
    auto kRandom = fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance,
        unsigned short, const char *, unsigned short>(pGame, &GameCore::Game::Instance::GetRandNum);
    return GameCore::Context::Globals::GetPlayer(ePlayer).EditNameManager().GetNextCitizenNameIndex(
        &kRandom, eSourceType);
}

// Linux XP2 RVA 0x29b1f60
void Manager::OnTurnStart(const GameCore::Player::Instance *) {
    const auto & kGossipDefinitions = GameCore::Definitions::GetGossipDefinitions();
    if (m_queuedGossips.size() != 0) {
        for (GameCore::Player::Instance * const & majorCiv :
             GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            GameCore::Game::Gossip::OccurrenceList aGossips;
            for (GameCore::Game::Gossip::OccurrenceRef pkOccurrence : m_queuedGossips) {
                const GameCore::PlayerTypes otherPlayer = pkOccurrence->GetOtherPlayer();
                if (pkOccurrence->m_eViewedPlayer != majorCiv->GetID() &&
                    otherPlayer != majorCiv->GetID()) {
                    GameCore::Game::Gossip::TurnVisibility kVis(
                        GetMostRecent(majorCiv->GetID(), pkOccurrence->m_eViewedPlayer));
                    if (otherPlayer != GameCore::PlayerTypes::NO_PLAYER) {
                        const auto & otherPlayerVis = GetMostRecent(majorCiv->GetID(), otherPlayer);
                        if (otherPlayerVis.GetVisibility() > kVis.GetVisibility()) {
                            kVis = otherPlayerVis;
                        }
                    }
                    if (kVis.GetVisibility() != -1) {
                        const auto * pkDef = kGossipDefinitions.Find(static_cast<unsigned>(pkOccurrence->m_eType));
                        if (pkDef && kVis.GetVisibility() >= pkDef->GetVisibilityLevel()) {
                            aGossips.push_back(pkOccurrence);
                            pkOccurrence->SendGossipToAi(*majorCiv);
                        }
                    }
                }
            }
            if (aGossips.size() != 0) {
                aGossips.sort(
                    // Linux XP2 RVA 0x29b3060
                    [majorCiv](const GameCore::Game::Gossip::OccurrenceRef & pkLeft,
                    const GameCore::Game::Gossip::OccurrenceRef & pkRight) {
                    const auto & kDefinitions = GameCore::Definitions::GetGossipDefinitions();
                    const auto & kDiplomacy = majorCiv->GetDiplomacy();
                    if (kDefinitions.Find(static_cast<unsigned>(pkLeft->m_eType))->GetVisibilityLevel() >
                        kDefinitions.Find(static_cast<unsigned>(pkRight->m_eType))->GetVisibilityLevel()) {
                        return true;
                    }
                    if (kDefinitions.Find(static_cast<unsigned>(pkLeft->m_eType))->GetVisibilityLevel() ==
                        kDefinitions.Find(static_cast<unsigned>(pkRight->m_eType))->GetVisibilityLevel()) {
                        return kDiplomacy.GetNumGossipReports(pkLeft->m_eViewedPlayer, pkLeft->m_eType) <
                            kDiplomacy.GetNumGossipReports(pkRight->m_eViewedPlayer, pkRight->m_eType);
                    }
                    return false;
                    });
                SendGossip(majorCiv->GetID(), aGossips.front());
            }
        }
        m_queuedGossips.clear();
    }
}

// Linux XP2 RVA 0x29b2c10
void Manager::RegisterType(GameCore::GossipTypes eType, GameCore::Game::Gossip::CreateFunc * pCreate,
                           GameCore::Game::Gossip::SubscribeToSignalsFunc * pSubscribe,
                           GameCore::Game::Gossip::UnsubscribeFromSignalsFunc * pUnsubscribe) {
    m_kRegisteredHandlers[eType] = RegistrationEntry(pCreate, pSubscribe, pUnsubscribe);
}

// Linux XP2 RVA 0x29b25d0
void Manager::AddGossipItem(OccurrenceRef item) {
    if (m_turnVisibilities.get().size() == 0) return;
    item->m_iGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    m_gossipItems.push_back(item);
    ReportGossip(item);
}

// Linux XP2 RVA 0x29b2670
void Manager::ReportGossip(OccurrenceRef item) {
    const auto& definitions = Definitions::GetGossipDefinitions();
    const auto other = item->GetOtherPlayer();
    for (Player::Instance* const& major : Player::Manager::GetInstance().GetAliveMajors()) {
        // The better view of the two players the gossip is about.
        TurnVisibility visibility = GetMostRecent(major->GetID(), item->m_eViewedPlayer);
        if (other != PlayerTypes::NO_PLAYER) {
            const auto& otherVisibility = GetMostRecent(major->GetID(), other);
            if (otherVisibility.GetVisibility() > visibility.GetVisibility()) visibility = otherVisibility;
        }
        const auto* definition = definitions.Find(static_cast<uint>(item->m_eType));
        if (definition && visibility.GetVisibility() >= definition->GetVisibilityLevel()
            && item->m_eViewedPlayer != major->GetID() && item->GetOtherPlayer() != major->GetID()) {
            if (definition->IsFilter()) {
                m_queuedGossips.push_back(item);
                return;
            }
            SendGossip(major->GetID(), item);
        }
    }
}

// Linux XP2 RVA 0x29b2420
void Manager::SendGossip(PlayerTypes player, const OccurrenceRef item) {
#ifndef C6_HEADLESS
    TurnVisibility visibility = GetMostRecent(player, item->m_eViewedPlayer);
    if (visibility.GetViewedPlayer() == PlayerTypes::NO_PLAYER && item->GetOtherPlayer() != PlayerTypes::NO_PLAYER) {
        visibility = GetMostRecent(player, item->GetOtherPlayer());
        visibility.SetViewedPlayer(item->m_eViewedPlayer);
    }

    auto& diplomacy = Context::Globals::EditPlayer(player).EditDiplomacy();
    if (diplomacy.HasMet(item->m_eViewedPlayer)) diplomacy.IncrementGossipReports(item->m_eViewedPlayer, item->m_eType);
    if (diplomacy.HasMet(item->GetOtherPlayer())) diplomacy.IncrementGossipReports(item->GetOtherPlayer(), item->m_eType);

    Localization::String message;
    if (FormatGossip(message, item, visibility)) {
        const auto* definition = Definitions::GetGossipDefinitions().Find(static_cast<uint>(item->m_eType));
        const auto type = static_cast<GossipTypes>(definition->GetGossipTypeHash());
        Reporting::Status::Send(Reporting::Status::StatusTypes::GOSSIP, 0, player, type, message);
    }
#endif
}

// Linux XP2 RVA 0x29b2840
bool Manager::FormatGossip(Localization::String& result, const OccurrenceRef item, const TurnVisibility& visibility) const {
    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    const auto& civilizations = Definitions::GetCivilizationDefinitions();
    if (!Player::Manager::GetInstance().IsValid(visibility.GetViewingPlayer())) return false;
    const auto* viewer = civilizations.Find(static_cast<uint>(
        configuration.GetPlayerConfiguration(static_cast<uint>(visibility.GetViewingPlayer())).GetCivilizationTypeID()));
    if (!viewer) return false;
    const auto& citizens = viewer->GetCitizenNameCollection();
    const auto& sources = Definitions::GetDiplomaticVisibilitySourceDefinitions();

    const char* text = nullptr;
    Localization::String source;
    if (visibility.GetSource() != DiplomaticVisibilitySources(-1)) {
        if (const auto* definition = sources.Find(static_cast<uint>(visibility.GetSource()))) {
            text = definition->GetGossipString();
            if (text) {
                source = Localization::Lookup(text);
                if (sources.At(static_cast<uint>(visibility.GetSource()))->IsFromCitizen()) {
                    if (visibility.GetSourceNameIndex() < 0
                        || static_cast<uint>(visibility.GetSourceNameIndex()) >= citizens.GetCount()) return false;
                    source << citizens.At(static_cast<uint>(visibility.GetSourceNameIndex()))->GetCitizenName();
                }
            }
        }
    } else {
        source = Localization::Lookup("LOC_GOSSIP_SOURCE_RUMOR");
    }

    if (!Player::Manager::GetInstance().IsValid(visibility.GetViewedPlayer())) return false;
    Localization::String civilization;
    const auto viewedType =
        configuration.GetPlayerConfiguration(static_cast<uint>(visibility.GetViewedPlayer())).GetCivilizationTypeID();
    const auto* viewed = civilizations.Find(static_cast<uint>(viewedType));
    if (!viewed) return false;
    civilization = viewed->GetName();
    const auto& player = Context::Globals::GetPlayer(visibility.GetViewedPlayer());
    Localization::String description;
    if (!item->GetDescription(description, player, civilization)) return false;
    result = Localization::Lookup("LOC_GOSSIP_FULL_STRING");
    result << source;
    result << description;
    return true;
}

} // namespace GameCore::Game::Gossip
