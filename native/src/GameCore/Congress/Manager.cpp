#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/Discussion.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Types/Vector.inl"
#include <algorithm>
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"

namespace GameCore::Congress {

template<class T>
using TargetVector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

template<class T>
void Manager::GetPossibleResolutionTargets(PlayerTypes player, ResolutionTypes type, TargetVector<T>& output) const {
    const auto id = Types::GetIndex(type);
    const auto& entries = m_Resolutions.get();
    const auto it = std::find_if(entries.begin(), entries.end(),
        [id](const Resolution& entry) { return entry.GetResolutionType() == id; });
    if (it != entries.end() && it) it->GetResolutionTargets(player, output);
}

template<class T>
void Manager::GetPossibleResolutionTargetsForUI(PlayerTypes player, ResolutionTypes type, TargetVector<T>& output) const {
    const auto id = Types::GetIndex(type);
    const auto& entries = m_Resolutions.get();
    const auto it = std::find_if(entries.begin(), entries.end(),
        [id](const Resolution& entry) { return entry.GetResolutionType() == id; });
    if (it != entries.end() && it) it->GetResolutionTargetsForUI(player, output);
}

template<class T>
bool Manager::SubmitResolutionDecision(PlayerTypes player, ResolutionTypes type, const T& choice, int option) {
    const auto id = Types::GetIndex(type);
    const auto begin = m_Resolutions.edit().begin();
    const auto end = m_Resolutions.edit().end();
    const auto it = std::find_if(begin, end,
        [id](const Resolution& entry) { return entry.GetResolutionType() == id; });
    if (it == m_Resolutions.edit().end() || !it || choice < T{}) return false;
    const auto& target = choice;
    it->SubmitTargetAndOption(player, target, option);
    it->LogOptionsChosen(player, option, static_cast<int>(target));
    return true;
}

template<class T>
bool Manager::SubmitResolutionDecisionFromUi(PlayerTypes player, ResolutionTypes type, const T& choice, int option) {
    const auto id = Types::GetIndex(type);
    const auto begin = m_Resolutions.edit().begin();
    const auto end = m_Resolutions.edit().end();
    const auto it = std::find_if(begin, end,
        [id](const Resolution& entry) { return entry.GetResolutionType() == id; });
    Resolution* actualResolution = it == m_Resolutions.edit().end() ? nullptr : it;
    if (actualResolution && choice >= T{}) {
        TargetVector<T> possibleTargets;
        actualResolution->GetResolutionTargets(player, possibleTargets);
        if (choice < static_cast<T>(possibleTargets.size())) {
            const T actualTarget = possibleTargets[static_cast<std::underlying_type_t<T>>(choice)];
            actualResolution->SubmitTargetAndOption(player, actualTarget, option);
            actualResolution->LogOptionsChosen(player, option, static_cast<int>(actualTarget));
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x204b880
template void Manager::GetPossibleResolutionTargets<DistrictTypes>(PlayerTypes, ResolutionTypes, TargetVector<DistrictTypes>&) const;

// Linux XP2 RVA 0x204bf20
template void Manager::GetPossibleResolutionTargets<FeatureTypes>(PlayerTypes, ResolutionTypes, TargetVector<FeatureTypes>&) const;

// Linux XP2 RVA 0x204c4b0
template void Manager::GetPossibleResolutionTargets<GovernmentTypes>(PlayerTypes, ResolutionTypes, TargetVector<GovernmentTypes>&) const;

// Linux XP2 RVA 0x204c760
template void Manager::GetPossibleResolutionTargets<GreatPersonClassTypes>(PlayerTypes, ResolutionTypes, TargetVector<GreatPersonClassTypes>&) const;

// Linux XP2 RVA 0x204cd20
template void Manager::GetPossibleResolutionTargets<GreatWorkObjectTypes>(PlayerTypes, ResolutionTypes, TargetVector<GreatWorkObjectTypes>&) const;

// Linux XP2 RVA 0x204d2e0
template void Manager::GetPossibleResolutionTargets<MinorCivBonusTypes>(PlayerTypes, ResolutionTypes, TargetVector<MinorCivBonusTypes>&) const;

// Linux XP2 RVA 0x204d870
template void Manager::GetPossibleResolutionTargets<PlayerTypes>(PlayerTypes, ResolutionTypes, TargetVector<PlayerTypes>&) const;

// Linux XP2 RVA 0x204ddc0
template void Manager::GetPossibleResolutionTargets<PolicyTypes>(PlayerTypes, ResolutionTypes, TargetVector<PolicyTypes>&) const;

// Linux XP2 RVA 0x204e070
template void Manager::GetPossibleResolutionTargets<ProjectTypes>(PlayerTypes, ResolutionTypes, TargetVector<ProjectTypes>&) const;

// Linux XP2 RVA 0x204e630
template void Manager::GetPossibleResolutionTargets<ReligionTypes>(PlayerTypes, ResolutionTypes, TargetVector<ReligionTypes>&) const;

// Linux XP2 RVA 0x204ebf0
template void Manager::GetPossibleResolutionTargets<ResourceTypes>(PlayerTypes, ResolutionTypes, TargetVector<ResourceTypes>&) const;

// Linux XP2 RVA 0x204f1b0
template void Manager::GetPossibleResolutionTargets<YieldTypes>(PlayerTypes, ResolutionTypes, TargetVector<YieldTypes>&) const;

// Linux XP2 RVA 0x204f770
template void Manager::GetPossibleResolutionTargets<UnitPromotionClassTypes>(PlayerTypes, ResolutionTypes, TargetVector<UnitPromotionClassTypes>&) const;

// Linux XP2 RVA 0x204fe50
template void Manager::GetPossibleResolutionTargets<BuildingTypes>(PlayerTypes, ResolutionTypes, TargetVector<BuildingTypes>&) const;

// Linux XP2 RVA 0x2050310
template void Manager::GetPossibleResolutionTargets<GovernorTypes>(PlayerTypes, ResolutionTypes, TargetVector<GovernorTypes>&) const;

// Linux XP2 RVA 0x20508d0
template void Manager::GetPossibleResolutionTargets<UnitOperationTypes>(PlayerTypes, ResolutionTypes, TargetVector<UnitOperationTypes>&) const;

// Linux XP2 RVA 0x204b950
template bool Manager::SubmitResolutionDecision<DistrictTypes>(PlayerTypes, ResolutionTypes, const DistrictTypes&, int);

// Linux XP2 RVA 0x204bff0
template bool Manager::SubmitResolutionDecision<FeatureTypes>(PlayerTypes, ResolutionTypes, const FeatureTypes&, int);

// Linux XP2 RVA 0x204c580
template bool Manager::SubmitResolutionDecision<GovernmentTypes>(PlayerTypes, ResolutionTypes, const GovernmentTypes&, int);

// Linux XP2 RVA 0x204c830
template bool Manager::SubmitResolutionDecision<GreatPersonClassTypes>(PlayerTypes, ResolutionTypes, const GreatPersonClassTypes&, int);

// Linux XP2 RVA 0x204cdf0
template bool Manager::SubmitResolutionDecision<GreatWorkObjectTypes>(PlayerTypes, ResolutionTypes, const GreatWorkObjectTypes&, int);

// Linux XP2 RVA 0x204d3b0
template bool Manager::SubmitResolutionDecision<MinorCivBonusTypes>(PlayerTypes, ResolutionTypes, const MinorCivBonusTypes&, int);

// Linux XP2 RVA 0x204d940
template bool Manager::SubmitResolutionDecision<PlayerTypes>(PlayerTypes, ResolutionTypes, const PlayerTypes&, int);

// Linux XP2 RVA 0x204de90
template bool Manager::SubmitResolutionDecision<PolicyTypes>(PlayerTypes, ResolutionTypes, const PolicyTypes&, int);

// Linux XP2 RVA 0x204e140
template bool Manager::SubmitResolutionDecision<ProjectTypes>(PlayerTypes, ResolutionTypes, const ProjectTypes&, int);

// Linux XP2 RVA 0x204e700
template bool Manager::SubmitResolutionDecision<ReligionTypes>(PlayerTypes, ResolutionTypes, const ReligionTypes&, int);

// Linux XP2 RVA 0x204ecc0
template bool Manager::SubmitResolutionDecision<ResourceTypes>(PlayerTypes, ResolutionTypes, const ResourceTypes&, int);

// Linux XP2 RVA 0x204f280
template bool Manager::SubmitResolutionDecision<YieldTypes>(PlayerTypes, ResolutionTypes, const YieldTypes&, int);

// Linux XP2 RVA 0x204f840
template bool Manager::SubmitResolutionDecision<UnitPromotionClassTypes>(PlayerTypes, ResolutionTypes, const UnitPromotionClassTypes&, int);

// Linux XP2 RVA 0x204fef0
template bool Manager::SubmitResolutionDecision<BuildingTypes>(PlayerTypes, ResolutionTypes, const BuildingTypes&, int);

// Linux XP2 RVA 0x20503e0
template bool Manager::SubmitResolutionDecision<GovernorTypes>(PlayerTypes, ResolutionTypes, const GovernorTypes&, int);

// Linux XP2 RVA 0x20509a0
template bool Manager::SubmitResolutionDecision<UnitOperationTypes>(PlayerTypes, ResolutionTypes, const UnitOperationTypes&, int);

// Linux XP2 RVA 0x2038f50
template bool Manager::SubmitResolutionDecisionFromUi<PlayerTypes>(PlayerTypes, ResolutionTypes, const PlayerTypes&, int);

// Linux XP2 RVA 0x20390c0
template bool Manager::SubmitResolutionDecisionFromUi<BuildingTypes>(PlayerTypes, ResolutionTypes, const BuildingTypes&, int);

// Linux XP2 RVA 0x2039230
template bool Manager::SubmitResolutionDecisionFromUi<ReligionTypes>(PlayerTypes, ResolutionTypes, const ReligionTypes&, int);

// Linux XP2 RVA 0x20393a0
template bool Manager::SubmitResolutionDecisionFromUi<ResourceTypes>(PlayerTypes, ResolutionTypes, const ResourceTypes&, int);

// Linux XP2 RVA 0x2039510
template bool Manager::SubmitResolutionDecisionFromUi<UnitPromotionClassTypes>(PlayerTypes, ResolutionTypes, const UnitPromotionClassTypes&, int);

// Linux XP2 RVA 0x2039670
template bool Manager::SubmitResolutionDecisionFromUi<DistrictTypes>(PlayerTypes, ResolutionTypes, const DistrictTypes&, int);

// Linux XP2 RVA 0x20397e0
template bool Manager::SubmitResolutionDecisionFromUi<PolicyTypes>(PlayerTypes, ResolutionTypes, const PolicyTypes&, int);

// Linux XP2 RVA 0x2039950
template bool Manager::SubmitResolutionDecisionFromUi<GovernmentTypes>(PlayerTypes, ResolutionTypes, const GovernmentTypes&, int);

// Linux XP2 RVA 0x2039ac0
template bool Manager::SubmitResolutionDecisionFromUi<ProjectTypes>(PlayerTypes, ResolutionTypes, const ProjectTypes&, int);

// Linux XP2 RVA 0x2039c30
template bool Manager::SubmitResolutionDecisionFromUi<GreatWorkObjectTypes>(PlayerTypes, ResolutionTypes, const GreatWorkObjectTypes&, int);

// Linux XP2 RVA 0x2039da0
template bool Manager::SubmitResolutionDecisionFromUi<GreatPersonClassTypes>(PlayerTypes, ResolutionTypes, const GreatPersonClassTypes&, int);

// Linux XP2 RVA 0x2039f10
template bool Manager::SubmitResolutionDecisionFromUi<MinorCivBonusTypes>(PlayerTypes, ResolutionTypes, const MinorCivBonusTypes&, int);

// Linux XP2 RVA 0x203a080
template bool Manager::SubmitResolutionDecisionFromUi<YieldTypes>(PlayerTypes, ResolutionTypes, const YieldTypes&, int);

// Linux XP2 RVA 0x203a1f0
template bool Manager::SubmitResolutionDecisionFromUi<GovernorTypes>(PlayerTypes, ResolutionTypes, const GovernorTypes&, int);

// Linux XP2 RVA 0x203a360
template bool Manager::SubmitResolutionDecisionFromUi<FeatureTypes>(PlayerTypes, ResolutionTypes, const FeatureTypes&, int);

// Linux XP2 RVA 0x2050a90
template bool Manager::SubmitResolutionDecisionFromUi<UnitOperationTypes>(PlayerTypes, ResolutionTypes, const UnitOperationTypes&, int);

// Linux XP2 RVA 0x2c4d580
template void Manager::GetPossibleResolutionTargets<String::Basic>(PlayerTypes, ResolutionTypes, TargetVector<String::Basic>&) const;

// Linux XP2 RVA 0x2c4d630
template void Manager::GetPossibleResolutionTargetsForUI<String::Basic>(PlayerTypes, ResolutionTypes, TargetVector<String::Basic>&) const;

// Linux XP2 RVA 0x2c49cc0
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c49ce0
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c49d00
void Manager::RegisterComponent(const char* name, Game::CreateComponentFunc factory) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(name, factory);
    ms_uiComponentID = Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2c49d80
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/World_Congress.cpp",
        0xcd, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x2c4a520
Game::Instance* Manager::EditParent() { return static_cast<Game::Instance*>(m_pkParent); }

// Linux XP2 RVA 0x2c4a590
void Manager::Uninitialize() {
    m_OnPlayerTurnStart.Unsubscribe();
    m_OnNewPhaseStarted.Unsubscribe();
    m_OnPhaseEnded.Unsubscribe();
}

// Linux XP2 RVA 0x2c4a5c0
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x2c4a5f0
const Game::Instance* Manager::GetParent() const { return static_cast<const Game::Instance*>(m_pkParent); }

// Linux XP2 RVA 0x280cf60
const int Manager::GetLastCongressTurn() const { return m_iLastNormalSession.get(); }

// Linux XP2 RVA 0x280d0c0
const int Manager::GetLastSpecialCongressTurn() const { return m_iLastSpecialSession.get(); }

// Linux XP2 RVA 0x2c4db40
bool Manager::CanCallSpecialSession() const {
    (void)Game::Eras::Get().GetCurrentEra();
    const auto elapsed = static_cast<uint>(Game::GetInstance().GetCurrentGameTurn()) - m_iLastSpecialSession.get();
    if (static_cast<int>(elapsed) <= Context::Globals::GetParameters()->WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS()
        && Game::GetInstance().GetCurrentGameTurn() != m_iLastSpecialSession.get()) return false;
    const int era = static_cast<int>(Game::Eras::Get().GetCurrentEra());
    return era >= Context::Globals::GetParameters()->WORLD_CONGRESS_INITIAL_ERA();
}

// Linux XP2 RVA 0x2c4e060
int Manager::GetTurnsUntilNextNormalSession() const {
    const uint interval = Rules::Diplomacy::Get().GetWorldCongressTurnsBetweenSessions();
    const int last = GetLastCongressTurn();
    if (last != -1) {
        const uint elapsed = static_cast<uint>(Game::GetInstance().GetCurrentGameTurn()) - last;
        const int current = Game::GetInstance().GetCurrentGameTurn();
        const uint elapsedOrInterval = last == current ? interval : elapsed;
        return std::max(0, static_cast<int>(interval - elapsedOrInterval));
    }
    return std::max(0, static_cast<int>(interval) - m_iEstablishedTurns.get());
}

// Linux XP2 RVA 0x2c4e240
const bool Manager::IsInSession() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
           Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2);
}

// Linux XP2 RVA 0x2c4d370
bool Manager::GetResolutionsToDecideOn(ResolutionVector& output, PlayerTypes player) const {
    output.clear();
    if (!Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION)) return false;
    for (const auto& entry : m_Resolutions.get())
        if (entry.GetWinningPlayer() == player) output.push_back(entry.GetResolutionType());
    return true;
}

// Linux XP2 RVA 0x2c4d420
bool Manager::GetResolutionsToVoteOn(ResolutionVector& output, PlayerTypes) const {
    output.clear();
    if (!Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) return false;
    for (const auto& entry : m_Resolutions.get()) output.push_back(entry.GetResolutionType());
    return true;
}

// Linux XP2 RVA 0x2c4d4c0
bool Manager::GetActiveResolutions(ResolutionVector& output) const {
    output.clear();
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION))
        return false;
    for (const auto& entry : m_Resolutions.get()) output.push_back(entry.GetResolutionType());
    return true;
}

