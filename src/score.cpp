#include "c6/production.hpp"
#include "c6/score.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace c6::score {
namespace {

Int Add(Int a, Int b) {
    return static_cast<Int>(std::int64_t{a} + b);
}

Int Weighted(Int raw, float multiplier) {
    // cvtsi2ss, mulss, cvttss2si. Invalid conversions produce integer indefinite.
    const float product = static_cast<float>(raw) * multiplier;
    return product >= -0x1p31f && product < 0x1p31f
        ? static_cast<Int>(product) : std::numeric_limits<Int>::min();
}

bool Valid(const auto& rows, Int index) {
    return static_cast<std::size_t>(index) < rows.size();
}

template<class T>
const T& Required(const T* input) {
    if (!input) throw std::invalid_argument("missing player score input");
    return *input;
}

} // namespace

std::span<const Category> StandardCategories() {
    static const Category categories[] = {
        {1, {{civics, 3}}},
        {1, {{cities, 5}, {districts, 2}, {population}, {buildings}}},
        {1, {{great_people, 5}}},
        {1, {{religion, 5}, {converted, 2}}},
        {1, {{techs, 2}}},
        {1, {{wonders, 15}}},
        {0}, {0}, {0}, {0}, {0}, {0}, // Inactive scenario categories.
        {1, {{era_score}}}
    };
    return categories;
}

// Linux XP2 RVA 0x2b7c6f0
bool LineItem::IsBuildings() const { return (flags & buildings) != 0; }

// Linux XP2 RVA 0x2b7c5d0
bool LineItem::IsCities() const { return (flags & cities) != 0; }

// Linux XP2 RVA 0x2b7c5e0
bool LineItem::IsCivics() const { return (flags & civics) != 0; }

// Linux XP2 RVA 0x2b7c700
bool LineItem::IsConverted() const { return (flags & converted) != 0; }

// Linux XP2 RVA 0x2b7c5f0
bool LineItem::IsDistricts() const { return (flags & districts) != 0; }

// Linux XP2 RVA 0x2b7c6e0
bool LineItem::IsEraScore() const { return (flags & era_score) != 0; }

// Linux XP2 RVA 0x2b7c670
bool LineItem::IsGoldPerTurn() const { return (flags & gold_per_turn) != 0; }

// Linux XP2 RVA 0x2b7c600
bool LineItem::IsGreatPeople() const { return (flags & great_people) != 0; }

// Linux XP2 RVA 0x2b7c5c0
float LineItem::GetMultiplier() const { return multiplier; }

// Linux XP2 RVA 0x2b7c660
bool LineItem::IsPillage() const { return (flags & pillage) != 0; }

// Linux XP2 RVA 0x2b7c610
bool LineItem::IsPopulation() const { return (flags & population) != 0; }

// Linux XP2 RVA 0x2b7c620
bool LineItem::IsReligion() const { return (flags & religion) != 0; }

// Linux XP2 RVA 0x2b7c680
bool LineItem::IsScoringScenario1() const { return (flags & scenario1) != 0; }

// Linux XP2 RVA 0x2b7c6a0
bool LineItem::IsScoringScenario2() const { return (flags & scenario2) != 0; }

// Linux XP2 RVA 0x2b7c6c0
bool LineItem::IsScoringScenario3() const { return (flags & scenario3) != 0; }

// Linux XP2 RVA 0x2b7c630
bool LineItem::IsTechs() const { return (flags & techs) != 0; }

// Linux XP2 RVA 0x2b7c650
bool LineItem::IsTrade() const { return (flags & trade) != 0; }

// Linux XP2 RVA 0x2b7c640
bool LineItem::IsWonders() const { return (flags & wonders) != 0; }

// Linux XP2 RVA 0x2b7bdd0
Scoring::Scoring(const Player& owner) : player(owner), cached_turn(-1), cached_score(0) {}

// Linux XP2 RVA 0x2b7bf10
Int Scoring::CalculateScore(Int turn, bool force) {
    if (turn == cached_turn && !force) return cached_score;
    cached_score = 0;
    cached_turn = turn;
    for (std::size_t i = 0; i < player.categories.size(); ++i)
        cached_score = Add(cached_score, GetCategoryScore(i));
    return cached_score;
}

// Linux XP2 RVA 0x2b7c1d0
Int Scoring::GetScore(Int turn) const {
    if (turn == cached_turn) return cached_score;
    Int total = 0;
    for (std::size_t i = 0; i < player.categories.size(); ++i)
        total = Add(total, GetCategoryScore(i));
    return total;
}

