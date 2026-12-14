#include "c6/team_victory.hpp"
#include "c6/city_transfer.hpp"
#include "c6/player_events.hpp"
#include "c6/upkeep.hpp"

#include <map>
#include <stdexcept>

namespace c6::victory {
using requirements::State;
using found_city::Record;

namespace {
void Disconnect(std::span<Unsubscribe> handles) {
    for (auto& remove : handles) if (remove) std::exchange(remove, {})();
}

Id AddScore(Id sum_q8, Id points) {
    return static_cast<Id>(static_cast<unsigned>(sum_q8) + points * 256u);
}
}

// Linux XP2 RVA 0x2525550
Id TieBreaker::GetTieBreakerPriority() const { return priority; }

// Linux XP2 RVA 0x2427bd0
const score::Scoring& TeamWorld::GetScoring(Id player) const {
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

bool TeamWorld::CountsForDomination(const Record& city) const {
    const auto& states = transfers.states.at(city.key.owner);
    const auto it = states.find(city.key.id);
    if (city.queue.effects.delayed_death && (it == states.end() || !it->second.transferring))
        return false;
    return city_transfer::IsOriginalCapital(city);
}

// Linux XP2 RVA 0x2393470
TeamHasHighestScore::~TeamHasHighestScore() {
    Disconnect(handles_);
}

// Linux XP2 RVA 0x23932d0
bool TeamHasHighestScore::OnInitialize(const requirements::Parameters&) {
    Disconnect(handles_);
    auto& signals = world_.game.GetSignals();
    handles_[0] = signals.player_turn_start.Subscribe(
        // Linux XP2 RVA 0x2408320
        [this](Id) { OnGameTurnIncremented(); });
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
void TeamHasHighestScore::FilterByHighestScore(std::vector<TeamScore>& scores) {
    const auto best = std::ranges::max_element(scores,
        // Linux XP2 RVA 0x23f9040
        [](TeamScore a, TeamScore b) { return a.score_q8 < b.score_q8; });
    if (best == scores.end()) return;
    std::erase_if(scores,
        // Linux XP2 RVA 0x2408d60
        [high = best->score_q8](TeamScore score) { return score.score_q8 != high; });
}

// Linux XP2 RVA 0x2393a70
bool TeamHasHighestScore::ContainsTeam(std::span<const TeamScore> scores, Id team) {
    return std::ranges::any_of(scores,
        // Linux XP2 RVA 0x2408d70
        [team](TeamScore score) { return score.team == team; });
}

// Linux XP2 RVA 0x2393540
State TeamHasHighestScore::Test() {
    if (!game_interface_ || team_ == none) return requirements::NotMet;
    const auto& game = world_.game;
    const auto& majors = game.GetAliveMajors();
    if (!std::ranges::any_of(majors,
        // Linux XP2 RVA 0x2408410
        [&](Id player) { return game.GetTeam(player) == team_; })) return requirements::NotMet;

    std::map<Id, Id> totals;
    for (Id player : majors) totals.try_emplace(game.GetTeam(player), 0);
    for (Id player : majors) {
        const auto points = world_.GetScore(player);
        auto& total = totals[game.GetTeam(player)];
        total = AddScore(total, points);
    }
    std::vector<TeamScore> tied;
    tied.reserve(totals.size());
    std::ranges::transform(totals, std::back_inserter(tied),
        // Linux XP2 RVA 0x2408430
        [](const auto& entry) { return TeamScore{entry.first, entry.second}; });
    FilterByHighestScore(tied);
    if (!ContainsTeam(tied, team_)) return requirements::NotMet;
    if (tied.size() == 1) return requirements::Met;

    std::vector<TieBreaker> items(world_.tie_breakers.begin(), world_.tie_breakers.end());
    std::ranges::sort(items,
        // Linux XP2 RVA 0x2408970
        [](const TieBreaker& a, const TieBreaker& b) {
            return a.GetTieBreakerPriority() > b.GetTieBreakerPriority();
        });
    for (const auto& item : items) {
        // XP2 captures the subject team at 0x239387a. Each tuple keeps its
        // original ID but receives the subject's raw subtotal for this item.
        std::ranges::transform(tied, tied.begin(),
            // Linux XP2 RVA 0x2408c90
            [&](TeamScore score) {
                score.score_q8 = 0;
                for (Id player : majors) {
                    if (game.GetTeam(player) == team_) {
                        const Id raw = world_.GetScoring(player).GetRawScore(item);
                        score.score_q8 = AddScore(score.score_q8, raw);
                    }
                }
                return score;
            });
        FilterByHighestScore(tied);
        if (!ContainsTeam(tied, team_)) return requirements::NotMet;
        if (tied.size() == 1) return requirements::Met;
    }
    const auto first = std::ranges::min_element(tied,
        // Linux XP2 RVA 0x23f9030
        [](TeamScore a, TeamScore b) { return a.team < b.team; });
    return first != tied.end() && first->team == team_ ? requirements::Met : requirements::NotMet;
}

// Linux XP2 RVA 0x23c9500
TeamDominationVictory::~TeamDominationVictory() {
    Disconnect(handles_);
}

// Linux XP2 RVA 0x23c9260
bool TeamDominationVictory::OnInitialize(const requirements::Parameters&) {
    Disconnect(handles_);
    if (team_ == none) return true;
    handles_[0] = world_.built.Subscribe(
        // Linux XP2 RVA 0x2419100
        [this](const Record* city, bool) { OnCityBuiltOrDestroyed(city); });
    handles_[1] = world_.destroyed.Subscribe(
        // Linux XP2 RVA 0x24191e0
        [this](const Record* city) { OnCityBuiltOrDestroyed(city); });
    handles_[2] = world_.razed.Subscribe(
        // Linux XP2 RVA 0x24192c0
        [this](Id player, const Record* city) { OnCityRazed(player, city); });
    handles_[3] = world_.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x24193a0
        [this](Id player) { OnPlayerRemoved(player); });
    return true;
}

// Linux XP2 RVA 0x23c9060
bool TeamDominationVictory::GetProgress(Id& current, Id& total) const {
    if (team_ == none) return false;
    const auto& majors = world_.GetWasEverAliveMajorIDs();
    const auto& alive = world_.game.GetAlive();
    if (alive.empty()) return false;
    current = total = 0;
    for (Id player : alive) {
        if (world_.game.IsMajor(player) && !world_.HasEverBuiltACity(player)) ++total;
        const auto& roster = world_.transfers.cities.players;
        const auto it = roster.find(player);
        if (it == roster.end()) continue;
        for (const auto& [id, city] : it->second.cities) {
            if (!world_.CountsForDomination(city)) continue;
            const auto owner = city_transfer::GetOriginalOwner(city);
            if (!std::ranges::any_of(majors,
                // Linux XP2 RVA 0x2419020
                [owner](Id major) { return major == owner; })) continue;
            if (world_.game.GetTeam(player) == team_) ++current;
            ++total;
        }
    }
    return true;
}

// Linux XP2 RVA 0x23c95f0
State TeamDominationVictory::Test() {
    if (team_ == none) return requirements::NeverMet;
    const auto& majors = world_.GetWasEverAliveMajorIDs();
    const auto& game = world_.game;
    const auto& alive = game.GetAlive();
    if (alive.empty()) return requirements::NeverMet;
    if (std::ranges::all_of(alive,
        // Linux XP2 RVA 0x24193b0
        [&](Id p) { return !game.turn_state(p).IsAlive() || game.GetTeam(p) == team_; }))
        return requirements::AlwaysMet;

    for (Id player : alive) {
        if (game.IsMajor(player) && !world_.HasEverBuiltACity(player)) return requirements::NotMet;
        const auto& roster = world_.transfers.cities.players;
        const auto it = roster.find(player);
        if (it == roster.end()) continue;
        for (const auto& [id, city] : it->second.cities) {
            if (!world_.CountsForDomination(city)) continue;
            const auto owner = city_transfer::GetOriginalOwner(city);
            if (std::ranges::any_of(majors,
                // Linux XP2 RVA 0x24193f0
                [owner](Id major) { return major == owner; }) && game.GetTeam(player) != team_)
                return requirements::NotMet;
        }
    }
    return requirements::AlwaysMet;
}

// Linux XP2 RVA 0x23c9820
void TeamDominationVictory::OnCityBuiltOrDestroyed(const Record*) {
    Invalidate();
}

// Linux XP2 RVA 0x23c9830
void TeamDominationVictory::OnCityRazed(Id, const Record* city) {
    if (city && city_transfer::IsOriginalCapital(*city)) Invalidate();
}

// Linux XP2 RVA 0x23c9850
void TeamDominationVictory::OnPlayerRemoved(Id player) {
    if (world_.game.GetTeam(player) != team_) Invalidate();
}

} // namespace c6::victory

#if 0 // XP2 scaffold
// GameCore::Definition::ScoringLineItem
// XP2 pending 0x226de60
c6::victory::TieBreaker::TieBreaker() {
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
    throw "TODO: reconstruct 0x226de60";
}
// XP2 pending 0x22802c0
c6::victory::TieBreaker::~TieBreaker() {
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
    throw "TODO: reconstruct 0x22802c0";
}
// XP2 pending 0x2280300
c6::victory::TieBreaker::~TieBreaker() {
    /* XP2 assembly
    0x2280300: push   rbx
    0x2280301: mov    rbx,rdi
    0x2280304: call   1f5c110 <GameCore::Definition::ScoringLineItem::~ScoringLineItem()@plt>
    0x2280309: mov    rdi,rbx
    0x228030c: pop    rbx
    0x228030d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280300";
}
// XP2 pending 0x2320be0
int32 c6::victory::TieBreaker::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2320be0: mov    eax,DWORD PTR [rdi+0x10]
    0x2320be3: ret
    */
    throw "TODO: reconstruct 0x2320be0";
}
// XP2 pending 0x226dee0
void c6::victory::TieBreaker::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226dee0: mov    DWORD PTR [rdi+0x10],esi
    0x226dee3: ret
    */
    throw "TODO: reconstruct 0x226dee0";
}
// XP2 pending 0x2303420
void c6::victory::TieBreaker::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x2303420: mov    DWORD PTR [rdi+0x14],esi
    0x2303423: ret
    */
    throw "TODO: reconstruct 0x2303420";
}
// XP2 pending 0x2303950
uint32 c6::victory::TieBreaker::GetTypeHash() const {
    /* XP2 assembly
    0x2303950: mov    eax,DWORD PTR [rdi+0x18]
    0x2303953: ret
    */
    throw "TODO: reconstruct 0x2303950";
}
// XP2 pending 0x231e2e0
const char * c6::victory::TieBreaker::GetTypeName() const {
    /* XP2 assembly
    0x231e2e0: add    rdi,0x30
    0x231e2e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231e2e0";
}
// XP2 pending 0x226def0
void c6::victory::TieBreaker::SetIsBuildings(bool buildings) {
    /* XP2 assembly
    0x226def0: mov    eax,DWORD PTR [rdi+0x40]
    0x226def3: and    eax,0xfffffffe
    0x226def6: or     eax,esi
    0x226def8: mov    DWORD PTR [rdi+0x40],eax
    0x226defb: ret
    */
    throw "TODO: reconstruct 0x226def0";
}
// XP2 pending 0x22172a0
void c6::victory::TieBreaker::SetCategory(const char * category) {
    /* XP2 assembly
    0x22172a0: add    rdi,0x28
    0x22172a4: test   rsi,rsi
    0x22172a7: je     22172ae
    0x22172a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22172ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x22172a0";
}
// XP2 pending 0x226df00
void c6::victory::TieBreaker::SetIsCities(bool cities) {
    /* XP2 assembly
    0x226df00: mov    eax,DWORD PTR [rdi+0x40]
    0x226df03: and    eax,0xfffffffd
    0x226df06: lea    eax,[rax+rsi*2]
    0x226df09: mov    DWORD PTR [rdi+0x40],eax
    0x226df0c: ret
    */
    throw "TODO: reconstruct 0x226df00";
}
// XP2 pending 0x226df10
void c6::victory::TieBreaker::SetIsCivics(bool civics) {
    /* XP2 assembly
    0x226df10: mov    eax,DWORD PTR [rdi+0x40]
    0x226df13: and    eax,0xfffffffb
    0x226df16: lea    eax,[rax+rsi*4]
    0x226df19: mov    DWORD PTR [rdi+0x40],eax
    0x226df1c: ret
    */
    throw "TODO: reconstruct 0x226df10";
}
// XP2 pending 0x226df20
void c6::victory::TieBreaker::SetIsConverted(bool converted) {
    /* XP2 assembly
    0x226df20: mov    eax,DWORD PTR [rdi+0x40]
    0x226df23: and    eax,0xfffffff7
    0x226df26: lea    eax,[rax+rsi*8]
    0x226df29: mov    DWORD PTR [rdi+0x40],eax
    0x226df2c: ret
    */
    throw "TODO: reconstruct 0x226df20";
}
// XP2 pending 0x226df30
void c6::victory::TieBreaker::SetIsDistricts(bool districts) {
    /* XP2 assembly
    0x226df30: mov    eax,DWORD PTR [rdi+0x40]
    0x226df33: shl    esi,0x4
    0x226df36: and    eax,0xffffffef
    0x226df39: or     eax,esi
    0x226df3b: mov    DWORD PTR [rdi+0x40],eax
    0x226df3e: ret
    */
    throw "TODO: reconstruct 0x226df30";
}
// XP2 pending 0x226df40
void c6::victory::TieBreaker::SetIsEraScore(bool eraScore) {
    /* XP2 assembly
    0x226df40: mov    eax,DWORD PTR [rdi+0x40]
    0x226df43: shl    esi,0x5
    0x226df46: and    eax,0xffffffdf
    0x226df49: or     eax,esi
    0x226df4b: mov    DWORD PTR [rdi+0x40],eax
    0x226df4e: ret
    */
    throw "TODO: reconstruct 0x226df40";
}
// XP2 pending 0x226df50
void c6::victory::TieBreaker::SetIsGoldPerTurn(bool goldPerTurn) {
    /* XP2 assembly
    0x226df50: mov    eax,DWORD PTR [rdi+0x40]
    0x226df53: shl    esi,0x6
    0x226df56: and    eax,0xffffffbf
    0x226df59: or     eax,esi
    0x226df5b: mov    DWORD PTR [rdi+0x40],eax
    0x226df5e: ret
    */
    throw "TODO: reconstruct 0x226df50";
}
// XP2 pending 0x226df60
void c6::victory::TieBreaker::SetIsGreatPeople(bool greatPeople) {
    /* XP2 assembly
    0x226df60: mov    eax,0xffffff7f
    0x226df65: and    eax,DWORD PTR [rdi+0x40]
    0x226df68: shl    esi,0x7
    0x226df6b: or     eax,esi
    0x226df6d: mov    DWORD PTR [rdi+0x40],eax
    0x226df70: ret
    */
    throw "TODO: reconstruct 0x226df60";
}
// XP2 pending 0x22172c0
void c6::victory::TieBreaker::SetLineItemType(const char * lineItemType) {
    /* XP2 assembly
    0x22172c0: push   r14
    0x22172c2: push   rbx
    0x22172c3: push   rax
    0x22172c4: mov    rbx,rsi
    0x22172c7: mov    r14,rdi
    0x22172ca: lea    rdi,[r14+0x30]
    0x22172ce: test   rbx,rbx
    0x22172d1: je     22172e5
    0x22172d3: mov    rsi,rbx
    0x22172d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22172db: mov    rdi,rbx
    0x22172de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22172e3: jmp    22172ec
    0x22172e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22172ea: xor    eax,eax
    0x22172ec: mov    DWORD PTR [r14+0x18],eax
    0x22172f0: add    rsp,0x8
    0x22172f4: pop    rbx
    0x22172f5: pop    r14
    0x22172f7: ret
    */
    throw "TODO: reconstruct 0x22172c0";
}
// XP2 pending 0x226df80
void c6::victory::TieBreaker::SetMultiplier(float multiplier) {
    /* XP2 assembly
    0x226df80: movss  DWORD PTR [rdi+0x20],xmm0
    0x226df85: ret
    */
    throw "TODO: reconstruct 0x226df80";
}
// XP2 pending 0x2217300
void c6::victory::TieBreaker::SetName(const char * name) {
    /* XP2 assembly
    0x2217300: add    rdi,0x38
    0x2217304: test   rsi,rsi
    0x2217307: je     221730e
    0x2217309: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221730e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2217300";
}
// XP2 pending 0x226df90
void c6::victory::TieBreaker::SetIsPillage(bool pillage) {
    /* XP2 assembly
    0x226df90: mov    eax,0xfffffeff
    0x226df95: and    eax,DWORD PTR [rdi+0x40]
    0x226df98: shl    esi,0x8
    0x226df9b: or     eax,esi
    0x226df9d: mov    DWORD PTR [rdi+0x40],eax
    0x226dfa0: ret
    */
    throw "TODO: reconstruct 0x226df90";
}
// XP2 pending 0x226dfb0
void c6::victory::TieBreaker::SetIsPopulation(bool population) {
    /* XP2 assembly
    0x226dfb0: mov    eax,0xfffffdff
    0x226dfb5: and    eax,DWORD PTR [rdi+0x40]
    0x226dfb8: shl    esi,0x9
    0x226dfbb: or     eax,esi
    0x226dfbd: mov    DWORD PTR [rdi+0x40],eax
    0x226dfc0: ret
    */
    throw "TODO: reconstruct 0x226dfb0";
}
// XP2 pending 0x226dfd0
void c6::victory::TieBreaker::SetIsReligion(bool religion) {
    /* XP2 assembly
    0x226dfd0: mov    eax,0xfffffbff
    0x226dfd5: and    eax,DWORD PTR [rdi+0x40]
    0x226dfd8: shl    esi,0xa
    0x226dfdb: or     eax,esi
    0x226dfdd: mov    DWORD PTR [rdi+0x40],eax
    0x226dfe0: ret
    */
    throw "TODO: reconstruct 0x226dfd0";
}
// XP2 pending 0x226dff0
void c6::victory::TieBreaker::SetIsScaleByCost(bool scaleByCost) {
    /* XP2 assembly
    0x226dff0: mov    eax,0xfffff7ff
    0x226dff5: and    eax,DWORD PTR [rdi+0x40]
    0x226dff8: shl    esi,0xb
    0x226dffb: or     eax,esi
    0x226dffd: mov    DWORD PTR [rdi+0x40],eax
    0x226e000: ret
    */
    throw "TODO: reconstruct 0x226dff0";
}
// XP2 pending 0x226e010
void c6::victory::TieBreaker::SetIsScoringScenario1(bool scoringScenario1) {
    /* XP2 assembly
    0x226e010: mov    eax,0xffffefff
    0x226e015: and    eax,DWORD PTR [rdi+0x40]
    0x226e018: shl    esi,0xc
    0x226e01b: or     eax,esi
    0x226e01d: mov    DWORD PTR [rdi+0x40],eax
    0x226e020: ret
    */
    throw "TODO: reconstruct 0x226e010";
}
// XP2 pending 0x226e030
void c6::victory::TieBreaker::SetIsScoringScenario2(bool scoringScenario2) {
    /* XP2 assembly
    0x226e030: mov    eax,0xffffdfff
    0x226e035: and    eax,DWORD PTR [rdi+0x40]
    0x226e038: shl    esi,0xd
    0x226e03b: or     eax,esi
    0x226e03d: mov    DWORD PTR [rdi+0x40],eax
    0x226e040: ret
    */
    throw "TODO: reconstruct 0x226e030";
}
// XP2 pending 0x226e050
void c6::victory::TieBreaker::SetIsScoringScenario3(bool scoringScenario3) {
    /* XP2 assembly
    0x226e050: mov    eax,0xffffbfff
    0x226e055: and    eax,DWORD PTR [rdi+0x40]
    0x226e058: shl    esi,0xe
    0x226e05b: or     eax,esi
    0x226e05d: mov    DWORD PTR [rdi+0x40],eax
    0x226e060: ret
    */
    throw "TODO: reconstruct 0x226e050";
}
// XP2 pending 0x226e070
void c6::victory::TieBreaker::SetIsTechs(bool techs) {
    /* XP2 assembly
    0x226e070: mov    eax,0xffff7fff
    0x226e075: and    eax,DWORD PTR [rdi+0x40]
    0x226e078: shl    esi,0xf
    0x226e07b: or     eax,esi
    0x226e07d: mov    DWORD PTR [rdi+0x40],eax
    0x226e080: ret
    */
    throw "TODO: reconstruct 0x226e070";
}
// XP2 pending 0x226e090
void c6::victory::TieBreaker::SetTieBreakerPriority(int32 tieBreakerPriority) {
    /* XP2 assembly
    0x226e090: mov    DWORD PTR [rdi+0x1c],esi
    0x226e093: ret
    */
    throw "TODO: reconstruct 0x226e090";
}
// XP2 pending 0x226e0a0
void c6::victory::TieBreaker::SetIsTrade(bool trade) {
    /* XP2 assembly
    0x226e0a0: mov    eax,0xfffeffff
    0x226e0a5: and    eax,DWORD PTR [rdi+0x40]
    0x226e0a8: shl    esi,0x10
    0x226e0ab: or     eax,esi
    0x226e0ad: mov    DWORD PTR [rdi+0x40],eax
    0x226e0b0: ret
    */
    throw "TODO: reconstruct 0x226e0a0";
}
// XP2 pending 0x226e0c0
void c6::victory::TieBreaker::SetIsWonders(bool wonders) {
    /* XP2 assembly
    0x226e0c0: mov    eax,0xfffdffff
    0x226e0c5: and    eax,DWORD PTR [rdi+0x40]
    0x226e0c8: shl    esi,0x11
    0x226e0cb: or     eax,esi
    0x226e0cd: mov    DWORD PTR [rdi+0x40],eax
    0x226e0d0: ret
    */
    throw "TODO: reconstruct 0x226e0c0";
}
// XP2 pending 0x2320f30
void c6::victory::TieBreaker::SetCategoryReference(const GameCore::Definition::ScoringCategory * categoryReference) {
    /* XP2 assembly
    0x2320f30: mov    QWORD PTR [rdi+0x48],rsi
    0x2320f34: ret
    */
    throw "TODO: reconstruct 0x2320f30";
}
// XP2 pending 0x231e2b0
void c6::victory::TieBreaker::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e2b0: push   r14
    0x231e2b2: push   rbx
    0x231e2b3: push   rax
    0x231e2b4: mov    r14,rsi
    0x231e2b7: mov    rbx,rdi
    0x231e2ba: call   1e60150 <GameCore::Definition::ScoringLineItem::GetTypeName() const@plt>
    0x231e2bf: mov    rdi,rbx
    0x231e2c2: mov    rsi,r14
    0x231e2c5: mov    rdx,rax
    0x231e2c8: add    rsp,0x8
    0x231e2cc: pop    rbx
    0x231e2cd: pop    r14
    0x231e2cf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231e2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamDominationVictory
// XP2 pending 0x23c95d0
c6::victory::TeamDominationVictory::~TeamDominationVictory() {
    /* XP2 assembly
    0x23c95d0: push   rbx
    0x23c95d1: mov    rbx,rdi
    0x23c95d4: call   1e573f0 <GameEffects::Requirements::TeamDominationVictory::~TeamDominationVictory()@plt>
    0x23c95d9: mov    rdi,rbx
    0x23c95dc: pop    rbx
    0x23c95dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c95d0";
}
// XP2 pending 0x23c9040
const char * c6::victory::TeamDominationVictory::GetTypeName() {
    /* XP2 assembly
    0x23c9040: lea    rax,[rip+0xad7afb]        # 2ea0b42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb412>
    0x23c9047: ret
    */
    throw "TODO: reconstruct 0x23c9040";
}
// XP2 pending 0x23c9050
void c6::victory::TeamDominationVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9050: ret
    */
    throw "TODO: reconstruct 0x23c9050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasHighestScore
// XP2 pending 0x2393520
c6::victory::TeamHasHighestScore::~TeamHasHighestScore() {
    /* XP2 assembly
    0x2393520: push   rbx
    0x2393521: mov    rbx,rdi
    0x2393524: call   1f88800 <GameEffects::Requirements::TeamHasHighestScore::~TeamHasHighestScore()@plt>
    0x2393529: mov    rdi,rbx
    0x239352c: pop    rbx
    0x239352d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2393520";
}
// XP2 pending 0x23932b0
const char * c6::victory::TeamHasHighestScore::GetTypeName() {
    /* XP2 assembly
    0x23932b0: lea    rax,[rip+0xb0a1e6]        # 2e9d49d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d6d>
    0x23932b7: ret
    */
    throw "TODO: reconstruct 0x23932b0";
}
// XP2 pending 0x23932c0
void c6::victory::TeamHasHighestScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23932c0: ret
    */
    throw "TODO: reconstruct 0x23932c0";
}
#endif // XP2 scaffold