// Linux XP2 RVA 0x2c4dec0
bool Manager::GetActiveDiscussions(DiscussionVector& output) const {
    output.clear();
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION))
        return false;
    for (const auto& entry : m_Discussions.get()) {
        const auto* emergency = DiscussionToEmergency(entry);
        if (emergency && emergency->IsActive()) output.push_back(&entry);
    }
    return true;
}

// Linux XP2 RVA 0x2c4dbc0
const Discussion* Manager::FindDiscussion(PlayerTypes sender, PlayerTypes receiver) const {
    for (const auto& entry : m_Discussions.get())
        if (entry.eProposingPlayer == sender && entry.eTargetItem == static_cast<int>(receiver))
            return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x2c4df90
const Resolution* Manager::FindResolution(ResolutionTypes type) const {
    const auto id = Types::GetIndex(type);
    for (const auto& entry : m_Resolutions.get())
        if (entry.GetResolutionType() == id) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x2c4e260
const Resolution* Manager::FindOldResolution(ResolutionTypes type) const {
    const auto id = Types::GetIndex(type);
    const auto& entries = m_LastResolutionsOfTypes.get();
    if (id == ResolutionTypes::NO_RESOLUTION || !entries.IsValidIndex(static_cast<uint>(id))) return nullptr;
    return &entries[static_cast<int>(id)];
}

// Linux XP2 RVA 0x2c4e000
const char* Manager::GetResolutionTypeString(ResolutionTypes type) const {
    return Resolution(Types::GetIndex(type)).GetResolutionTypeString();
}

// Linux XP2 RVA 0x2c4c480
void Manager::FindResolutionOptions() {
    for (auto& entry : m_Resolutions.edit()) entry.FindResolutionOptions();
}

// Linux XP2 RVA 0x2c4b400
const Emergency::Instance* Manager::DiscussionToEmergency(DiscussionTypes type, PlayerTypes receiver) const {
    const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(type));
    if (!row || !row->GetEmergencyType()) return nullptr;
    const auto emergency = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
    return Emergency::Manager::Get().GetEmergency(receiver, emergency);
}

// Linux XP2 RVA 0x2c4c250
const Emergency::Instance* Manager::DiscussionToEmergency(const Discussion& entry) const {
    const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(entry.GetDiscussionType()));
    if (!row || !row->GetEmergencyType()) return nullptr;
    const auto emergency = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
    return Emergency::Manager::Get().GetEmergency(static_cast<PlayerTypes>(entry.GetTarget()), emergency);
}

