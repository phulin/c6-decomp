#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/AiEvent.hpp"
#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "Platform/Memory.hpp"
#include "String/BasicT.inl"

#include <algorithm>

namespace GameCore::AI {
extern AiEvent AI_EVENT_FOUNDED_RELIGION;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a15ff0
void Religion::Reset() {
    m_kReligions.edit().clear();
    m_iMinimumFaithForNextPantheon = Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->RELIGION_PANTHEON_MIN_FAITH());
    m_nextPantheonFounder = -1;
}

// Linux XP2 RVA 0x2a16060
void Religion::Uninitialize() {
    m_kReligions.edit().clear();
    m_nextPantheonFounder = -1;
    m_iMinimumFaithForNextPantheon = 0x7fffffff;
}

// Linux XP2 RVA 0x2a16e70
bool Religion::HasBeenFounded(ReligionTypes type) const {
    auto religion = m_kReligions.get().begin();
    while (religion != m_kReligions.get().end()) {
        if (religion->m_eReligion == type) return true;
        ++religion;
    }
    return false;
}

uint Religion::ms_uiComponentIndex = ~0u;
uint Religion::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a15cf0
Religion * Religion::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Game_Religion.cpp",
        252, 51, 0) Religion();
}

// Linux XP2 RVA 0x2a15d60
Religion::Religion()
    : m_syncArchive(*this, AutoVariableString("Game::Religion"), AutoVariable::GetSyncManager()),
      m_kReligions(AutoVariableString("m_kReligions"), m_syncArchive),
      m_iMinimumFaithForNextPantheon(AutoVariableString("m_iMinimumFaithForNextPantheon"), m_syncArchive, 0x7fffffff, false),
      m_nextPantheonFounder(AutoVariableString("m_nextPantheonFounder"), m_syncArchive, -1, false) {
    Player::ComponentID componentID(PlayerTypes(-1), 0, Player::ComponentID::GAME_RELIGION);
    m_syncArchive.SetID(componentID.GetBits());
}

// Linux XP2 RVA 0x2a15f30
// Linux XP2 RVA 0x2a15f80
Religion::~Religion() = default;

// Linux XP2 RVA 0x2a15fa0
void Religion::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
    Religion::Reset();
    const char * header = "Game Turn, Player, Action, Belief, City";
    Context::Globals::GetLogging()->SetLogFileName(0xe0537466u, L"Game_Religion.csv", 0, header);
    Context::Globals::GetLogging()->SetTypeEnabled(0xe0537466u, true);
}

// Linux XP2 RVA 0x2a16230
void Religion::FoundPantheon(PlayerTypes ePlayer, BeliefTypes eBelief) {
    const auto beliefIndex = Types::GetIndex(eBelief);
    if (ePlayer == PlayerTypes(-1) || beliefIndex == BeliefTypes(-1) ||
        IsInSomePantheon(static_cast<BeliefTypes>(beliefIndex))) return;

    auto & player = Context::Globals::EditPlayer(ePlayer);
    if (player.GetReligion().GetPantheon() != BeliefTypes(-1)) return;

    const auto belief = static_cast<BeliefTypes>(beliefIndex);
    player.EditReligion().SetPantheon(belief);
    auto * game = Context::Globals::GetGame();
    game->GetSignals().OnBeliefAddedToPantheon.Dispatch(ePlayer, ReligionTypes(0), belief);

    player.EditReligion().ChangeFaithBalance(-GetMinimumFaithNextPantheon());

    auto * signals = &game->GetSignals();
    auto & cities = player.EditCities();
    auto city = decltype(cities.Begin())();
    city = cities.Begin();
    while (city != cities.End()) {
        signals->OnCityChangesPantheon.Dispatch(&*city, BeliefTypes(-1), belief);
        city++;
    }

    Reporting::Event::Send(Reporting::Event::Type(0x565abe26u), static_cast<int>(ePlayer), static_cast<int>(belief));
    game->GetSignals().OnPantheonFounded.Dispatch(ePlayer, belief);
    if (auto * log = Context::Globals::GetLogging()->GetLogFile(0xe0537466u)) {
        if (log->IsEnabled()) {
            const auto * definition = Definitions::GetBeliefDefinitions().At(static_cast<std::uint32_t>(beliefIndex));
            if (definition) {
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                log->Message("%d, %d, Found Pantheon, %s, N/A", turn, ePlayer,
                    definition->GetBeliefType());
            }
        }
    }
    UpdatePlayerCities(ePlayer);
}

// Linux XP2 RVA 0x2a16480
bool Religion::IsInSomePantheon(BeliefTypes eBelief) const {
    const auto & players = Player::Manager::GetInstance().GetWasEverAlive();
    for (const auto * player : players) {
        const auto pantheon = player->GetReligion().GetPantheon();
        if (pantheon == eBelief) return pantheon != BeliefTypes(-1);
    }
    return false;
}

