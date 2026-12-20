#include "GameCore/City/Founding.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <map>
#include <stdexcept>

namespace Simulation::Victory {

namespace {
void Disconnect(std::span<Unsubscribe> handles) {
    for (auto& remove : handles) if (remove) std::exchange(remove, {})();
}

Id AddScore(Id sum_q8, Id points) {
    return static_cast<Id>(static_cast<unsigned>(sum_q8) + points * 256u);
}
}

}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2525550
Simulation::Victory::Id ScoringLineItem::GetTieBreakerPriority() const { return priority; }

} // namespace GameCore::Definition

namespace Simulation::Victory {

// Linux XP2 RVA 0x2427bd0
const GameCore::Player::Scoring& TeamWorld::GetScoring(Id player) const {
    const auto* upkeep = game.players.at(player).active_upkeep();
    const auto* component = upkeep ? upkeep->scoring : nullptr;
    if (!component) throw std::logic_error("missing scoring component for living major");
    return *component;
}

// Linux XP2 RVA 0x2b31760
Id TeamWorld::GetScore(Id player) const {
    return GetScoring(player).GetScore(game.processor.turn);
}

const std::vector<Id>& TeamWorld::GetWasEverAliveMajorIDs() const {
    return game.GetWasEverAliveMajorIDs();
}

// Linux XP2 RVA 0x242a020
bool TeamWorld::HasEverBuiltACity(Id player) const {
    const auto& players = transfers.cities.players;
    const auto it = players.find(player);
    return it != players.end() && it->second.peak != 0;
}

bool TeamWorld::CountsForDomination(const GameCore::City::Instance& city) const {
    const auto& states = transfers.states.at(city.key.owner);
    const auto it = states.find(city.key.id);
    if (city.queue.effects.delayed_death && (it == states.end() || !it->second.transferring))
        return false;
    return CityTransfer::IsOriginalCapital(city);
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2393470
// Linux XP2 RVA 0x2393520
TeamHasHighestScore::~TeamHasHighestScore() {
    Simulation::Victory::Disconnect(handles_);
}

// Linux XP2 RVA 0x23932d0
bool TeamHasHighestScore::OnInitialize(const Simulation::Requirements::Parameters&) {
    Simulation::Victory::Disconnect(handles_);
    auto& signals = world_.game.GetSignals();
    handles_[0] = signals.player_turn_start.Subscribe(
        // Linux XP2 RVA 0x2408320
        [this](Simulation::Victory::Id) { OnGameTurnIncremented(); });
    // Linux XP2 RVA 0x2408400
    auto changed = [this](std::uint32_t) { OnGameTurnIncremented(); };
    handles_[1] = signals.turn_started.Subscribe(changed);
    handles_[2] = signals.turn_ended.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2393ad0
void TeamHasHighestScore::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x23939e0
void TeamHasHighestScore::FilterByHighestScore(std::vector<Simulation::Victory::TeamScore>& scores) {
    const auto best = std::ranges::max_element(scores,
        // Linux XP2 RVA 0x23f9040
        [](Simulation::Victory::TeamScore a, Simulation::Victory::TeamScore b) { return a.score_q8 < b.score_q8; });
    if (best == scores.end()) return;
    std::erase_if(scores,
        // Linux XP2 RVA 0x2408d60
        [high = best->score_q8](Simulation::Victory::TeamScore score) { return score.score_q8 != high; });
}

// Linux XP2 RVA 0x2393a70
bool TeamHasHighestScore::ContainsTeam(std::span<const Simulation::Victory::TeamScore> scores, Simulation::Victory::Id team) {
    return std::ranges::any_of(scores,
        // Linux XP2 RVA 0x2408d70
        [team](Simulation::Victory::TeamScore score) { return score.team == team; });
}

// Linux XP2 RVA 0x2393540
GameEffects::RequirementState TeamHasHighestScore::Test() {
    if (!game_interface_ || team_ == Simulation::Victory::none) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.game;
    const auto& majors = game.GetAliveMajors();
    if (!std::ranges::any_of(majors,
        // Linux XP2 RVA 0x2408410
        [&](Simulation::Victory::Id player) { return game.GetTeam(player) == team_; })) return GameEffects::RequirementState::NotMet;

    std::map<Simulation::Victory::Id, Simulation::Victory::Id> totals;
    for (Simulation::Victory::Id player : majors) totals.try_emplace(game.GetTeam(player), 0);
    for (Simulation::Victory::Id player : majors) {
        const auto points = world_.GetScore(player);
        auto& total = totals[game.GetTeam(player)];
        total = Simulation::Victory::AddScore(total, points);
    }
    std::vector<Simulation::Victory::TeamScore> tied;
    tied.reserve(totals.size());
    std::ranges::transform(totals, std::back_inserter(tied),
        // Linux XP2 RVA 0x2408430
        [](const auto& entry) { return Simulation::Victory::TeamScore{entry.first, entry.second}; });
    FilterByHighestScore(tied);
    if (!ContainsTeam(tied, team_)) return GameEffects::RequirementState::NotMet;
    if (tied.size() == 1) return GameEffects::RequirementState::Met;

    std::vector<GameCore::Definition::ScoringLineItem> items(world_.tie_breakers.begin(), world_.tie_breakers.end());
    std::ranges::sort(items,
        // Linux XP2 RVA 0x2408970
        [](const GameCore::Definition::ScoringLineItem& a, const GameCore::Definition::ScoringLineItem& b) {
            return a.GetTieBreakerPriority() > b.GetTieBreakerPriority();
        });
    for (const auto& item : items) {
        // XP2 captures the subject team at 0x239387a. Each tuple keeps its
        // original ID but receives the subject's raw subtotal for this item.
        std::ranges::transform(tied, tied.begin(),
            // Linux XP2 RVA 0x2408c90
            [&](Simulation::Victory::TeamScore score) {
                score.score_q8 = 0;
                for (Simulation::Victory::Id player : majors) {
                    if (game.GetTeam(player) == team_) {
                        const Simulation::Victory::Id raw = world_.GetScoring(player).GetRawScore(item);
                        score.score_q8 = Simulation::Victory::AddScore(score.score_q8, raw);
                    }
                }
                return score;
            });
        FilterByHighestScore(tied);
        if (!ContainsTeam(tied, team_)) return GameEffects::RequirementState::NotMet;
        if (tied.size() == 1) return GameEffects::RequirementState::Met;
    }
    const auto first = std::ranges::min_element(tied,
        // Linux XP2 RVA 0x23f9030
        [](Simulation::Victory::TeamScore a, Simulation::Victory::TeamScore b) { return a.team < b.team; });
    return first != tied.end() && first->team == team_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c9500
// Linux XP2 RVA 0x23c95d0
TeamDominationVictory::~TeamDominationVictory() {
    Simulation::Victory::Disconnect(handles_);
}

// Linux XP2 RVA 0x23c9260
bool TeamDominationVictory::OnInitialize(const Simulation::Requirements::Parameters&) {
    Simulation::Victory::Disconnect(handles_);
    if (team_ == Simulation::Victory::none) return true;
    handles_[0] = world_.built.Subscribe(
        // Linux XP2 RVA 0x2419100
        [this](const GameCore::City::Instance* city, bool) { OnCityBuiltOrDestroyed(city); });
    handles_[1] = world_.destroyed.Subscribe(
        // Linux XP2 RVA 0x24191e0
        [this](const GameCore::City::Instance* city) { OnCityBuiltOrDestroyed(city); });
    handles_[2] = world_.razed.Subscribe(
        // Linux XP2 RVA 0x24192c0
        [this](Simulation::Victory::Id player, const GameCore::City::Instance* city) { OnCityRazed(player, city); });
    handles_[3] = world_.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x24193a0
        [this](Simulation::Victory::Id player) { OnPlayerRemoved(player); });
    return true;
}

// Linux XP2 RVA 0x23c9060
bool TeamDominationVictory::GetProgress(Simulation::Victory::Id& current, Simulation::Victory::Id& total) const {
    if (team_ == Simulation::Victory::none) return false;
    const auto& majors = world_.GetWasEverAliveMajorIDs();
    const auto& alive = world_.game.GetAlive();
    if (alive.empty()) return false;
    current = total = 0;
    for (Simulation::Victory::Id player : alive) {
        if (world_.game.IsMajor(player) && !world_.HasEverBuiltACity(player)) ++total;
        const auto& roster = world_.transfers.cities.players;
        const auto it = roster.find(player);
        if (it == roster.end()) continue;
        for (const auto& [id, city] : it->second.cities) {
            if (!world_.CountsForDomination(city)) continue;
            const auto owner = Simulation::CityTransfer::GetOriginalOwner(city);
            if (!std::ranges::any_of(majors,
                // Linux XP2 RVA 0x2419020
                [owner](Simulation::Victory::Id major) { return major == owner; })) continue;
            if (world_.game.GetTeam(player) == team_) ++current;
            ++total;
        }
    }
    return true;
}

// Linux XP2 RVA 0x23c95f0
GameEffects::RequirementState TeamDominationVictory::Test() {
    if (team_ == Simulation::Victory::none) return GameEffects::RequirementState::NeverMet;
    const auto& majors = world_.GetWasEverAliveMajorIDs();
    const auto& game = world_.game;
    const auto& alive = game.GetAlive();
    if (alive.empty()) return GameEffects::RequirementState::NeverMet;
    if (std::ranges::all_of(alive,
        // Linux XP2 RVA 0x24193b0
        [&](Simulation::Victory::Id p) { return !game.turn_state(p).IsAlive() || game.GetTeam(p) == team_; }))
        return GameEffects::RequirementState::AlwaysMet;

    for (Simulation::Victory::Id player : alive) {
        if (game.IsMajor(player) && !world_.HasEverBuiltACity(player)) return GameEffects::RequirementState::NotMet;
        const auto& roster = world_.transfers.cities.players;
        const auto it = roster.find(player);
        if (it == roster.end()) continue;
        for (const auto& [id, city] : it->second.cities) {
            if (!world_.CountsForDomination(city)) continue;
            const auto owner = Simulation::CityTransfer::GetOriginalOwner(city);
            if (std::ranges::any_of(majors,
                // Linux XP2 RVA 0x24193f0
                [owner](Simulation::Victory::Id major) { return major == owner; }) && game.GetTeam(player) != team_)
                return GameEffects::RequirementState::NotMet;
        }
    }
    return GameEffects::RequirementState::AlwaysMet;
}

// Linux XP2 RVA 0x23c9820
void TeamDominationVictory::OnCityBuiltOrDestroyed(const GameCore::City::Instance*) {
    Invalidate();
}

// Linux XP2 RVA 0x23c9830
void TeamDominationVictory::OnCityRazed(Simulation::Victory::Id, const GameCore::City::Instance* city) {
    if (city && Simulation::CityTransfer::IsOriginalCapital(*city)) Invalidate();
}

// Linux XP2 RVA 0x23c9850
void TeamDominationVictory::OnPlayerRemoved(Simulation::Victory::Id player) {
    if (world_.game.GetTeam(player) != team_) Invalidate();
}

} // namespace GameEffects::Requirements

namespace GameCore::Definition {

// Linux XP2 RVA 0x22172a0
void ScoringLineItem::SetCategory(const char* value) {
    category = value ? value : "";
}

// Linux XP2 RVA 0x22172c0
void ScoringLineItem::SetLineItemType(const char* value) {
    m_LineItemType = value ? value : "";
    line_item_type_hash = value ? GameCore::Utilities::MakeHash(m_LineItemType.c_str()) : 0;
}

// Linux XP2 RVA 0x2217300
void ScoringLineItem::SetName(const char* value) {
    name = value ? value : "";
}

// Linux XP2 RVA 0x226de60
std::unique_ptr<ScoringLineItem> ScoringLineItem::Create() {
    /* XP2 assembly
    0x226de60: push   r15
    0x226de62: push   r14
    0x226de64: push   r12
    0x226de66: push   rbx
    0x226de67: push   rax
    0x226de68: mov    rbx,rdi
    0x226de6b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226de70: mov    rax,QWORD PTR [rip+0x18a8391]        # 3b16208 <vtable for GameCore::Definition::ScoringLineItem+0xeeca0>
    0x226de77: add    rax,0x10
    0x226de7b: mov    QWORD PTR [rbx],rax
    0x226de7e: lea    r14,[rbx+0x28]
    0x226de82: mov    rdi,r14
    0x226de85: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226de8a: lea    r12,[rbx+0x30]
    0x226de8e: mov    rdi,r12
    0x226de91: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226de96: lea    rdi,[rbx+0x38]
    0x226de9a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226de9f: add    rsp,0x8
    0x226dea3: pop    rbx
    0x226dea4: pop    r12
    0x226dea6: pop    r14
    0x226dea8: pop    r15
    0x226deaa: ret
    0x226deab: mov    r15,rax
    0x226deae: mov    rdi,r12
    0x226deb1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226deb6: jmp    226debb
    0x226deb8: mov    r15,rax
    0x226debb: mov    rdi,r14
    0x226debe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226dec3: jmp    226dec8
    0x226dec5: mov    r15,rax
    0x226dec8: mov    rdi,rbx
    0x226decb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226ded0: mov    rdi,r15
    0x226ded3: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto row = std::make_unique<ScoringLineItem>();
    row->multiplier = 0;
    return row;
}

// Linux XP2 RVA 0x226dee0
void ScoringLineItem::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x226def0
void ScoringLineItem::SetIsBuildings(bool value) {
    if (value) flags |= Simulation::Score::buildings;
    else flags &= ~Simulation::Score::buildings;
}

// Linux XP2 RVA 0x226df00
void ScoringLineItem::SetIsCities(bool value) {
    if (value) flags |= Simulation::Score::cities;
    else flags &= ~Simulation::Score::cities;
}

// Linux XP2 RVA 0x226df10
void ScoringLineItem::SetIsCivics(bool value) {
    if (value) flags |= Simulation::Score::civics;
    else flags &= ~Simulation::Score::civics;
}

// Linux XP2 RVA 0x226df20
void ScoringLineItem::SetIsConverted(bool value) {
    if (value) flags |= Simulation::Score::converted;
    else flags &= ~Simulation::Score::converted;
}

// Linux XP2 RVA 0x226df30
void ScoringLineItem::SetIsDistricts(bool value) {
    if (value) flags |= Simulation::Score::districts;
    else flags &= ~Simulation::Score::districts;
}

// Linux XP2 RVA 0x226df40
void ScoringLineItem::SetIsEraScore(bool value) {
    if (value) flags |= Simulation::Score::era_score;
    else flags &= ~Simulation::Score::era_score;
}

// Linux XP2 RVA 0x226df50
void ScoringLineItem::SetIsGoldPerTurn(bool value) {
    if (value) flags |= Simulation::Score::gold_per_turn;
    else flags &= ~Simulation::Score::gold_per_turn;
}

// Linux XP2 RVA 0x226df60
void ScoringLineItem::SetIsGreatPeople(bool value) {
    if (value) flags |= Simulation::Score::great_people;
    else flags &= ~Simulation::Score::great_people;
}

// Linux XP2 RVA 0x226df80
void ScoringLineItem::SetMultiplier(float value) {
    multiplier = value;
}

// Linux XP2 RVA 0x226df90
void ScoringLineItem::SetIsPillage(bool value) {
    if (value) flags |= Simulation::Score::pillage;
    else flags &= ~Simulation::Score::pillage;
}

// Linux XP2 RVA 0x226dfb0
void ScoringLineItem::SetIsPopulation(bool value) {
    if (value) flags |= Simulation::Score::population;
    else flags &= ~Simulation::Score::population;
}

// Linux XP2 RVA 0x226dfd0
void ScoringLineItem::SetIsReligion(bool value) {
    if (value) flags |= Simulation::Score::religion;
    else flags &= ~Simulation::Score::religion;
}

// Linux XP2 RVA 0x226dff0
void ScoringLineItem::SetIsScaleByCost(bool value) {
    if (value) flags |= Simulation::Score::scale_by_cost;
    else flags &= ~Simulation::Score::scale_by_cost;
}

// Linux XP2 RVA 0x226e010
void ScoringLineItem::SetIsScoringScenario1(bool value) {
    if (value) flags |= Simulation::Score::scenario1;
    else flags &= ~Simulation::Score::scenario1;
}

// Linux XP2 RVA 0x226e030
void ScoringLineItem::SetIsScoringScenario2(bool value) {
    if (value) flags |= Simulation::Score::scenario2;
    else flags &= ~Simulation::Score::scenario2;
}

// Linux XP2 RVA 0x226e050
void ScoringLineItem::SetIsScoringScenario3(bool value) {
    if (value) flags |= Simulation::Score::scenario3;
    else flags &= ~Simulation::Score::scenario3;
}

// Linux XP2 RVA 0x226e070
void ScoringLineItem::SetIsTechs(bool value) {
    if (value) flags |= Simulation::Score::techs;
    else flags &= ~Simulation::Score::techs;
}

// Linux XP2 RVA 0x226e090
void ScoringLineItem::SetTieBreakerPriority(std::int32_t value) {
    priority = value;
}

// Linux XP2 RVA 0x226e0a0
void ScoringLineItem::SetIsTrade(bool value) {
    if (value) flags |= Simulation::Score::trade;
    else flags &= ~Simulation::Score::trade;
}

// Linux XP2 RVA 0x226e0c0
void ScoringLineItem::SetIsWonders(bool value) {
    if (value) flags |= Simulation::Score::wonders;
    else flags &= ~Simulation::Score::wonders;
}

// Linux XP2 RVA 0x22802c0
// Linux XP2 RVA 0x2280300
ScoringLineItem::~ScoringLineItem() = default;
    /* XP2 assembly
    0x22802c0: push   rbx
    0x22802c1: mov    rbx,rdi
    0x22802c4: mov    rax,QWORD PTR [rip+0x1895f3d]        # 3b16208 <vtable for GameCore::Definition::ScoringLineItem+0xeeca0>
    0x22802cb: add    rax,0x10
    0x22802cf: mov    QWORD PTR [rbx],rax
    0x22802d2: lea    rdi,[rbx+0x38]
    0x22802d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22802db: lea    rdi,[rbx+0x30]
    0x22802df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22802e4: lea    rdi,[rbx+0x28]
    0x22802e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22802ed: mov    rdi,rbx
    0x22802f0: pop    rbx
    0x22802f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280300: push   rbx
    0x2280301: mov    rbx,rdi
    0x2280304: call   1f5c110 <GameCore::Definition::ScoringLineItem::~ScoringLineItem()@plt>
    0x2280309: mov    rdi,rbx
    0x228030c: pop    rbx
    0x228030d: jmp    1e79f60 <operator delete(void*)@plt>
    */

// Linux XP2 RVA 0x2303420
void ScoringLineItem::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x2303950
std::uint32_t ScoringLineItem::GetTypeHash() const {
    return line_item_type_hash;
}

// Linux XP2 RVA 0x231e2b0
void ScoringLineItem::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x231e2e0
const char* ScoringLineItem::GetTypeName() const {
    return m_LineItemType.c_str();
}

// Linux XP2 RVA 0x2320be0
std::int32_t ScoringLineItem::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x2320f30
void ScoringLineItem::SetCategoryReference(const GameCore::Definition::ScoringCategory * categoryReference) {
    category_reference = categoryReference;
}

} // namespace GameCore::Definition

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9040
const char* TeamDominationVictory::GetTypeName() { return "REQUIREMENT_TEAM_DOMINATION_VICTORY"; }

// Linux XP2 RVA 0x23c9050
void TeamDominationVictory::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23932b0
const char* TeamHasHighestScore::GetTypeName() { return "REQUIREMENT_TEAM_HAS_HIGHEST_SCORE"; }

// Linux XP2 RVA 0x23932c0
void TeamHasHighestScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2551950
TeamHasHighestScore::TeamHasHighestScore(Simulation::Victory::TeamWorld& world, Simulation::Victory::Id team, bool game_interface)
    : world_(world), team_(team), game_interface_(game_interface) {}

// Linux XP2 RVA 0x25dba50
TeamDominationVictory::TeamDominationVictory(Simulation::Victory::TeamWorld& world, Simulation::Victory::Id team) : world_(world), team_(team) {}

} // namespace GameEffects::Requirements
