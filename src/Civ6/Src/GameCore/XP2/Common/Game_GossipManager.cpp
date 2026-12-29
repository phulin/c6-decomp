#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/TurnVisibility.cpp.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "au/Serialization/GameCore/Game/Gossip/Manager.cpp.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/inc/GameCore/Reporting/Status/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.parts/Gossip.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/AgendaKudos/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/AgendaWarning/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Allied/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/AnarchyBegins/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ArtifactExtracted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BarbarianInvasionStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BarbarianRaidStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BeachResortCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BuildingConstructed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CampDestroyed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityBesieged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityFounded/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityLiberated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityRazed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityStateInfluence/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ConquerCity/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CulturevateCivic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DeclaredFriendship/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Delegation/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Denounced/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DistrictConstructed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DOWMade/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DOWReceived/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Embassy/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/EraChanged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/GovernmentChanged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/GreatPersonCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/InquisitionLaunched/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/LandUnitPromoted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/LaunchingAttack/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NationalParkCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NaturalWonderFound/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NavalUnitPromoted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NewReligiousMajority/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/PantheonCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Pillage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/PolicyEnacted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/PoweredCity/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ProjectStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/RandomEvent/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/RelicReceived/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ReligionFounded/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ResearchAgreement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ResearchedTech/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/RockConcert/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpaceRaceProjectCompleted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyBreachDam/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyDisruptRocketry/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyGreatWorkHeist/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyRecruitPartisans/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpySabotageProduction/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpySiphonFunds/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyStealTechBoost/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/TradeDeal/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/TradeRenege/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SettlerCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/UnitCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/VictoryStrategyChanged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WarPreparation/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WMDCityStrike/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WMDStrike/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WonderStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "au/GameCore/Game/Gossip/Manager.cpp.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Game/Gossip/TurnVisibility.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"

namespace Serialization {

static const int CurrentVersion = 3;

// Linux XP2 RVA 0x29b0fb0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::TurnVisibility& value) {
    stream << CurrentVersion;
    stream << value.GetTurn();
    stream << value.GetViewingPlayer();
    stream << value.GetViewedPlayer();
    stream << static_cast<int>(value.GetVisibility());
    stream << value.GetSource();
    stream << value.GetSourceNameIndex();
    return stream;
}

// Linux XP2 RVA 0x29b1070
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::TurnVisibility& value) {
    int version;
    stream >> version;
    const int sources = GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions().GetCount();
    int field;
    stream >> field;
    value.SetTurn(field);
    stream >> field;
    value.SetViewingPlayer(static_cast<GameCore::PlayerTypes>(field));
    stream >> field;
    value.SetViewedPlayer(static_cast<GameCore::PlayerTypes>(field));
    stream >> field;
    value.SetVisibility(static_cast<GameCore::DiplomaticVisibilityTypes>(field));
    if (version < 2) {
        stream >> field;
        if (field < sources) value.SetSource(static_cast<GameCore::DiplomaticVisibilitySources>(field));
    } else {
        GameCore::DiplomaticVisibilitySources source;
        stream >> source;
        value.SetSource(source);
    }
    stream >> field;
    value.SetSourceNameIndex(field);
    return stream;
}

// Linux XP2 RVA 0x29b1160
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_gossipItems;
    stream << value.m_turnVisibilities;
    stream << value.m_queuedGossips;
    return stream;
}

// Linux XP2 RVA 0x29b11c0
IStream& operator>>(IStream& loadFrom, GameCore::Game::Gossip::Manager& writeTo) {
    int iVersion;
    loadFrom >> iVersion;

    writeTo.m_gossipItems.clear();
    writeTo.m_turnVisibilities.edit().clear();
    loadFrom >> writeTo.m_gossipItems;
    loadFrom >> writeTo.m_turnVisibilities;
    ReadVersioned(loadFrom, writeTo.m_queuedGossips, iVersion, 3, writeTo.m_queuedGossips);

    GameCore::Game::Gossip::OccurrenceList tempQueuedGossips(writeTo.m_queuedGossips);
    writeTo.m_queuedGossips.clear();
    for (auto& gossip : tempQueuedGossips) {
        auto gossipItem = std::find_if(
            writeTo.m_gossipItems.begin(), writeTo.m_gossipItems.end(),
            [&gossip](const std::shared_ptr<GameCore::Game::Gossip::Occurrence>& item) {
                return gossip->m_eType == item->m_eType &&
                       gossip->m_iGameTurn == item->m_iGameTurn &&
                       gossip->m_eViewedPlayer == item->m_eViewedPlayer;
            });
        if (!(gossipItem != writeTo.m_gossipItems.end())) continue;
        writeTo.m_queuedGossips.push_back(*gossipItem);
    }
    return loadFrom;
}

} // namespace Serialization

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

// Linux XP2 RVA 0x29b1490
Manager * Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_GossipManager.cpp"),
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
    if (kTurnRecord.GetVisibility() >= 1) {
        kTurnRecord.SetSourceNameIndex(iNameIndex);
    }
    m_turnVisibilities.edit().push_back(kTurnRecord);
    GameCore::Context::Globals::GetGame()->GetSignals().OnDiplomaticVisibilityChanged.Dispatch(
        &GameCore::Player::Manager::GetInstance().GetPlayer(kTurnRecord.GetViewingPlayer()),
        &GameCore::Player::Manager::GetInstance().GetPlayer(kTurnRecord.GetViewedPlayer()));
}

// Linux XP2 RVA 0x29b1f60
void Manager::OnTurnStart(const GameCore::Player::Instance *) {
    const auto & kGossipDefinitions = GameCore::Definitions::GetGossipDefinitions();
    if (m_queuedGossips.size() != 0) {
        for (GameCore::Player::Instance * const & majorCiv :
             GameCore::Player::Manager::GetInstance().EditAliveMajors()) {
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
    const auto& civilizations = Definitions::GetCivilizationDefinitions();
    if (!Player::Manager::GetInstance().IsValid(visibility.GetViewingPlayer())) return false;
    const auto* viewer = civilizations.Find(static_cast<uint>(
        Context::Globals::GetContext()->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(visibility.GetViewingPlayer())).GetCivilizationTypeID()));
    if (!viewer) return false;
    const auto& citizens = viewer->GetCitizenNameCollection();
    const auto& sources = Definitions::GetDiplomaticVisibilitySourceDefinitions();

    const char* text = nullptr;
    Localization::String source;
    if (visibility.GetSource() == DiplomaticVisibilitySources(-1)) {
        source = Localization::Lookup("LOC_GOSSIP_SOURCE_RUMOR");
    } else {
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
    }

    if (!Player::Manager::GetInstance().IsValid(visibility.GetViewedPlayer())) return false;
    Localization::String civilization;
    const auto viewedType =
        Context::Globals::GetContext()->GetConfiguration().GetPlayerConfiguration(static_cast<uint>(visibility.GetViewedPlayer())).GetCivilizationTypeID();
    const auto* viewed = civilizations.Find(static_cast<uint>(viewedType));
    if (!viewed) return false;
    civilization = viewed->GetName();
    const auto& player = Context::Globals::GetPlayer(visibility.GetViewedPlayer());
    Localization::String description;
    if (item->GetDescription(description, player, civilization)) {
        result = Localization::Lookup("LOC_GOSSIP_FULL_STRING");
        result << source;
        result << description;
        return true;
    }
    return false;
}

} // namespace GameCore::Game::Gossip

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game::Gossip {
Manager::~Manager() = default;
}

// Linux XP2 RVA 0x29b2d20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Gossip::TurnVisibility & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