// Linux XP2 RVA 0x2a164f0
void Religion::UpdatePlayerCities(PlayerTypes ePlayer) {
    auto * log = Context::Globals::GetLogging()->GetLogFile(0xe0537466u);
    auto & player = Context::Globals::GetPlayer(ePlayer);
    auto city = player.GetCities().Begin();
    while (city != player.GetCities().End()) {
        const Reporting::Event::Type event(0x51c84cbau);
        const auto componentID = city.operator->()->GetComponentID();
        Reporting::Event::Send(event, componentID, 0);
        if (log && log->IsEnabled()) {
            const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
            log->Message("%d, %d, Adopt Pantheon, N/A, %s", turn, ePlayer,
                city.operator->()->GetName());
        }
        ++city;
    }
}

// Linux XP2 RVA 0x2a16650
void Religion::FoundReligion(PlayerTypes ePlayer, ReligionTypes eReligion, const char * szCustomName) {
    const auto religionIndex = Types::GetIndex(eReligion);
    if (ePlayer == PlayerTypes(-1) || religionIndex == ReligionTypes(-1)) return;

    auto & player = Context::Globals::GetPlayer(ePlayer);
    auto * game = Context::Globals::GetGame();
    if (player.GetReligion().HasCreatedReligion()) return;

    const auto * holyCity = player.GetReligion().GetHolyCity();
    ReligionData data;
    data.m_eFounder = ePlayer;
    data.m_eReligion = static_cast<ReligionTypes>(religionIndex);
    if (holyCity) data.m_kHolyCityCoord = holyCity->GetLocation();
    if (szCustomName) {
        String::Basic customName(szCustomName);
        data.SetCustomName(customName);
    }
    data.m_iTurnFounded = game->GetCurrentGameTurn();
    m_kReligions.edit().push_back(data);

    auto & cities = player.EditCities();
    for (auto city = cities.Begin(); city != cities.End(); ++city) {
        auto * instance = city.operator->();
        if (instance->GetReligion().HasHolySite()) instance->EditReligion().DoReligionFounded(data.m_eReligion);
    }

    Reporting::Event::Send(Reporting::Event::Type(0x314df199u), static_cast<int>(ePlayer),
        static_cast<int>(data.m_eReligion));
    game->GetSignals().OnReligionFounded.Dispatch(ePlayer, data.m_eReligion);
    player.GetSignals().OnAiUnitEvent.Dispatch(AI::AI_EVENT_FOUNDED_RELIGION, nullptr);
    if (auto * log = Context::Globals::GetLogging()->GetLogFile(0xe0537466u)) {
        if (log->IsEnabled()) {
            const int turn = game->GetCurrentGameTurn();
            const auto * definition = Definitions::GetReligionDefinitions().At(static_cast<std::uint32_t>(religionIndex));
            if (definition) {
                log->Message("%d, %d, Found Religion, %s, N/A", turn, ePlayer,
                    definition->GetReligionType());
            }
        }
    }
}

// Linux XP2 RVA 0x2a16910
void Religion::AddBelief(PlayerTypes ePlayer, BeliefTypes eBelief) {
    const auto beliefIndex = Types::GetIndex(eBelief);
    if (beliefIndex == BeliefTypes(-1)) return;
    auto & player = Context::Globals::GetPlayer(ePlayer);
    auto * religion = GetReligionCreatedByPlayer(ePlayer);
    if (!religion || religion->HasBelief(static_cast<BeliefTypes>(beliefIndex))) return;

    religion->m_Beliefs.push_back(beliefIndex);
    auto * game = Context::Globals::GetGame();
    game->GetSignals().OnBeliefAddedToReligion.Dispatch(ePlayer, religion->m_eReligion, beliefIndex);
    Reporting::Event::Send(Reporting::Event::Type(0x486d648eu), static_cast<int>(ePlayer),
        static_cast<int>(beliefIndex));
    if (auto * log = Context::Globals::GetLogging()->GetLogFile(0xe0537466u)) {
        if (log->IsEnabled()) {
            const int turn = game->GetCurrentGameTurn();
            const auto name = religion->GetName();
            const char * religionName = name.c_str();
            const auto * definition = Definitions::GetBeliefDefinitions().At(static_cast<std::uint32_t>(beliefIndex));
            if (definition) {
                log->Message("%d, %d, Add belief to %s, %s, N/A", turn, ePlayer,
                    religionName, definition->GetBeliefType());
            }
        }
    }
    UpdateCitiesInReligion(religion->m_eReligion);
    player.GetSignals().OnAiUnitEvent.Dispatch(AI::AI_EVENT_FOUNDED_RELIGION, nullptr);
}