// Linux XP2 RVA 0x2b7c0f0
Int Scoring::GetCategoryScore(std::size_t index) const {
    const auto& category = player.categories[index];
    Int total = 0;
    if (category.multiplier > 0) {
        for (const auto& item : category.items) {
            if (item.GetMultiplier() > 0)
                total = Add(total, Weighted(GetRawScore(item), item.GetMultiplier()));
        }
    }
    return Weighted(total, category.multiplier);
}

// Linux XP2 RVA 0x2b7c260
Int Scoring::GetRawScore(const LineItem& item) const {
    if (item.IsCities()) return player.GetNumCities();
    if (item.IsCivics())
        return Required(player.culture).GetNumCivicsCompleted(Required(player.game_culture), true);
    if (item.IsDistricts()) return player.GetNumDistrictsCompleted(true, true);
    if (item.IsGreatPeople()) return player.GetNumGreatPeopleEarned();
    if (item.IsPopulation()) return player.GetPopulation();
    if (item.IsReligion()) return player.GetNumBeliefsInReligion();
    if (item.IsTechs()) return Required(player.techs).GetNumTechsResearched(true);
    if (item.IsWonders()) return player.GetNumWonders();
    if (item.IsTrade()) return player.GetOutgoingRouteCapacity();
    if (item.IsPillage()) return player.GetNumtTilesPillaged();
    if (item.IsGoldPerTurn()) {
        const auto& treasury = Required(player.treasury);
        const auto& inputs = Required(player.gold);
        const Int yield = treasury.GetGoldYield(inputs) >> 8;
        const Int maintenance = treasury.GetTotalMaintenance(inputs) >> 8;
        return yield - maintenance;
    }
    if (item.IsScoringScenario1()) return player.GetScoringScenario1();
    if (item.IsScoringScenario2()) return player.GetScoringScenario2();
    if (item.IsScoringScenario3()) return player.GetScoringScenario3();
    if (item.IsEraScore() && player.major)
        return player.eras ? player.eras->GetPlayerCurrentScore(player.id) : 0;
    if (item.IsBuildings()) return player.GetNumBuildingsCompleted();
    if (item.IsConverted())
        return player.faith ? player.faith->GetNumForeignCitiesFollowingReligion(true) : 0;
    return 0;
}

// Linux XP2 RVA 0x2b80280
Int Player::GetNumCities() const {
    return static_cast<Int>(cities.size());
}

// Linux XP2 RVA 0x2b802a0
Int Player::GetPopulation() const {
    Int total = 0;
    for (const auto& view : cities) total = Add(total, view.city.GetPopulation());
    return total;
}

// Linux XP2 RVA 0x2a5b4b0
Int Player::GetNumBuildings(Int type) const {
    Int total = 0;
    for (const auto& view : cities) total += view.buildings.HasBuilding(type);
    return total;
}

// Linux XP2 RVA 0x2b80bb0
Int Player::GetNumBuildingsCompleted() const {
    Int total = 0;
    for (std::size_t i = 0; i < building_definitions.size(); ++i)
        total = Add(total, std::max<Int>(0, GetNumBuildings(static_cast<Int>(i))));
    return total;
}

// Linux XP2 RVA 0x2b80c40
Int Player::GetNumWonders() const {
    Int total = 0;
    for (const auto& view : cities) {
        for (std::size_t i = 0; i < building_definitions.size(); ++i) {
            if (view.buildings.HasBuilding(static_cast<Int>(i)) && building_definitions[i].wonder)
                total = Add(total, 1);
        }
    }
    return total;
}

std::size_t Player::DistrictDefinitionCount() const {
    return zoning ? zoning->definitions.size() : district_definitions.size();
}

// Linux XP2 RVA 0x2be36c0
bool Player::IsSpecialtyDistrict(Int type) const {
    if (zoning) return Valid(zoning->definitions, type) && zoning->definitions[type].present &&
                       zoning->definitions[type].requires_population;
    return Valid(district_definitions, type) && district_definitions[type].requires_population;
}

// Linux XP2 RVA 0x2ae2660
Int Player::GetBuildDistrict(Int type) const {
    if (zoning) return zoning->GetBuildDistrict(type);
    if (type < 0) return -1;
    if (build_districts.empty()) return type;
    return Valid(build_districts, type) ? build_districts[type] : -1;
}

