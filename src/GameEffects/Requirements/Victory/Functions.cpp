#include "GameEffects/Requirements/Victory/Functions.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/TeamVictory.hpp"

namespace GameEffects::Requirements::Victory {

// Linux XP2 RVA 0x2392830
unsigned CalcTeamPointsSum(const Members* members, const Bindings& data, Metric metric) {
    unsigned sum = 0;
    if (members) for (const auto* player : *members) sum += metric(data, player->GetID());
    return sum;
}

// XP2 pending 0x2392900
void AddStatusIcon(const char* statusName, GameCore::TeamTypes subTeamID, GameEffects::LocalizedString& str, const GameCore::Player::TeamMap& teamsMap, GetScoreFunction scoringFunction) {
    /* XP2 assembly
    0x2392900: push   rbp
    0x2392901: push   r15
    0x2392903: push   r14
    0x2392905: push   rbx
    0x2392906: sub    rsp,0x58
    0x239290a: mov    rbp,rcx
    0x239290d: mov    rbx,rdx
    0x2392910: mov    r15d,esi
    0x2392913: mov    r14,rdi
    0x2392916: xorps  xmm0,xmm0
    0x2392919: movaps XMMWORD PTR [rsp],xmm0
    0x239291d: mov    QWORD PTR [rsp+0x10],0x0
    0x2392926: lea    rdi,[rsp+0x20]
    0x239292b: mov    rsi,r8
    0x239292e: call   1f773f0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function(std::__1::function<unsigned int (GameCore::Player::Instance*)> const&)@plt>
    0x2392933: mov    rdi,rsp
    0x2392936: lea    rdx,[rsp+0x20]
    0x239293b: mov    rsi,rbp
    0x239293e: call   1e0ad30 <GameEffects::Requirements::Victory::CalculatePoints(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2392943: lea    rdi,[rsp+0x20]
    0x2392948: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x239294d: mov    rdi,rsp
    0x2392950: call   1f20890 <GameEffects::Requirements::Victory::FilterByHighestScore(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&)@plt>
    0x2392955: mov    rdi,rsp
    0x2392958: mov    esi,r15d
    0x239295b: call   1e47300 <GameEffects::Requirements::Victory::ContainsTeam(std::__1::vector<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >&, GameCore::TeamTypes)@plt>
    0x2392960: xor    edi,edi
    0x2392962: test   al,al
    0x2392964: je     239297c
    0x2392966: mov    rax,QWORD PTR [rsp+0x8]
    0x239296b: sub    rax,QWORD PTR [rsp]
    0x239296f: xor    edi,edi
    0x2392971: cmp    rax,0x10
    0x2392975: sete   dil
    0x2392979: add    edi,0x1
    0x239297c: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x2392981: mov    rdi,rbx
    0x2392984: mov    rsi,rax
    0x2392987: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x239298c: mov    rdi,rbx
    0x239298f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2392994: mov    rdi,rbx
    0x2392997: mov    esi,eax
    0x2392999: mov    rdx,r14
    0x239299c: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23929a1: mov    rdi,rsp
    0x23929a4: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x23929a9: add    rsp,0x58
    0x23929ad: pop    rbx
    0x23929ae: pop    r14
    0x23929b0: pop    r15
    0x23929b2: pop    rbp
    0x23929b3: ret
    0x23929b4: mov    rbx,rax
    0x23929b7: lea    rdi,[rsp+0x20]
    0x23929bc: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x23929c1: jmp    23929c8
    0x23929c3: jmp    23929c5
    0x23929c5: mov    rbx,rax
    0x23929c8: mov    rdi,rsp
    0x23929cb: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x23929d0: mov    rdi,rbx
    0x23929d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2392900);
}

// Linux XP2 RVA 0x23929e0
void CalculatePoints(TeamScoreVec& points, const Teams& teams, const Bindings& data, Metric metric) {
    TeamScoreVec scores;
    scores.reserve(teams.size());
    for (const auto& [team, members] : teams)
        scores.emplace_back(&members, static_cast<int>(CalcTeamPointsSum(&members, data, metric)));
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2392b30
int GetScoreForTeam(const TeamScoreVec& scores, const Game& game, int team) {
    for (auto [members, score] : scores)
        if (game.GetListTeamID(members) == GameCore::TeamTypes(team)) return score;
    return -1;
}

// Linux XP2 RVA 0x2392ba0
void FilterByHighestScore(TeamScoreVec& scores) {
    auto best = std::ranges::max_element(scores, {}, &TeamScoreVec::value_type::second);
    if (best != scores.end())
        std::erase_if(scores, [high = best->second](auto row) { return row.second != high; });
}

// Linux XP2 RVA 0x2392c40
bool ContainsTeam(const TeamScoreVec& scores, const Game& game, int team) {
    return std::ranges::any_of(scores, [&](auto row) { return game.GetListTeamID(row.first) == GameCore::TeamTypes(team); });
}

// Linux XP2 RVA 0x23930f0
void CalculatePoints(TeamScoreVec& points, const TeamScoreVec& tied, const Bindings& data, Metric metric) {
    TeamScoreVec scores;
    scores.reserve(tied.size());
    for (auto [members, score] : tied)
        scores.emplace_back(members, static_cast<int>(CalcTeamPointsSum(members, data, metric)));
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2393210
int FindLowestPlayerID(const Members* members) {
    int result = -1;
    if (members) for (const auto* player : *members) {
        const int id = player->GetID();
        if (result == -1 || id < result) result = id;
    }
    return result;
}

// Linux XP2 RVA 0x2394980
bool CheckTeamPointsSumLead(const Bindings& data, const Simulation::Requirements::Object& context,
    const Simulation::Requirements::Object& subject, int& points, std::vector<const Members*>& tied, Metric metric) {
    if (!data.IsGame(context)) return false;
    const auto* members = data.TeamPlayers(subject);
    const auto team = data.Team(subject);
    if (!team || !members) return false;
    points = static_cast<int>(CalcTeamPointsSum(members, data, metric));
    for (const auto& [id, other] : data.world.game.GetTeamPlayersMap()) {
        if (int(id) == *team) continue;
        const int score = static_cast<int>(CalcTeamPointsSum(&other, data, metric));
        if (score > points) return false;
        if (score == points) tied.push_back(&other);
    }
    return true;
}

// Linux XP2 RVA 0x2394fa0
bool ScoreTieBreaker(TeamScoreVec& scores, const Simulation::Victory::TeamWorld& world, int team) {
    const auto& game = world.game;
    if (!ContainsTeam(scores, game, team)) return false;
    const auto rank = [&](const GameCore::Definition::ScoringLineItem* item) {
        for (auto& [members, score] : scores) {
            unsigned sum = 0;
            if (members) {
                for (const auto* player : *members) {
                    if (!player) continue;
                    const auto p = player->GetID();
                    sum += item ? world.GetScoring(p).GetRawScore(*item) : world.GetScore(p);
                }
            }
            score = static_cast<int>(sum);
        }
        FilterByHighestScore(scores);
        return ContainsTeam(scores, game, team);
    };
    if (!rank(nullptr)) return false;
    if (scores.size() == 1) return true;
    std::vector<const GameCore::Definition::ScoringLineItem*> items;
    for (const auto& item : world.tie_breakers) items.push_back(&item);
    std::ranges::sort(items, std::greater{}, &GameCore::Definition::ScoringLineItem::GetTieBreakerPriority);
    for (const auto* item : items) {
        if (!rank(item)) return false;
        if (scores.size() == 1) return true;
    }
    // The comparator at 0x23f9060 takes the absolute team ID.
    auto first = std::ranges::min_element(scores, {}, [&](auto row) {
        return std::abs(int(game.GetListTeamID(row.first)));
    });
    return first != scores.end() && game.GetListTeamID(first->first) == GameCore::TeamTypes(team);
}

// Linux XP2 RVA 0x2398b10
void AwardPoints(TeamScoreVec& points, TeamScoreVec& scores) {
    FilterByHighestScore(scores);
    for (auto [members, score] : scores) {
        auto it = std::ranges::find(points, members, &TeamScoreVec::value_type::first);
        if (it == points.end()) points.emplace_back(members, 1);
        else it->second = static_cast<int>(1u + it->second);
    }
}

} // namespace GameEffects::Requirements::Victory
