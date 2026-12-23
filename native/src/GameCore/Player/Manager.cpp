#include "GameCore/Player/Manager.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/InitializationParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "String/BasicT.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/Functions.hpp"

namespace GameCore::Player {
extern const PropertyValue ms_kEmptyValue;
}
namespace GameCore::Configuration::Player {
extern Data::VariantKey Key_SlotStatus;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2667940
bool Manager::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return m_eLocalObserver == ePlayer || static_cast<int>(m_eLocalObserver) == 1000;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2667930
GameCore::PlayerTypes Manager::GetLocalObserver() const {
    return m_eLocalObserver;
}

// Linux XP2 RVA 0x2b52d80
void Manager::InitializeLocalObserver(GameCore::PlayerTypes ePlayer) {
    m_eLocalObserver = ePlayer;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b51830
bool GameCore::Player::Manager::IsInitialized() const { return m_Initialized; }

// Linux XP2 RVA 0x206d900
const GameCore::Player::List & GameCore::Player::Manager::GetAlive() const { return m_aAlivePlayers; }

// Linux XP2 RVA 0x1fe5640
const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveIDs() const { return m_aAlivePlayerIDs; }

// Linux XP2 RVA 0x24273f0
const GameCore::Player::List & GameCore::Player::Manager::GetWasEverAlive() const { return m_aWasEverAlivePlayers; }

// Linux XP2 RVA 0x26a8ed0
const GameCore::Player::IDList & GameCore::Player::Manager::GetWasEverAliveIDs() const { return m_aWasEverAlivePlayerIDs; }

// Linux XP2 RVA 0x206deb0
const GameCore::Player::List & GameCore::Player::Manager::GetAliveMajors() const { return m_aAliveMajorCivs; }

// Linux XP2 RVA 0x2004210
const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveMajorIDs() const { return m_aAliveMajorCivIDs; }

// Linux XP2 RVA 0x263d5d0
const GameCore::Player::List & GameCore::Player::Manager::GetWasEverAliveMajors() const { return m_aWasEverAliveMajorCivs; }

// Linux XP2 RVA 0x2423740
const GameCore::Player::IDList & GameCore::Player::Manager::GetWasEverAliveMajorIDs() const { return m_aWasEverAliveMajorCivIDs; }

// Linux XP2 RVA 0x20a0d40
const GameCore::Player::List & GameCore::Player::Manager::GetAliveMinors() const { return m_aAliveMinorCivs; }

// Linux XP2 RVA 0x208ea10
const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveMinorIDs() const { return m_aAliveMinorCivIDs; }

// Linux XP2 RVA 0x242d200
const GameCore::Player::List & GameCore::Player::Manager::GetWasEverAliveMinors() const { return m_aWasEverAliveMinorCivs; }

// Linux XP2 RVA 0x20b9e20
const GameCore::Player::List & GameCore::Player::Manager::GetAliveFreeCities() const { return m_aAliveFreeCityCivs; }

// Linux XP2 RVA 0x28205f0
const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveFreeCityIDs() const { return m_aAliveFreeCityCivIDs; }

// Linux XP2 RVA 0x20b9e30
const GameCore::Player::List & GameCore::Player::Manager::GetAliveBarbarians() const { return m_aAliveBarbarianCivs; }

// Linux XP2 RVA 0x20dfd50
const GameCore::Player::IDList & GameCore::Player::Manager::GetAliveBarbarianIDs() const { return m_aAliveBarbarianCivIDs; }

// Linux XP2 RVA 0x24274a0
const GameCore::Player::TeamMap & GameCore::Player::Manager::GetTeamPlayersMap() const { return m_aTeamPlayersMap; }

// Linux XP2 RVA 0x2667920
GameCore::PlayerTypes GameCore::Player::Manager::GetLocalPlayer() const { return m_eLocalPlayer; }

// Linux XP2 RVA 0x2b53250
void GameCore::Player::Manager::CreateComponents() {}

namespace GameCore::Player {

// Linux XP2 RVA 0x263d8b0
InitializationParameters::InitializationParameters()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_eHandicap(GameCore::HandicapTypes::NO_HANDICAP),
      m_bAlive(true), m_bIsScratch(false), m_bIsObserver(false), m_bIsCandidate(false),
      m_bSerialization(false) {}

// Linux XP2 RVA 0x2b51210
Manager::Manager() : m_Initialized(false), m_uiPlayerCount(0) { ClearLists(); }

// Linux XP2 RVA 0x2b51570
void Manager::ClearLists() {
    m_aAlivePlayers.clear();
    m_aAlivePlayerIDs.clear();
    m_aWasEverAlivePlayers.clear();
    m_aWasEverAlivePlayerIDs.clear();
    m_aAliveMajorCivs.clear();
    m_aAliveMajorCivIDs.clear();
    m_aWasEverAliveMajorCivs.clear();
    m_aWasEverAliveMajorCivIDs.clear();
    m_aAliveMinorCivs.clear();
    m_aAliveMinorCivIDs.clear();
    m_aWasEverAliveMinorCivs.clear();
    m_aAliveFreeCityCivs.clear();
    m_aAliveFreeCityCivIDs.clear();
    m_aAliveBarbarianCivs.clear();
    m_aAliveBarbarianCivIDs.clear();
    m_aTeamPlayersMap.clear();
}

// Linux XP2 RVA 0x2b51770
bool Manager::Initialize() {
    if (!m_Initialized) {
        m_aIDToIndex.clear();
        m_aIDToIndex.resize(static_cast<unsigned>(PlayerTypes::MAX_PLAYER_ID), -1);
        m_aIDToID.clear();
        m_aIDToID.resize(static_cast<unsigned>(PlayerTypes::MAX_PLAYER_ID), PlayerTypes::NO_PLAYER);
        m_aIDToPlayer.clear();
        m_aIDToPlayer.resize(static_cast<unsigned>(PlayerTypes::MAX_PLAYER_ID), nullptr);
        m_aIndexToPlayer.clear();
        m_aIndexToPlayer.resize(static_cast<unsigned>(PlayerTypes::MAX_PLAYER_ID), nullptr);
        m_uiPlayerCount = 0;
        m_eLocalPlayer = PlayerTypes::NO_PLAYER;
        m_eLocalObserver = PlayerTypes::NO_PLAYER;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2b51840
void Manager::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    for (auto& player : m_aAllocatedPlayers) {
        if (player) {
            const PlayerTypes id = player->GetID();
            player->Uninitialize();
            DeallocateInstance(id, player.get());
        }
    }
    m_aAllocatedPlayers.clear();
    m_uiPlayerCount = 0;
    m_eLocalPlayer = PlayerTypes::NO_PLAYER;
    m_eLocalObserver = PlayerTypes::NO_PLAYER;
    ClearLists();
}

// Linux XP2 RVA 0x2b51910
void Manager::DeallocateInstance(PlayerTypes eID, Instance* pkInstance) {
    if (eID == PlayerTypes::NO_PLAYER || !pkInstance) return;
    const int index = m_aIDToIndex[static_cast<int>(eID)];
    if (index >= 0) {
        m_aIndexToPlayer[static_cast<std::size_t>(index)] = nullptr;
        m_aAllocatedPlayers[static_cast<std::size_t>(index)].reset();
    } else {
        delete pkInstance;
    }
    m_aIDToPlayer[static_cast<int>(eID)] = nullptr;
    m_aIDToIndex[static_cast<int>(eID)] = -1;
    m_aIDToID[static_cast<int>(eID)] = PlayerTypes::NO_PLAYER;
    if (static_cast<int>(eID) <= 63) --m_uiPlayerCount;
}

// Linux XP2 RVA 0x2b519d0
Instance* Manager::AllocateInstance(PlayerTypes eID) {
    const int id = static_cast<int>(eID);
    Instance* player = m_aIDToPlayer[id];
    if (player) return player;

    auto* allocated = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Manager.cpp",
        174, 51, 0) Instance(eID);

    std::size_t index = 0;
    for (; index < m_aAllocatedPlayers.size(); ++index) {
        if (!m_aAllocatedPlayers[index]) break;
    }
    if (index == m_aAllocatedPlayers.size())
        m_aAllocatedPlayers.push_back(PlayerPtr(allocated));
    else
        m_aAllocatedPlayers[index].reset(allocated);

    m_aIndexToPlayer[index] = allocated;
    m_aIDToPlayer[id] = allocated;
    m_aIDToIndex[id] = static_cast<int>(index);
    m_aIDToID[id] = eID;
    if (id <= 63) ++m_uiPlayerCount;

    if (allocated->GetComponentCount() == 0) {
        for (const auto& component : m_kPlayerComponentRegistry)
            allocated->AddComponent(component.m_kCreator());
    }
    if (allocated->GetAIComponentCount() == 0) {
        for (const auto& component : m_kAIPlayerComponentRegistry)
            allocated->AddComponent(component.m_kCreator());
    }
    return allocated;
}

// Linux XP2 RVA 0x2b51c10
void Manager::InitializeLists() {
    ClearLists();
    for (uint index = 0; index < static_cast<uint>(PlayerTypes::MAX_PLAYERS); ++index) {
        Instance* player = m_aIndexToPlayer[index];
        if (!player) continue;
        if (player->IsAlive()) {
            static_cast<GameCore::Player::List::base_type&>(m_aAlivePlayers).push_back(player);
            static_cast<GameCore::Player::IDList::base_type&>(m_aAlivePlayerIDs).push_back(player->GetID());
            if (player->IsMajor()) {
                static_cast<GameCore::Player::List::base_type&>(m_aAliveMajorCivs).push_back(player);
                static_cast<GameCore::Player::IDList::base_type&>(m_aAliveMajorCivIDs).push_back(player->GetID());
            } else if (player->IsBarbarian()) {
                static_cast<GameCore::Player::List::base_type&>(m_aAliveBarbarianCivs).push_back(player);
                static_cast<GameCore::Player::IDList::base_type&>(m_aAliveBarbarianCivIDs).push_back(player->GetID());
            } else if (player->IsFreeCities()) {
                static_cast<GameCore::Player::List::base_type&>(m_aAliveFreeCityCivs).push_back(player);
                static_cast<GameCore::Player::IDList::base_type&>(m_aAliveFreeCityCivIDs).push_back(player->GetID());
            } else {
                static_cast<GameCore::Player::List::base_type&>(m_aAliveMinorCivs).push_back(player);
                static_cast<GameCore::Player::IDList::base_type&>(m_aAliveMinorCivIDs).push_back(player->GetID());
            }
        }
        if (player->WasEverAlive()) {
            static_cast<GameCore::Player::List::base_type&>(m_aWasEverAlivePlayers).push_back(player);
            static_cast<GameCore::Player::IDList::base_type&>(m_aWasEverAlivePlayerIDs).push_back(player->GetID());
            if (player->IsMajor()) {
                static_cast<GameCore::Player::List::base_type&>(m_aWasEverAliveMajorCivs).push_back(player);
                static_cast<GameCore::Player::IDList::base_type&>(m_aWasEverAliveMajorCivIDs).push_back(player->GetID());
                const TeamTypes team = player->GetTeam();
                if (team != TeamTypes::NO_TEAM) EditTeamPlayers(team).push_back(player);
            } else if (!player->IsBarbarian() && !player->IsFreeCities()) {
                static_cast<GameCore::Player::List::base_type&>(m_aWasEverAliveMinorCivs).push_back(player);
            }
        }
    }
}

// Linux XP2 RVA 0x2b51ec0
void Manager::UninitializePlayer(PlayerTypes ePlayer) {
    if (ePlayer == PlayerTypes::NO_PLAYER) return;
    Instance* player = m_aIDToPlayer[static_cast<int>(ePlayer)];
    if (!player) return;
    player->Uninitialize();
    DeallocateInstance(ePlayer, player);
    InitializeLists();
    Reporting::Event::Send(Reporting::Event::Type(0x45cc4a59), static_cast<int>(ePlayer));
}

// Linux XP2 RVA 0x2b51180
Instance* Manager::InitializePlayer(const InitializationParameters& kParams) {
    if (!m_Initialized) return nullptr;
    Instance* player = AllocateInstance(kParams.m_ePlayer);
    if (!player) return nullptr;
    player->Initialize(kParams);
    InitializeLists();
    Map::Player::Visibility::Manager::GetInstance().InitializePlayer(player->GetID());
    Reporting::Event::Send(Reporting::Event::Type(0x237ddda8), static_cast<int>(kParams.m_ePlayer));
    return player;
}

// Linux XP2 RVA 0x2b529e0
Instance* Manager::GetScratchPlayer(bool bInitialize) {
    Instance* player = m_aIDToPlayer[static_cast<int>(PlayerTypes::SCRATCH_PLAYER)];
    if (!player || bInitialize) {
        InitializationParameters params;
        params.m_ePlayer = PlayerTypes::SCRATCH_PLAYER;
        params.m_bIsScratch = true;
        player = InitializePlayer(params);
    }
    return m_aIDToPlayer[static_cast<int>(PlayerTypes::SCRATCH_PLAYER)];
}

// Linux XP2 RVA 0x2b52a40
void Manager::ReleaseScratchPlayer() {
    if (m_aIDToPlayer[static_cast<int>(PlayerTypes::SCRATCH_PLAYER)])
        UninitializePlayer(PlayerTypes::SCRATCH_PLAYER);
}

// Linux XP2 RVA 0x2b52a60
bool Manager::SetAsHuman(PlayerTypes ePlayer) {
    if (!IsAlive(ePlayer) || GetPlayer(ePlayer).IsHuman()) return false;
    auto& config = Context::Globals::EditContext()->EditConfiguration().EditPlayerConfiguration(
        static_cast<uint>(ePlayer));
    config.SetAsHuman();
    Reporting::ConfigurationEvent::Send(
        Reporting::ConfigurationEvent::Type(0x6d134254, Configuration::Player::Key_SlotStatus), ePlayer,
        Context::Globals::EditContext()->EditConfiguration().EditRootValues());
    return false;
}

// Linux XP2 RVA 0x2b52af0
bool Manager::SetAsAI(PlayerTypes ePlayer) {
    if (!IsAlive(ePlayer) || !GetPlayer(ePlayer).IsHuman()) return false;
    auto& config = Context::Globals::EditContext()->EditConfiguration().EditPlayerConfiguration(
        static_cast<uint>(ePlayer));
    config.SetAsAI();
    Reporting::ConfigurationEvent::Send(
        Reporting::ConfigurationEvent::Type(0x6d134254, Configuration::Player::Key_SlotStatus), ePlayer,
        Context::Globals::EditContext()->EditConfiguration().EditRootValues());
    Processor::PlayerTypeChanged(ePlayer);
    return false;
}

// Linux XP2 RVA 0x2b52b80
void Manager::SetAsObserver(PlayerTypes ePlayer) {
    if (IsAlive(ePlayer) || !GetPlayer(ePlayer).IsHuman()) return;
    Context::Globals::EditConfiguration()->EditPlayerConfiguration(static_cast<uint>(ePlayer))
        .SetSlotStatus(static_cast<GameCore::SlotStatus>(4));
    Reporting::ConfigurationEvent::Send(
        Reporting::ConfigurationEvent::Type(0x6d134254, Configuration::Player::Key_SlotStatus), ePlayer,
        Context::Globals::EditContext()->EditConfiguration().EditRootValues());
    Processor::PlayerTypeChanged(ePlayer);
    if (Context::Globals::GetLocalPlayer() == ePlayer)
        SetLocalObserverTo(PlayerTypes::OBSERVER_ID);
}

// Linux XP2 RVA 0x2b52c30
bool Manager::SetLocalObserverTo(PlayerTypes ePlayer) {
    const PlayerTypes oldObserver = m_eLocalObserver;
    if (oldObserver != ePlayer) {
        m_eLocalObserver = ePlayer;
        Game::GetInstance().SwapVisibility(oldObserver);
    }
    return true;
}

// Linux XP2 RVA 0x2b52ca0
bool Manager::SetLocalPlayerAndObserver(PlayerTypes eLocalPlayer, PlayerTypes eLocalObserver,
                                         bool updateSlotStatus) {
    bool changed = false;
    if (m_eLocalPlayer != eLocalPlayer) {
        if (updateSlotStatus) {
            if (m_eLocalPlayer != PlayerTypes::NO_PLAYER) SetAsAI(m_eLocalPlayer);
            if (eLocalPlayer != PlayerTypes::NO_PLAYER) SetAsHuman(eLocalPlayer);
        }
        m_eLocalPlayer = eLocalPlayer;
        changed = true;
    }
    if (eLocalPlayer == PlayerTypes::NO_PLAYER) {
        if (m_eLocalObserver != eLocalObserver) {
            m_eLocalObserver = eLocalObserver;
            changed = true;
        }
    } else if (m_eLocalObserver != eLocalPlayer) {
        m_eLocalObserver = eLocalPlayer;
        changed = true;
    }
    if (changed) {
        if (!Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled())
            Reporting::Event::Send(Reporting::Event::Type(0xc0372152), static_cast<int>(m_eLocalPlayer));
        Game::GetInstance().RestoreVisibility();
    }
    return true;
}

// Linux XP2 RVA 0x2b51f50
void Manager::Meet(PlayerTypes ePlayer1, PlayerTypes ePlayer2,
                   const Map::Plot::Instance* pkPlot, ComponentID kViewingObject) {
    if (ePlayer1 == PlayerTypes::NO_PLAYER || ePlayer2 == PlayerTypes::NO_PLAYER) return;
    Instance& player1 = Context::Globals::GetPlayer(ePlayer1);
    Instance& player2 = Context::Globals::GetPlayer(ePlayer2);
    if (ePlayer1 == ePlayer2 || !player1.IsAlive() || !player2.IsAlive() ||
        player1.GetDiplomacy().HasMet(ePlayer2)) return;

    player1.EditDiplomacy().SetHasMet(ePlayer2);
    player2.EditDiplomacy().SetHasMet(ePlayer1);
    Unit::Placement::CompleteMovement(kViewingObject);

    if (player1.IsBarbarian() || player2.IsBarbarian()) {
        Reporting::Event::Send(Reporting::Event::Type(0x09a285e8), kViewingObject,
                               static_cast<int>(ePlayer1), static_cast<int>(ePlayer2));
        return;
    }

    const auto* configuration = Context::Globals::GetConfiguration();
    if (!configuration->IsAnyMultiplayer() || !player1.IsMajor() || !player2.IsMajor() ||
        player1.IsHuman() == player2.IsHuman()) {
        if (pkPlot) {
            Localization::String message;
            Localization::String summary;
            message = Localization::Lookup(player2.IsMajor()
                ? "LOC_NOTIFICATION_PLAYER_MET_MESSAGE_CIV"
                : "LOC_NOTIFICATION_PLAYER_MET_MESSAGE_CITY_STATE");
            summary = Localization::Lookup("LOC_NOTIFICATION_PLAYER_MET_SUMMARY");
            String::BasicA name(player2.IsMajor()
                ? player2.GetName()
                : Localization::Lookup("LOC_REPRESENTATIVE").toUTF8());
            summary << name.c_str();
            summary << player2.GetCivilizationDescription();
            Reporting::Notification::Send(ePlayer1, Reporting::Notification::Type(0x8953b839),
                                          pkPlot->GetLocation(), message, summary);

            message = Localization::Lookup(player1.IsMajor()
                ? "LOC_NOTIFICATION_PLAYER_MET_MESSAGE_CIV"
                : "LOC_NOTIFICATION_PLAYER_MET_MESSAGE_CITY_STATE");
            summary = Localization::Lookup("LOC_NOTIFICATION_PLAYER_MET_SUMMARY");
            name = player1.IsMajor()
                ? player1.GetName()
                : Localization::Lookup("LOC_REPRESENTATIVE").toUTF8();
            summary << name.c_str();
            summary << player1.GetCivilizationDescription();
            Reporting::Notification::Send(ePlayer2, Reporting::Notification::Type(0x8953b839),
                                          pkPlot->GetLocation(), message, summary);
        }
    }

    Reporting::Event::Send(Reporting::Event::Type(0x133d411c), kViewingObject,
                           static_cast<int>(ePlayer1), static_cast<int>(ePlayer2));
    if ((player1.IsMajor() && player2.GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) ||
        (player2.IsMajor() && player1.GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE)) {
        Reporting::Event::Send(Reporting::Event::Type(0x08b3bf96), kViewingObject,
                               static_cast<int>(ePlayer1), static_cast<int>(ePlayer2));
    }

    if (player1.IsMajor() && player2.IsMajor() && pkPlot) {
        Reporting::Event::Send(Reporting::Event::Type(0x892f171c), kViewingObject,
                               static_cast<int>(ePlayer1), static_cast<int>(ePlayer2));
        if (!Context::Globals::IsGenerating() && player1.IsHuman() != player2.IsHuman()) {
            const Instance& first = player1;
            const Instance& second = player2;
            const auto* firstCity = first.GetCities().FindClosest(pkPlot, false, PlayerTypes::NO_PLAYER);
            int firstDistance = 0x7fffffff;
            if (firstCity) {
                const auto* map = Context::Globals::GetMap();
                firstDistance = map->GetPlotDistance(firstCity->GetLocation(), pkPlot->GetLocation());
            }
            const auto* secondCity = second.GetCities().FindClosest(pkPlot, false, PlayerTypes::NO_PLAYER);
            int secondDistance = 0x7fffffff;
            if (secondCity) {
                const auto* map = Context::Globals::GetMap();
                secondDistance = map->GetPlotDistance(secondCity->GetLocation(), pkPlot->GetLocation());
            }

            PlotCoord hospitalityLocation;
            const int hospitalityDistance = Context::Globals::GetParameters()
                ->DIPLOMACY_FIRST_MEET_HOSPITALITY_DISTANCE();
            uint statementType = 0xd69a0de2;
            if (firstDistance <= hospitalityDistance && firstDistance < secondDistance) {
                hospitalityLocation = firstCity->GetLocation();
                statementType = 0x411e77e0;
            } else if (secondDistance <= hospitalityDistance) {
                hospitalityLocation = secondCity->GetLocation();
                statementType = 0x6c01793e;
            }
            const PlayerTypes fromPlayer = player1.IsHuman() ? ePlayer2 : ePlayer1;
            const PlayerTypes toPlayer = player1.IsHuman() ? ePlayer1 : ePlayer2;
            auto* statement = GameCore::Diplomacy::Statement::FirstMeeting::Create(
                GameCore::Diplomacy::Statement::Types::Type(statementType), fromPlayer, toPlayer);
            statement->SetHospitalityCityLocation(hospitalityLocation);
            GameCore::Diplomacy::Manager::RequestSession(statement);
        }
    }
    Context::Globals::GetGame()->GetSignals().OnPlayersMet.Dispatch(&player1, &player2);
}

// Linux XP2 RVA 0x2b52e70
const PropertyValue* Manager::FindProperty(PlayerTypes ePlayer, PropertyKey kKey) const {
    const Instance* player = GetValidPlayer(ePlayer);
    if (player) return player->GetDynamicProperties().FindVariant(kKey);
    return FindDefaultProperty(kKey);
}

// Linux XP2 RVA 0x2b52eb0
const PropertyValue* Manager::FindDefaultProperty(PropertyKey kKey) const {
    return m_kDefaultProperties.FindVariant(kKey);
}

// Linux XP2 RVA 0x2b52ec0
const PropertyValue* Manager::FindProperty(PlayerTypes ePlayer, PropertyKey kSection,
                                            PropertyKey kKey) const {
    if (const Instance* player = GetValidPlayer(ePlayer)) {
        const auto* section = player->GetDynamicProperties().FindVariant(kSection);
        if (section) {
            const auto* properties = static_cast<const Data::TypedVariantKeyedContainer*>(*section);
            if (properties) return properties->FindVariant(kKey);
        }
    }
    return FindDefaultProperty(kSection, kKey);
}

// Linux XP2 RVA 0x2b52f20
const PropertyValue* Manager::FindDefaultProperty(PropertyKey kSection, PropertyKey kKey) const {
    const auto* section = m_kDefaultProperties.FindVariant(kSection);
    if (!section) return nullptr;
    const auto* properties = static_cast<const Data::TypedVariantKeyedContainer*>(*section);
    return properties ? properties->FindVariant(kKey) : nullptr;
}

// Linux XP2 RVA 0x2b52f60
const PropertyValue& Manager::GetProperty(PlayerTypes ePlayer, PropertyKey kKey) const {
    const PropertyValue* value = FindProperty(ePlayer, kKey);
    return value ? *value : ms_kEmptyValue;
}

// Linux XP2 RVA 0x2b52f80
const PropertyValue& Manager::GetProperty(PlayerTypes ePlayer, PropertyKey kSection,
                                           PropertyKey kKey) const {
    const PropertyValue* value = FindProperty(ePlayer, kSection, kKey);
    return value ? *value : ms_kEmptyValue;
}

// Linux XP2 RVA 0x2b52fa0
const PropertyValue& Manager::GetDefaultProperty(PropertyKey kKey) const {
    const PropertyValue* value = FindDefaultProperty(kKey);
    return value ? *value : ms_kEmptyValue;
}

// Linux XP2 RVA 0x2b52fc0
const PropertyValue& Manager::GetDefaultProperty(PropertyKey kSection, PropertyKey kKey) const {
    const PropertyValue* value = FindDefaultProperty(kSection, kKey);
    return value ? *value : ms_kEmptyValue;
}

// Linux XP2 RVA 0x2b52ff0
uint Manager::RegisterComponent(const char* pszComponentName, CreateComponentFunc kFunc) {
    if (!pszComponentName) return static_cast<uint>(-1);
    const uint id = Utilities::MakeHash(pszComponentName);
    auto found = m_kPlayerComponentRegistry.begin();
    uint index = 0;
    while (found != m_kPlayerComponentRegistry.end()) {
        if (found->m_uiID == id) {
            found->m_uiID = id;
            found->m_szID = pszComponentName;
            found->m_kCreator = kFunc;
            return index;
        }
        ++found;
        ++index;
    }
    PlayerComponentEntry entry;
    entry.m_uiID = id;
    entry.m_szID = pszComponentName;
    entry.m_kCreator = kFunc;
    index = static_cast<uint>(m_kPlayerComponentRegistry.size());
    m_kPlayerComponentRegistry.push_back(std::move(entry));
    return index;
}

// Linux XP2 RVA 0x2b53120
uint Manager::RegisterAIComponent(const char* pszComponentName, CreateAIComponentFunc kFunc) {
    if (!pszComponentName) return static_cast<uint>(-1);
    const uint id = Utilities::MakeHash(pszComponentName);
    auto found = m_kAIPlayerComponentRegistry.begin();
    uint index = 0;
    while (found != m_kAIPlayerComponentRegistry.end()) {
        if (found->m_uiID == id) {
            found->m_uiID = id;
            found->m_szID = pszComponentName;
            found->m_kCreator = kFunc;
            return index;
        }
        ++found;
        ++index;
    }
    AIPlayerComponentEntry entry;
    entry.m_uiID = id;
    entry.m_szID = pszComponentName;
    entry.m_kCreator = kFunc;
    index = static_cast<uint>(m_kAIPlayerComponentRegistry.size());
    m_kAIPlayerComponentRegistry.push_back(std::move(entry));
    return index;
}

static Manager* ms_pkInstance;

// Linux XP2 RVA 0x2b51640
Manager::~Manager() {
    if (ms_pkInstance == this) ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x1fcc1b0
Instance & Manager::GetPlayer(PlayerTypes ePlayer) {
    return *m_aIDToPlayer[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x256d6a0
const Instance & Manager::GetPlayer(PlayerTypes ePlayer) const {
    return *m_aIDToPlayer[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x2423430
Instance & Manager::EditPlayer(PlayerTypes ePlayer) {
    return *m_aIDToPlayer[static_cast<int>(ePlayer)];
}

// Linux XP2 RVA 0x2003940
const Instance * Manager::GetValidPlayer(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}

// Linux XP2 RVA 0x2427d30
Instance * Manager::EditValidPlayer(PlayerTypes ePlayer) {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}

// Linux XP2 RVA 0x2004680
const int * Manager::GetPlayerToIndex() const {
    return m_aIDToIndex.data();
}

// Linux XP2 RVA 0x27aa4e0
const PlayerTypes * Manager::GetPlayerToID() const {
    return m_aIDToID.data();
}

// Linux XP2 RVA 0x2005000
bool Manager::IsValidRange(PlayerTypes ePlayer) const {
    return static_cast<uint>(ePlayer) < static_cast<uint>(PlayerTypes::MAX_PLAYER_ID);
}

// Linux XP2 RVA 0x2004fc0
bool Manager::IsValid(PlayerTypes ePlayer) const {
    return IsValidRange(ePlayer) && m_aIDToIndex[static_cast<int>(ePlayer)] != -1;
}

// Linux XP2 RVA 0x2b51f30
List & Manager::EditTeamPlayers(TeamTypes eTeam) {
    return m_aTeamPlayersMap[eTeam];
}

// Linux XP2 RVA 0x2b52940
const List * Manager::GetTeamPlayers(TeamTypes eTeam) const {
    const auto it = m_aTeamPlayersMap.find(eTeam);
    if (it != m_aTeamPlayersMap.end()) return &it->second;
    return nullptr;
}

// Linux XP2 RVA 0x2b529b0
TeamTypes Manager::GetListTeamID(const List * teamMembers) const {
    return teamMembers && !teamMembers->empty() ? teamMembers->front()->GetTeam() : TeamTypes(-1);
}

// Linux XP2 RVA 0x2b52c60
bool Manager::SetLocalPlayerToObserver() {
    if (m_eLocalPlayer != PlayerTypes::NO_PLAYER) SetAsAI(m_eLocalPlayer);
    return true;
}

// Linux XP2 RVA 0x2b52c80
bool Manager::SetLocalPlayerTo(PlayerTypes ePlayer) {
    SetLocalPlayerAndObserver(ePlayer, m_eLocalObserver, false);
    return true;
}

// Linux XP2 RVA 0x2b52d60
void Manager::InitializeLocalPlayer(PlayerTypes ePlayer) {
    m_eLocalPlayer = ePlayer;
    m_eLocalObserver = ePlayer == PlayerTypes::NO_PLAYER ? PlayerTypes::OBSERVER_ID : ePlayer;
}

// Linux XP2 RVA 0x2b52d90
PlayerTypes Manager::GetFirstTurnActiveHuman() const {
    for (const auto* player : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (player->IsHuman() && player->IsTurnActive()) return player->GetID();
    }
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2b52fe0
Manager::PropertyMap & Manager::EditDefaultProperties() {
    return m_kDefaultProperties;
}

// Linux XP2 RVA 0x2b53260
Manager & Manager::GetInstance() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b53270
const Manager & Manager::Get() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b53280
Manager & Manager::EditInstance() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b53290
Manager & Manager::Edit() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b532a0
bool Manager::HasInstance() {
    return ms_pkInstance != nullptr;
}

// Linux XP2 RVA 0x2b532b0
void Manager::SetInstance(Manager * pkInstance) {
    if (ms_pkInstance == pkInstance) return;
    delete ms_pkInstance;
    ms_pkInstance = pkInstance;
}

// Linux XP2 RVA 0x2b52740
bool Manager::IsAlive(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsAlive();
}

// Linux XP2 RVA 0x2b52780
bool Manager::WasEverAlive(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).WasEverAlive();
}

// Linux XP2 RVA 0x2b527c0
bool Manager::IsBarbarian(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsBarbarian();
}

// Linux XP2 RVA 0x2b52800
bool Manager::IsFreeCities(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsFreeCities();
}

// Linux XP2 RVA 0x2b52840
bool Manager::IsMajor(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsMajor();
}

// Linux XP2 RVA 0x2b52880
bool Manager::IsMinor(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsMinor();
}

// Linux XP2 RVA 0x2b528c0
bool Manager::IsHuman(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsHuman();
}

// Linux XP2 RVA 0x2b52900
bool Manager::IsAI(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsAI();
}

// Linux XP2 RVA 0x206e200
int Manager::GetAliveMajorsCount() const {
    return static_cast<int>(m_aAliveMajorCivs.size());
}

// Linux XP2 RVA 0x20b9e00
int Manager::GetWasEverAliveCount() const {
    return static_cast<int>(m_aWasEverAlivePlayerIDs.size());
}

// Linux XP2 RVA 0x20e0680
int Manager::GetAliveMinorsCount() const {
    return static_cast<int>(m_aAliveMinorCivs.size());
}

// Linux XP2 RVA 0x2118ef0
int Manager::GetWasEverAliveMajorsCount() const {
    return static_cast<int>(m_aWasEverAliveMajorCivs.size());
}

// Linux XP2 RVA 0x2425460
int Manager::GetWasEverAliveMinorsCount() const {
    return static_cast<int>(m_aWasEverAliveMinorCivs.size());
}

// Linux XP2 RVA 0x2cdbbf0
int Manager::GetAliveBarbariansCount() const {
    return static_cast<int>(m_aAliveBarbarianCivs.size());
}

} // namespace GameCore::Player