// Linux XP2 RVA 0x2c4ccc0
Emergency::Instance* Manager::EditDiscussionToEmergency(const Discussion& entry) const {
    const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(entry.GetDiscussionType()));
    if (!row || !row->GetEmergencyType()) return nullptr;
    const auto emergency = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
    return Emergency::Manager::Edit().EditEmergency(static_cast<PlayerTypes>(entry.GetTarget()), emergency);
}

// Linux XP2 RVA 0x2c4ad00
void Manager::StoreFavorEnteringCongress() {
    for (auto id : Context::Globals::GetPlayerManager().GetAliveMajorIDs())
        Player::Congress::Edit(id).StoreDiplomaticFavorEnteringCongress();
}

// Linux XP2 RVA 0x2c4a980
int Manager::CalculateSuzerainFavor(PlayerTypes id) const {
    const auto& player = Player::Congress::Edit(id);
    uint total = 0;
    for (const auto* other : Context::Globals::GetPlayerManager().GetAlive()) {
        if (other->GetInfluence().GetSuzerain() != id) continue;
        uint percent = 100u + player.GetSuzerainFavorMultiplier();
        const auto bonus = other->GetMinorCivBonus();
        if (static_cast<int>(bonus) != -1) percent += player.GetSuzerainFavorByBonusType(bonus);
        total += static_cast<int>(percent * Context::Globals::GetParameters()->WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN()) / 100;
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2c4aa80
int Manager::CalculateGrievancesFavor(PlayerTypes id) const {
    uint balance = Context::Globals::GetParameters()->FAVOR_GRIEVANCES_START();
    for (const auto* other : Player::Manager::GetInstance().GetAliveMajors())
        if (other->GetID() != id) balance -= other->GetDiplomacy().GetGrievancesFromPlayer(id);
    int score = static_cast<int>(balance) / Context::Globals::GetParameters()->FAVOR_GRIEVANCES_DIVISOR();
    score = std::max(Context::Globals::GetParameters()->FAVOR_GRIEVANCES_MINIMUM(), score);
    return std::min(Context::Globals::GetParameters()->FAVOR_GRIEVANCES_MAXIMUM(), score);
}

// Linux XP2 RVA 0x2c4ab50
int Manager::CalculateCO2Favor(PlayerTypes id) const {
    const uint average = Game::Climate::Manager::Get().GetLastTurnAverageCO2();
    const uint thisTurn = Game::Climate::Manager::Get().GetPlayerThisTurnCO2(id);
    const uint lastTurn = Game::Climate::Manager::Get().GetPlayerLastTurnCO2(id);
    const uint balance = average - thisTurn + lastTurn;
    int score = static_cast<int>(balance) / Context::Globals::GetParameters()->FAVOR_CO2_DIVISOR();
    score = std::max(Context::Globals::GetParameters()->FAVOR_CO2_MINIMUM(), score);
    return std::min(Context::Globals::GetParameters()->FAVOR_CO2_MAXIMUM(), score);
}

// Linux XP2 RVA 0x2c4abd0
int Manager::CalculateOriginalCapitalFavor(PlayerTypes id) const {
    const uint penalty = Context::Globals::GetParameters()->FAVOR_PER_OWNED_ORIGINAL_CAPITAL();
    const auto& player = Player::Manager::GetInstance().GetPlayer(id);
    uint count = 0;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
        if (city->IsOriginalCapital() && city->GetOriginalOwner() != id &&
            Player::Manager::GetInstance().IsMajor(city->GetOriginalOwner())) ++count;
    }
    return static_cast<int>(count * penalty);
}

// Linux XP2 RVA 0x2c4a260
// Linux XP2 RVA 0x2c4a310
Manager::~Manager() = default;

// Linux XP2 RVA 0x2c49df0
Manager::Manager()
    : m_syncArchive(*this, "WorldCongress", AutoVariable::GetSyncManager()),
      m_iAccumulateStartVotes("m_iAccumulateStartVotes", m_syncArchive, 0, false),
      m_iLastNormalSession("m_iLastNormalSession", m_syncArchive, -1, false),
      m_iLastSpecialSession("m_iLastSpecialSession", m_syncArchive, -1, false),
      m_iEstablishedTurns("m_iEstablishedTurns", m_syncArchive, 0, false),
      m_Resolutions("m_Resolutions", m_syncArchive),
      m_ResolutionsForInjection("m_ResolutionsForInjection", m_syncArchive),
      m_Discussions("m_Discussions", m_syncArchive),
      m_LastResolutionsOfTypes("m_LastResolutionsOfTypes", m_syncArchive) {
    // XP2 also registers World_Congress.csv through the host logging interface.
    Context::Globals::GetLogging()->SetLogFileName(
        0xab763662u, L"World_Congress.csv", 0,
        "Game Turn, Emergency Type, Action, Player, Target");
    Context::Globals::GetLogging()->SetTypeEnabled(0xab763662u, true);
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, 0, Player::ComponentID::WORLD_CONGRESS).GetBits());
}