// Linux XP2 RVA 0x2b82100
Int Player::GetNumDistrictsOfType(Int type, bool incomplete, bool replacements, bool pillaged) const {
    Int total = 0;
    if (zoning) {
        for (const auto& [id, district] : zoning->GetList()) {
            if (district->GetType() != type &&
                !(replacements && district->GetType() == GetBuildDistrict(type))) continue;
            if ((district->IsComplete() || incomplete) && (!district->IsPillaged() || pillaged)) ++total;
        }
        return total;
    }
    for (const auto& district : districts) {
        if (district.type != type && !(replacements && district.type == GetBuildDistrict(type)))
            continue;
        if ((district.complete || incomplete) && (!district.pillaged || pillaged)) ++total;
    }
    return total;
}

// Linux XP2 RVA 0x2b82250
Int Player::GetNumDistrictsCompleted(bool specialty, bool replacements) const {
    Int total = 0;
    for (std::size_t i = 0; i < DistrictDefinitionCount(); ++i) {
        const Int type = static_cast<Int>(i);
        if (specialty && !IsSpecialtyDistrict(type)) continue;
        const Int count = GetNumDistrictsOfType(type, false, replacements, true);
        total = Add(total, std::max<Int>(0, count));
    }
    return total;
}

// Linux XP2 RVA 0x2b82470
Int Player::GetNumUniqueDistrictsAvailable(bool specialty) const {
    const auto& player = Required(zoning);
    Int available = 0;
    for (std::size_t i = 0; i < player.definitions.size(); ++i) {
        const Int type = static_cast<Int>(i);
        if (!player.definitions[i].present || (specialty && !IsSpecialtyDistrict(type))) continue;
        if (player.HaveTechAndCivicToZone(type) && player.CanEverZone(type)) ++available;
    }
    return available;
}

// Linux XP2 RVA 0x2b82530
Int Player::GetAverageNumConstructableDistricts() const {
    const auto& player = Required(zoning);
    Int available = 0, completed = 0;
    for (std::size_t i = 0; i < player.definitions.size(); ++i) {
        const Int type = static_cast<Int>(i);
        if (!IsSpecialtyDistrict(type) || !player.HaveTechAndCivicToZone(type) ||
            !player.CanEverZone(type)) continue;
        ++available;
        completed = Add(completed, GetNumDistrictsOfType(type, false, false, true));
    }
    if (!available) return 0;
    // The roster has at most 65536 slots. Its nonnegative average fits in signed Q8.
    const float average = static_cast<float>(completed) / static_cast<float>(available);
    return static_cast<Int>(average * 256.0f);
}

// Linux XP2 RVA 0x29cec40
Int GetNumPeopleReceived(const plot_yield::GreatPeople& people, Int player) {
    return people.CountPeopleReceivedByPlayer(-1, player);
}

// Linux XP2 RVA 0x2b83210
Int Player::GetNumGreatPeopleEarned() const {
    return great_people ? GetNumPeopleReceived(*great_people, id) : 0;
}

// Linux XP2 RVA 0x2b60be0
const religion::ReligionData* Player::GetReligionCreated() const {
    return faith ? faith->game.GetReligionCreatedByPlayer(id) : nullptr;
}

// Linux XP2 RVA 0x2b82e60
Int Player::GetNumBeliefsInReligion() const {
    return GetReligionCreated() ? static_cast<Int>(beliefs.size()) : 0;
}

// Linux XP2 RVA 0x24274d0
Int Player::GetNumtTilesPillaged() const {
    return tiles_pillaged;
}

// Linux XP2 RVA 0x2b95dc0
Int Player::GetOutgoingRouteCapacity() const {
    return outgoing_route_capacity;
}

// Linux XP2 RVA 0x2b95e20
void Player::ChangeOutgoingRouteCapacity(Int delta) {
    if (!delta) return;
    outgoing_route_capacity = Add(outgoing_route_capacity, delta);
    if (report_capacity) report_capacity(id);
}

// Linux XP2 RVA 0x2b7c690
Int Player::GetScoringScenario1() const {
    return scenario1;
}

// Linux XP2 RVA 0x2b7c6b0
Int Player::GetScoringScenario2() const {
    return scenario2;
}

// Linux XP2 RVA 0x2b7c6d0
Int Player::GetScoringScenario3() const {
    return scenario3;
}

// Linux XP2 RVA 0x2cd60b0
void Player::ChangeScoringScenario1(Int delta) {
    scenario1 = Add(scenario1, delta);
}