// Linux XP2 RVA 0x2a16ab0
ReligionData * Religion::GetReligionCreatedByPlayer(PlayerTypes ePlayer) {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto & religion = m_kReligions.edit().at(i);
        if (religion.m_eFounder == ePlayer) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a16b20
void Religion::UpdateCitiesInReligion(ReligionTypes eReligion) {
    auto * log = Context::Globals::GetLogging()->GetLogFile(0xe0537466u);
    const auto & players = Player::Manager::GetInstance().GetAlive();
    auto player = players.begin();
    const auto playerEnd = players.end();
    while (player != playerEnd) {
        auto * currentPlayer = *player;
        auto city = currentPlayer->GetCities().Begin();
        while (city != currentPlayer->GetCities().End()) {
            const Reporting::Event::Type event(0x51c84cbau);
            const auto componentID = city.operator->()->GetComponentID();
            Reporting::Event::Send(event, componentID, static_cast<int>(eReligion));
            if (log && log->IsEnabled()) {
                const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
                log->Message("%d, %d, Adopt Religion, N/A, %s", turn, currentPlayer->GetID(),
                    city.operator->()->GetName());
            }
            ++city;
        }
        ++player;
    }
}

// Linux XP2 RVA 0x2a16cc0
void Religion::AddBuilding(ReligionTypes eReligion, BuildingTypes eBuilding) {
    if (auto * religion = GetReligion(eReligion)) religion->m_BuildingsEnabled.push_back(eBuilding);
}

// Linux XP2 RVA 0x2a16d60
void Religion::AddUnit(ReligionTypes eReligion, UnitTypes eUnit) {
    if (auto * religion = GetReligion(eReligion)) religion->m_UnitsEnabled.push_back(eUnit);
}

// Linux XP2 RVA 0x2a16ed0
bool Religion::HasBeliefEachType(ReligionTypes, PlayerTypes ePlayer) const {
    const auto & classes = Definitions::GetBeliefClassDefinitions();
    const int earned = Context::Globals::GetPlayer(ePlayer).GetReligion().GetNumBeliefsEarned();
    return earned + 1 >= static_cast<int>(classes.GetCount());
}

// Linux XP2 RVA 0x2a16f10
bool Religion::IsInSomeReligion(BeliefTypes eBelief) const {
    const auto & religions = m_kReligions.get();
    for (const auto & religion : religions)
        for (const auto belief : religion.m_Beliefs)
            if (belief == eBelief) return true;
    return false;
}

// Linux XP2 RVA 0x2a16fa0
bool Religion::IsNewTypeForReligion(BeliefTypes eBelief, ReligionTypes eReligion) const {
    const auto * belief = Definitions::GetBeliefDefinitions().At(static_cast<std::uint32_t>(eBelief));
    if (!belief) return false;
    return !HasBeliefOfClass(belief->GetBeliefClassTypeHash(), eReligion);
}

// Linux XP2 RVA 0x2a16fe0
bool Religion::HasBeliefOfClass(unsigned int uiClassHash, ReligionTypes eReligion) const {
    const auto & definitions = Definitions::GetBeliefDefinitions();
    auto religion = m_kReligions.get().begin();
    while (religion != m_kReligions.get().end()) {
        if (religion->m_eReligion != eReligion) {
            ++religion;
            continue;
        }
        auto beliefIndex = religion->m_Beliefs.begin();
        while (beliefIndex != religion->m_Beliefs.end()) {
            const auto * belief = definitions.At(static_cast<std::uint32_t>(*beliefIndex));
            if (belief && belief->GetBeliefClassTypeHash() == uiClassHash) return true;
            ++beliefIndex;
        }
        ++religion;
    }
    return false;
}

// Linux XP2 RVA 0x2a171f0
bool Religion::IsEnabledByThisReligion(ReligionTypes eReligion, BuildingTypes eBuilding) const {
    for (const auto & religion : m_kReligions.get()) {
        if (religion.m_eReligion == eReligion &&
            std::find(religion.m_BuildingsEnabled.begin(), religion.m_BuildingsEnabled.end(), eBuilding) !=
                religion.m_BuildingsEnabled.end()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a17290
bool Religion::IsEnabledByThisReligion(ReligionTypes eReligion, UnitTypes eUnit) const {
    for (const auto & religion : m_kReligions.get()) {
        if (religion.m_eReligion == eReligion &&
            std::find(religion.m_UnitsEnabled.begin(), religion.m_UnitsEnabled.end(), eUnit) !=
                religion.m_UnitsEnabled.end()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a17330
void Religion::UpdateNextReligionForCities() {
    const auto & players = Player::Manager::GetInstance().GetAlive();
    for (auto * player : players) {
        auto & cities = player->EditCities();
        for (auto city = cities.Begin(); city != cities.End(); ++city) {
            city.operator->()->EditReligion().RecomputeNextReligion();
        }
    }
}

// Linux XP2 RVA 0x2a173f0
void Religion::MarkNearbyCitiesDirty(PlotCoord kLocation) {
    const int distance = Context::Globals::GetParameters()->RELIGION_SPREAD_ADJACENT_CITY_DISTANCE();
    const auto & map = Map::Get();
    const auto & players = Player::Manager::GetInstance().GetAlive();
    for (auto * player : players) {
        auto & cities = player->EditCities();
        for (auto city = cities.Begin(); city != cities.End(); ++city) {
            if (map.GetPlotDistance(kLocation, city.operator->()->GetLocation()) < distance + distance)
                city.operator->()->EditReligion().SetNextReligionDirty();
        }
    }
}

// Linux XP2 RVA 0x2b627b0
bool Religion::CanFoundPantheonThisTurn(PlayerTypes player) const {
    return m_nextPantheonFounder == static_cast<int>(player);
}

// Linux XP2 RVA 0x2a170a0
bool Religion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    const auto& classes = GameCore::Definitions::GetBeliefClassDefinitions();
    const auto* belief = GameCore::Definitions::GetBeliefDefinitions().At(std::uint32_t(eBelief));
    if (!belief) return false;
    const auto count = GetNumBeliefsOfClass(belief->GetBeliefClassTypeHash(), eReligion);
    const auto index = belief->GetBeliefClassTypeReference()->GetCollectionIndex();
    return count >= classes.At(index)->GetMaxInReligion();
}

// Linux XP2 RVA 0x2a15c30
const GameCore::Game::Religion & Religion::Get() {
    return *static_cast<const Religion*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a15c50
GameCore::Game::Religion & Religion::Edit() {
    return *static_cast<Religion*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a15c70
void Religion::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2a16cf0
GameCore::Game::ReligionData * Religion::GetReligion(GameCore::ReligionTypes eReligion) {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto& religion = m_kReligions.edit().at(i);
        if (religion.m_eReligion == eReligion) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a16e00
const GameCore::Game::ReligionData * Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes ePlayer) const {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto& religion = m_kReligions.get().at(i);
        if (religion.m_eFounder == ePlayer) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a16d90
const GameCore::Game::ReligionData * Religion::GetReligion(GameCore::ReligionTypes eReligion) const {
    for (uint i = 0; i < m_kReligions.get().size(); ++i) {
        auto& religion = m_kReligions.get().at(i);
        if (religion.m_eReligion == eReligion) return &religion;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20a0df0
const GameCore::Game::ReligionList & Religion::GetReligions() const {
    return m_kReligions.get();
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2767400
int GameCore::Game::Religion::GetMinimumFaithNextPantheon() const { return m_iMinimumFaithForNextPantheon.get(); }

namespace GameCore::Game {

// Linux XP2 RVA 0x2a160c0
void Religion::DoTurn() {
    const int previous = m_nextPantheonFounder.get();
    m_nextPantheonFounder = -1;
    FixedPoint best(0);
    const auto& players = Player::Manager::GetInstance().GetAliveMajors();
    auto player = players.begin();
    const auto end = players.end();
    while (player != end) {
        const auto& religion = (*player)->GetReligion();
        if (religion.HasCreatedPantheon() || static_cast<int>((*player)->GetID()) == previous) {
            ++player;
            continue;
        }
        const auto faith = religion.GetFaithBalance();
        if (m_nextPantheonFounder == -1 || faith > best) {
            m_nextPantheonFounder = static_cast<int>((*player)->GetID());
            best = faith;
        }
        ++player;
    }
    if (m_nextPantheonFounder == -1 && previous != -1 &&
        !Context::Globals::GetPlayer(static_cast<PlayerTypes>(previous)).GetReligion().HasCreatedPantheon())
        m_nextPantheonFounder = previous;
}

// Linux XP2 RVA 0x2a17120
int Religion::GetNumBeliefsOfClass(unsigned hash, ReligionTypes type) const {
    const auto& definitions = Definitions::GetBeliefDefinitions();
    int count = 0;
    auto row = m_kReligions.get().begin();
    while (row != m_kReligions.get().end()) {
        if (row->m_eReligion == type) {
            for (auto index : row->m_Beliefs) {
                const auto* belief = definitions.At(static_cast<unsigned>(index));
                if (belief && belief->GetBeliefClassTypeHash() == hash) ++count;
            }
        }
        ++row;
    }
    return count;
}

} // namespace GameCore::Game