// Linux XP2 RVA 0x2c4a330
void Manager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    if (!parent) return;
    m_OnPlayerTurnStart = EditParent()->GetSignals().OnPlayerNewTurnPhaseStarted.Subscribe(
        [this](Player::Instance* player) { OnPlayerTurnStarted(player->GetID()); });
    m_OnNewPhaseStarted = EditParent()->GetSignals().OnTurnPhaseStarted.Subscribe(
        [this](uint previous, uint) { OnNewPhaseStarted(static_cast<int>(previous)); });
    m_OnPhaseEnded = EditParent()->GetSignals().OnTurnPhaseEnded.Subscribe(
        [this](uint) { OnPhaseEnded(); });
    m_Resolutions.edit().clear();
    m_Discussions.edit().clear();
    m_ResolutionsForInjection.edit().clear();
    m_LastResolutionsOfTypes.edit().Reset();
}

// Linux XP2 RVA 0x2c4ad50
void Manager::RemoveEffects() {
    auto& modifiers = EditParent()->GetGameEffects()->GetModifierSystem();
    auto congress = GameEffects::MakeCongressObject();
    modifiers.ObjectDestroyed(congress);
}

// Linux XP2 RVA 0x2c4cbd0
void Manager::GetDiscussionsToApplyThisTurn(TargetVector<Discussion*>& output) {
    output.clear();
    for (auto& entry : m_Discussions.edit()) {
        const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(entry.GetDiscussionType()));
        if (!row || !row->GetEmergencyType()) continue;
        const auto type = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
        const auto* emergency = Emergency::Manager::Get().GetEmergency(
            static_cast<PlayerTypes>(entry.GetTarget()), type);
        if (emergency && !emergency->bExpired && emergency->iEndingTurn == -1)
            output.push_back(&entry);
    }
}