// Linux XP2 RVA 0x2cd60d0
void Player::ChangeScoringScenario2(Int delta) {
    scenario2 = Add(scenario2, delta);
}

// Linux XP2 RVA 0x2cd60f0
void Player::ChangeScoringScenario3(Int delta) {
    scenario3 = Add(scenario3, delta);
}

// Linux XP2 RVA 0x299fbe0
PlayerScores::PlayerScores(const PlayerScores&) = default;

// Linux XP2 RVA 0x299ff10
PlayerScores::PlayerScores(PlayerScores&&) noexcept = default;

// Linux XP2 RVA 0x299faa0
PlayerScores& PlayerScores::operator=(const PlayerScores&) = default;

// Linux XP2 RVA 0x29a0090
PlayerScores& PlayerScores::operator=(PlayerScores&&) noexcept = default;

// Linux XP2 RVA 0x29941d0
PlayerScores::PlayerScores() {
    Reset();
}

// Linux XP2 RVA 0x2994200
void PlayerScores::Reset() {
    points.assign(22, 0);
    modifiers.fill(0);
}

// Linux XP2 RVA 0x2994250
Int PlayerScores::GetTotalScore() const {
    Int total = 0;
    for (Int value : points) total = Add(total, value);
    return total;
}

// Linux XP2 RVA 0x2996880
Int Eras::GetPlayerCurrentScore(Int player) const {
    return Valid(current, player) ? current[player].GetTotalScore() : 0;
}

// Linux XP2 RVA 0x29968d0
Int Eras::GetPlayerPreviousScore(Int player) const {
    return Valid(previous, player) ? previous[player].GetTotalScore() : 0;
}

// Linux XP2 RVA 0x2998080
void Eras::ChangeEraScore(Int player, Int delta, Int score_type) {
    if (!Valid(current, player) || !Valid(current[player].points, score_type)) return;
    auto& value = current[player].points[score_type];
    value = Add(value, delta);
    if (report) report(player, delta);
    if (delta <= 0 || !is_human || !is_human(player)) return;

    // The switch at 0x299829c skips 7, 18 and 19 within the range 1..20.
    if (score_type >= 1 && score_type <= 20 && score_type != 7 &&
        score_type != 18 && score_type != 19 && quest_recorded)
        quest_recorded(player, score_type);
}

// Linux XP2 RVA 0x2996bb0
void Eras::ChangeExtraScorePerPrideMoment(Int player, Int delta) {
    if (Valid(extra_per_pride_moment, player))
        extra_per_pride_moment[player] = Add(extra_per_pride_moment[player], delta);
}

// Linux XP2 RVA 0x2996c00
Int Eras::GetExtraScorePerPrideMoment(Int player) const {
    return Valid(extra_per_pride_moment, player) ? extra_per_pride_moment[player] : 0;
}

// Linux XP2 RVA 0x2996c40
void Eras::SetMinScoreForExtraEraScore(Int player, Int minimum) {
    if (Valid(minimum_for_extra, player)) minimum_for_extra[player] = minimum;
}

// Linux XP2 RVA 0x2996c90
Int Eras::GetMinScoreForExtraEraScore(Int player) const {
    return Valid(minimum_for_extra, player) ? minimum_for_extra[player] : 0;
}

} // namespace c6::score