// Linux XP2 RVA 0x2c4c9b0
void Manager::RefundVotes(Resolution& resolution) {
    for (auto id : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (resolution.GetSelectedOption(id) != resolution.GetSelectedOption()) {
            auto& player = Player::Congress::Edit(id);
            const int cost = Rules::Economic::Get().GetFavorCostOfVotes(resolution.GetPlayerVotes(id));
            player.ChangeDiplomaticFavor(cost, FavorChangeReason::REFUND);
            continue;
        }
        const bool won = resolution.DidPlayerChooseWinningTarget(id);
        auto& player = Player::Congress::Edit(id);
        if (!won) {
            const int cost = Rules::Economic::Get().GetFavorCostOfVotes(resolution.GetPlayerVotes(id));
            player.ChangeDiplomaticFavor(cost / 2, FavorChangeReason::REFUND);
            continue;
        }
        const auto type = resolution.GetResolutionType();
        const int percent = player.GetResolutionEffectRefundPercent(type, resolution.GetSelectedOption());
        if (percent) {
            const int cost = Rules::Economic::Get().GetFavorCostOfVotes(resolution.GetPlayerVotes(id));
            const int product = static_cast<int>(static_cast<uint>(cost) * percent);
            player.ChangeDiplomaticFavor(product / 100, FavorChangeReason::REFUND);
        }
        Player::Manager::GetInstance().GetPlayer(id).EditStats().ChangeDiplomaticVictoryPointsBasedOnTooltip(
            "LOC_DVP_TOOLTIP_AGREEING_RESOLUTIONS", 1);
    }
}

} // namespace GameCore::Congress