#if 0 // XP2 scaffold
// GameCore::Game::Eras::PlayerScores
// XP2 pending 0x299e170
c6::score::PlayerScores::~PlayerScores() {
    /* XP2 assembly
    0x299e170: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x299e170";
}
// XP2 pending 0x2994290
String::Basic c6::score::PlayerScores::GetLogString() const {
    /* XP2 assembly
    0x2994290: push   rbp
    0x2994291: push   r15
    0x2994293: push   r14
    0x2994295: push   r13
    0x2994297: push   r12
    0x2994299: push   rbx
    0x299429a: sub    rsp,0x18
    0x299429e: mov    r12,rsi
    0x29942a1: mov    r14,rdi
    0x29942a4: mov    rdi,r12
    0x29942a7: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x29942ac: cmp    eax,0x16
    0x29942af: jne    299436d
    0x29942b5: lea    rbx,[rip+0x468a96]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29942bc: lea    rdi,[rsp+0x10]
    0x29942c1: mov    rsi,rbx
    0x29942c4: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29942c9: lea    rdi,[rsp+0x8]
    0x29942ce: mov    rsi,rbx
    0x29942d1: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29942d6: lea    r15,[rip+0x5a2916]        # 2f36bf3 <typeinfo name for GameCore::Game::Climate::Manager::FindRequiredTilesAroundPlot(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<bool (GameCore::Map::Plot::Instance const*)>, eastl::vector<int, eastl::allocator>&) const::$_7+0x3b3>
    0x29942dd: lea    rbx,[rsp+0x8]
    0x29942e2: lea    r13,[rsp+0x10]
    0x29942e7: xor    ebp,ebp
    0x29942e9: nop    DWORD PTR [rax+0x0]
    0x29942f0: mov    rdi,r12
    0x29942f3: mov    esi,ebp
    0x29942f5: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x29942fa: mov    edx,DWORD PTR [rax]
    0x29942fc: xor    eax,eax
    0x29942fe: mov    rdi,rbx
    0x2994301: mov    rsi,r15
    0x2994304: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2994309: mov    rdi,r13
    0x299430c: mov    rsi,rbx
    0x299430f: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2994314: add    ebp,0x1
    0x2994317: cmp    ebp,0x16
    0x299431a: jb     29942f0
    0x299431c: mov    rdi,r12
    0x299431f: call   1ee2fc0 <GameCore::Game::Eras::PlayerScores::GetTotalScore() const@plt>
    0x2994324: mov    ecx,eax
    0x2994326: lea    rsi,[rip+0x5a026f]        # 2f3459c <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2dc>
    0x299432d: lea    rdi,[rsp+0x8]
    0x2994332: xor    eax,eax
    0x2994334: mov    edx,ecx
    0x2994336: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x299433b: lea    rdi,[rsp+0x10]
    0x2994340: lea    rsi,[rsp+0x8]
    0x2994345: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x299434a: lea    rsi,[rsp+0x10]
    0x299434f: mov    rdi,r14
    0x2994352: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2994357: lea    rdi,[rsp+0x8]
    0x299435c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2994361: lea    rdi,[rsp+0x10]
    0x2994366: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x299436b: jmp    299437c
    0x299436d: lea    rsi,[rip+0x4689de]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2994374: mov    rdi,r14
    0x2994377: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x299437c: mov    rax,r14
    0x299437f: add    rsp,0x18
    0x2994383: pop    rbx
    0x2994384: pop    r12
    0x2994386: pop    r13
    0x2994388: pop    r14
    0x299438a: pop    r15
    0x299438c: pop    rbp
    0x299438d: ret
    0x299438e: jmp    2994395
    0x2994390: mov    rbx,rax
    0x2994393: jmp    29943a2
    0x2994395: mov    rbx,rax
    0x2994398: lea    rdi,[rsp+0x8]
    0x299439d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29943a2: lea    rdi,[rsp+0x10]
    0x29943a7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29943ac: mov    rdi,rbx
    0x29943af: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2994290";
}
// XP2 pending 0x29943c0
AutoVariableString c6::score::PlayerScores::toString() const {
    /* XP2 assembly
    0x29943c0: push   rbp
    0x29943c1: push   r15
    0x29943c3: push   r14
    0x29943c5: push   r13
    0x29943c7: push   r12
    0x29943c9: push   rbx
    0x29943ca: sub    rsp,0x78
    0x29943ce: mov    rbx,rsi
    0x29943d1: mov    r14,rdi
    0x29943d4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29943d9: mov    esi,0x200
    0x29943de: mov    rdi,r14
    0x29943e1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29943e6: lea    rsi,[rip+0x468965]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29943ed: lea    rdi,[rsp+0x58]
    0x29943f2: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x29943f7: lea    rsi,[rsp+0x58]
    0x29943fc: mov    rdi,r14
    0x29943ff: call   1f1c8b0 <AutoVariableString::operator=(AutoVariableString const&)@plt>
    0x2994404: lea    rdi,[rsp+0x58]
    0x2994409: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x299440e: lea    rsi,[rip+0x5a57fc]        # 2f39c11 <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x31>
    0x2994415: mov    rdi,r14
    0x2994418: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x299441d: mov    rdi,r14
    0x2994420: mov    rsi,rbx
    0x2994423: call   1f35ba0 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<int, eastl::allocator> >(AutoVariableString&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2994428: mov    edx,DWORD PTR [rbx+0x30]
    0x299442b: mov    ecx,DWORD PTR [rbx+0x20]
    0x299442e: mov    r8d,DWORD PTR [rbx+0x24]
    0x2994432: mov    r9d,DWORD PTR [rbx+0x28]
    0x2994436: mov    eax,DWORD PTR [rbx+0x2c]
    0x2994439: mov    QWORD PTR [rsp+0x50],rax
    0x299443e: mov    eax,DWORD PTR [rbx+0x34]
    0x2994441: mov    QWORD PTR [rsp+0x48],rax
    0x2994446: mov    eax,DWORD PTR [rbx+0x38]
    0x2994449: mov    QWORD PTR [rsp+0x40],rax
    0x299444e: mov    eax,DWORD PTR [rbx+0x3c]
    0x2994451: mov    QWORD PTR [rsp+0x38],rax
    0x2994456: mov    eax,DWORD PTR [rbx+0x40]
    0x2994459: mov    QWORD PTR [rsp+0x30],rax
    0x299445e: mov    eax,DWORD PTR [rbx+0x44]
    0x2994461: mov    QWORD PTR [rsp+0x28],rax
    0x2994466: mov    eax,DWORD PTR [rbx+0x48]
    0x2994469: mov    QWORD PTR [rsp+0x20],rax
    0x299446e: mov    eax,DWORD PTR [rbx+0x4c]
    0x2994471: mov    QWORD PTR [rsp+0x18],rax
    0x2994476: mov    eax,DWORD PTR [rbx+0x50]
    0x2994479: mov    QWORD PTR [rsp+0x10],rax
    0x299447e: mov    eax,DWORD PTR [rbx+0x54]
    0x2994481: mov    QWORD PTR [rsp+0x8],rax
    0x2994486: mov    r13d,DWORD PTR [rbx+0x58]
    0x299448a: mov    ebp,DWORD PTR [rbx+0x5c]
    0x299448d: mov    r10d,DWORD PTR [rbx+0x60]
    0x2994491: mov    r11d,DWORD PTR [rbx+0x64]
    0x2994495: mov    r15d,DWORD PTR [rbx+0x68]
    0x2994499: mov    r12d,DWORD PTR [rbx+0x6c]
    0x299449d: mov    ebx,DWORD PTR [rbx+0x70]
    0x29944a0: sub    rsp,0x8
    0x29944a4: lea    rsi,[rip+0x5a5774]        # 2f39c1f <typeinfo name for GameCore::Game::Eras::SubscribeToSignals()::$_0+0x3f>
    0x29944ab: mov    eax,0x0
    0x29944b0: mov    rdi,r14
    0x29944b3: push   rbx
    0x29944b4: push   r12
    0x29944b6: push   r15
    0x29944b8: push   r11
    0x29944ba: push   r10
    0x29944bc: push   rbp
    0x29944bd: push   r13
    0x29944bf: push   QWORD PTR [rsp+0x48]
    0x29944c3: push   QWORD PTR [rsp+0x58]
    0x29944c7: push   QWORD PTR [rsp+0x68]
    0x29944cb: push   QWORD PTR [rsp+0x78]
    0x29944cf: push   QWORD PTR [rsp+0x88]
    0x29944d6: push   QWORD PTR [rsp+0x98]
    0x29944dd: push   QWORD PTR [rsp+0xa8]
    0x29944e4: push   QWORD PTR [rsp+0xb8]
    0x29944eb: push   QWORD PTR [rsp+0xc8]
    0x29944f2: push   QWORD PTR [rsp+0xd8]
    0x29944f9: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x29944fe: add    rsp,0x90
    0x2994505: mov    rax,r14
    0x2994508: add    rsp,0x78
    0x299450c: pop    rbx
    0x299450d: pop    r12
    0x299450f: pop    r13
    0x2994511: pop    r14
    0x2994513: pop    r15
    0x2994515: pop    rbp
    0x2994516: ret
    0x2994517: mov    rbx,rax
    0x299451a: lea    rdi,[rsp+0x58]
    0x299451f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2994524: jmp    299452b
    0x2994526: jmp    2994528
    0x2994528: mov    rbx,rax
    0x299452b: mov    rdi,r14
    0x299452e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2994533: mov    rdi,rbx
    0x2994536: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29943c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Scoring
// XP2 pending 0x2b7bf00
c6::score::Scoring::~Scoring() {
    /* XP2 assembly
    0x2b7bf00: ret
    */
    throw "TODO: reconstruct 0x2b7bf00";
}
#endif // XP2 scaffold
