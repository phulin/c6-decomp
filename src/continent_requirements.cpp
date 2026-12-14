#include "c6/continent_requirements.hpp"

#include "c6/congress.hpp"
#include "c6/found_city.hpp"
#include "c6/relations.hpp"
#include "c6/stats.hpp"

namespace c6::requirements {
namespace {
using Int = std::int32_t;

State CheckPercentage(Int count, Int total, CityPercentage rule) {
    const Int ratio = static_cast<Int>(100u * count) / total;
    const Int threshold = rule.percentage_q8 >> 8;
    return (rule.below ? ratio < threshold : ratio > threshold) ? Met : NotMet;
}
}

// Linux XP2 RVA 0x2a5af10
bool ContinentQueries::HasCityOnContinent(Int owner, Int continent) const {
    const auto& list = cities.players.at(owner).continents;
    return std::ranges::find(list, continent) != list.end();
}

const found_city::Player* ContinentRequirement::Cities(Int player) const {
    const auto& players = data_.cities.players;
    const auto it = players.find(player);
    return it == players.end() ? nullptr : &it->second;
}

Int ContinentRequirement::CapitalContinent(Int player) const {
    const auto* cities = Cities(player);
    return cities ? cities->home_continent : -1;
}

// Linux XP2 RVA 0x23bc810
bool PlayerHasCityOnEmergencyPlotContinent::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2413de0
        [this](const PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23bc940
State PlayerHasCityOnEmergencyPlotContinent::Test() {
    const auto* event = world_.emergency ? world_.emergency(GetContext()) : nullptr;
    const auto* subject = ResolvePlayer(GetSubject());
    if (!event || !subject) return NotMet;
    const Int id = subject->player.id;
    const auto* cities = Cities(id);
    if (!cities) return NotMet;
    for (auto index : event->GetData(0)) {
        const auto* p = data_.terrain.map.GetPlot(static_cast<Int>(index));
        if (p && data_.HasCityOnContinent(id, data_.cities.plots.at(p->index).continent)
              && !cities->cities.empty()) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23bcaa0
void PlayerHasCityOnEmergencyPlotContinent::OnPlayerTurnStart(const PlayerView* p) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && p && p->player.id == subject->player.id) Invalidate();
}

// Linux XP2 RVA 0x23b7f30
bool PlayerAttackedContinent::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2411df0
        [this](View a, View b, Int type, bool) { OnWarDeclared(a, b, type); });
    return true;
}

// Linux XP2 RVA 0x23b8060
State PlayerAttackedContinent::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b || a->player.id == b->player.id) return NeverMet;
    const Int owner = a->player.id;
    const Int subject = b->player.id;
    const auto& game = world_.relations;
    for (Int other : data_.alive) {
        if (subject == other || !game.StartedWarWith(subject, other)) continue;
        if (game.GetJointWarTarget(subject, owner) == other) continue;
        const auto war = static_cast<std::uint32_t>(game.GetWarType(subject, other));
        if (war == 0xfb189687u || war == 0x01f4de45u) continue;
        if (CapitalContinent(owner) == CapitalContinent(other)) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23b81d0
void PlayerAttackedContinent::OnWarDeclared(View a, View b, Int) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23c2500
bool PlayerPeacefulOnContinent::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2416050
        [this](View a, View b) { OnPeaceDeclared(a, b); });
    return true;
}

// Linux XP2 RVA 0x23c2630
State PlayerPeacefulOnContinent::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b) return NotMet;
    const Int home = CapitalContinent(a->player.id);
    if (home == -1 || home != CapitalContinent(b->player.id)) return NotMet;
    for (Int id : data_.alive)
        if (world_.relations.StartedWarWith(b->player.id, id) && home == CapitalContinent(id)) return NotMet;
    return Met;
}

// Linux XP2 RVA 0x23c2780
void PlayerPeacefulOnContinent::OnPeaceDeclared(View a, View b) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b84b0
bool PlayerCoastalCities::OnInitialize(const Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2411fb0
        [this](const WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x2412090
    auto occupied = [this](Int old, const WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2412170
        [this](const WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23b88e0
State PlayerCoastalCities::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto* empire = Cities(subject->player.id);
    if (!empire) return NotMet;
    const Int total = static_cast<Int>(empire->cities.size());
    if (total <= 0 || total < (rule_.minimum_q8 >> 8)) return NotMet;
    Int count = 0;
    for (const auto& [id, city] : empire->cities) {
        const auto* plot = data_.terrain.map.GetPlot(city.identity.location);
        if (plot && data_.cities.IsCoastalLand(*plot, -1)) ++count;
    }
    return CheckPercentage(count, total, rule_);
}

// Linux XP2 RVA 0x23b8a40
void PlayerCoastalCities::OnCityBuilt(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23b8ae0
void PlayerCoastalCities::OnCityConquered(Int, const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23b8b80
void PlayerCoastalCities::OnCityDestroyed(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c0e80
bool PlayerMountainCities::OnInitialize(const Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2415790
        [this](const WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x2415870
    auto occupied = [this](Int old, const WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2415950
        [this](const WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23c1310
State PlayerMountainCities::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto* empire = Cities(subject->player.id);
    if (!empire) return NotMet;
    const Int total = static_cast<Int>(empire->cities.size());
    if (total <= 0 || total < (rule_.minimum_q8 >> 8)) return NotMet;
    Int count = 0;
    for (const auto& [id, city] : empire->cities) {
        const auto* plot = data_.terrain.map.GetPlot(city.identity.location);
        if (plot && IsMountainWithinXTiles(*plot, rule_.distance_q8 >> 8)) ++count;
    }
    return CheckPercentage(count, total, rule_);
}

// Linux XP2 RVA 0x23c1470
bool PlayerMountainCities::IsMountainWithinXTiles(const Map::Plot& center, Int distance) const {
    if (distance < 0) return false;
    const auto& map = data_.terrain.map;
    for (Int dq = -distance; dq <= distance; ++dq) {
        for (Int dr = -distance; dr <= distance; ++dr) {
            const auto* p = map.GetPlotFromDeltaWithRangeCheck(center.location, dq, dr, distance);
            if (p && stats::IsMountain(data_.terrain.plots.at(p->index))) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23c1520
void PlayerMountainCities::OnCityBuilt(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c15c0
void PlayerMountainCities::OnCityConquered(Int, const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c1660
void PlayerMountainCities::OnCityDestroyed(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c1e90
bool PlayerOnNonHomeContinent::OnInitialize(const Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2415db0
        [this](const WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x2415e90
    auto occupied = [this](Int old, const WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2415f70
        [this](const WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23c21c0
State PlayerOnNonHomeContinent::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    if (context->player.id == subject->player.id) return NotMet;
    const Int home = CapitalContinent(context->player.id);
    const auto* empire = Cities(subject->player.id);
    if (!empire || home == -1) return NotMet;
    for (const auto& [id, city] : empire->cities) {
        const auto* plot = data_.terrain.map.GetPlot(city.identity.location);
        if (plot && data_.cities.plots.at(plot->index).continent != home) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23c2300
void PlayerOnNonHomeContinent::OnCityBuilt(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c23a0
void PlayerOnNonHomeContinent::OnCityConquered(Int, const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c2440
void PlayerOnNonHomeContinent::OnCityDestroyed(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c2ef0
bool PlayerSharesHomeContinent::OnInitialize(const Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    handles_[0] = signals.built.Subscribe(
        // Linux XP2 RVA 0x24163d0
        [this](const WorkerCityID* city, bool) { OnCityBuilt(city); });
    // Linux XP2 RVA 0x24164b0
    auto occupied = [this](Int old, const WorkerCityID* city) { OnCityConquered(old, city); };
    handles_[1] = signals.occupied.Subscribe(occupied);
    handles_[2] = signals.last_occupied.Subscribe(occupied);
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2416590
        [this](const WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23c3220
State PlayerSharesHomeContinent::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    if (context->player.id == subject->player.id) return NotMet;
    const Int home = CapitalContinent(context->player.id);
    return home == CapitalContinent(subject->player.id) && home != -1 ? Met : NotMet;
}

// Linux XP2 RVA 0x23c32c0
void PlayerSharesHomeContinent::OnCityBuilt(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c3360
void PlayerSharesHomeContinent::OnCityConquered(Int, const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

// Linux XP2 RVA 0x23c3400
void PlayerSharesHomeContinent::OnCityDestroyed(const WorkerCityID* city) {
    if (city && Involves(city->owner)) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAttackedContinent
// XP2 pending 0x23b7fe0
c6::requirements::PlayerAttackedContinent::~PlayerAttackedContinent() {
    /* XP2 assembly
    0x23b7fe0: push   r15
    0x23b7fe2: push   r14
    0x23b7fe4: push   rbx
    0x23b7fe5: mov    rbx,rdi
    0x23b7fe8: mov    rax,QWORD PTR [rip+0x1766841]        # 3b1e830 <vtable for GameEffects::Requirements::PlayerAttackedContinent+0xeba30>
    0x23b7fef: add    rax,0x10
    0x23b7ff3: mov    QWORD PTR [rbx],rax
    0x23b7ff6: lea    r14,[rbx+0x88]
    0x23b7ffd: mov    rdi,r14
    0x23b8000: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8005: mov    rdi,r14
    0x23b8008: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b800d: mov    rdi,rbx
    0x23b8010: pop    rbx
    0x23b8011: pop    r14
    0x23b8013: pop    r15
    0x23b8015: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b801a: mov    r15,rax
    0x23b801d: mov    rdi,r14
    0x23b8020: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8025: mov    rdi,rbx
    0x23b8028: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b802d: mov    rdi,r15
    0x23b8030: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b7fe0";
}
// XP2 pending 0x23b8040
c6::requirements::PlayerAttackedContinent::~PlayerAttackedContinent() {
    /* XP2 assembly
    0x23b8040: push   rbx
    0x23b8041: mov    rbx,rdi
    0x23b8044: call   1e78ae0 <GameEffects::Requirements::PlayerAttackedContinent::~PlayerAttackedContinent()@plt>
    0x23b8049: mov    rdi,rbx
    0x23b804c: pop    rbx
    0x23b804d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b8040";
}
// XP2 pending 0x23b7f10
const char * c6::requirements::PlayerAttackedContinent::GetTypeName() {
    /* XP2 assembly
    0x23b7f10: lea    rax,[rip+0xae7ff2]        # 2e9ff09 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa7d9>
    0x23b7f17: ret
    */
    throw "TODO: reconstruct 0x23b7f10";
}
// XP2 pending 0x23b7f20
void c6::requirements::PlayerAttackedContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b7f20: ret
    */
    throw "TODO: reconstruct 0x23b7f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCoastalCities
// XP2 pending 0x23b87f0
c6::requirements::PlayerCoastalCities::~PlayerCoastalCities() {
    /* XP2 assembly
    0x23b87f0: push   r15
    0x23b87f2: push   r14
    0x23b87f4: push   r13
    0x23b87f6: push   r12
    0x23b87f8: push   rbx
    0x23b87f9: mov    r13,rdi
    0x23b87fc: mov    rax,QWORD PTR [rip+0x175af7d]        # 3b13780 <vtable for GameEffects::Requirements::PlayerCoastalCities+0xe07e0>
    0x23b8803: add    rax,0x10
    0x23b8807: mov    QWORD PTR [r13+0x0],rax
    0x23b880b: lea    r14,[r13+0x88]
    0x23b8812: mov    rdi,r14
    0x23b8815: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b881a: lea    r15,[r13+0x98]
    0x23b8821: mov    rdi,r15
    0x23b8824: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8829: lea    r12,[r13+0xa8]
    0x23b8830: mov    rdi,r12
    0x23b8833: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8838: lea    rbx,[r13+0xb8]
    0x23b883f: mov    rdi,rbx
    0x23b8842: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8847: mov    rdi,rbx
    0x23b884a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b884f: mov    rdi,r12
    0x23b8852: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8857: mov    rdi,r15
    0x23b885a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b885f: mov    rdi,r14
    0x23b8862: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8867: mov    rdi,r13
    0x23b886a: pop    rbx
    0x23b886b: pop    r12
    0x23b886d: pop    r13
    0x23b886f: pop    r14
    0x23b8871: pop    r15
    0x23b8873: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b8878: mov    rbx,rax
    0x23b887b: lea    rdi,[r13+0xb8]
    0x23b8882: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8887: lea    rdi,[r13+0xa8]
    0x23b888e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8893: lea    rdi,[r13+0x98]
    0x23b889a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b889f: mov    rdi,r14
    0x23b88a2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b88a7: mov    rdi,r13
    0x23b88aa: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b88af: mov    rdi,rbx
    0x23b88b2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b87f0";
}
// XP2 pending 0x23b88c0
c6::requirements::PlayerCoastalCities::~PlayerCoastalCities() {
    /* XP2 assembly
    0x23b88c0: push   rbx
    0x23b88c1: mov    rbx,rdi
    0x23b88c4: call   1f74d40 <GameEffects::Requirements::PlayerCoastalCities::~PlayerCoastalCities()@plt>
    0x23b88c9: mov    rdi,rbx
    0x23b88cc: pop    rbx
    0x23b88cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b88c0";
}
// XP2 pending 0x23b8490
const char * c6::requirements::PlayerCoastalCities::GetTypeName() {
    /* XP2 assembly
    0x23b8490: lea    rax,[rip+0xae7acc]        # 2e9ff63 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa833>
    0x23b8497: ret
    */
    throw "TODO: reconstruct 0x23b8490";
}
// XP2 pending 0x23b84a0
void c6::requirements::PlayerCoastalCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b84a0: ret
    */
    throw "TODO: reconstruct 0x23b84a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent
// XP2 pending 0x23bc8c0
c6::requirements::PlayerHasCityOnEmergencyPlotContinent::~PlayerHasCityOnEmergencyPlotContinent() {
    /* XP2 assembly
    0x23bc8c0: push   r15
    0x23bc8c2: push   r14
    0x23bc8c4: push   rbx
    0x23bc8c5: mov    rbx,rdi
    0x23bc8c8: mov    rax,QWORD PTR [rip+0x174ea49]        # 3b0b318 <vtable for GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent+0xd79b8>
    0x23bc8cf: add    rax,0x10
    0x23bc8d3: mov    QWORD PTR [rbx],rax
    0x23bc8d6: lea    r14,[rbx+0x88]
    0x23bc8dd: mov    rdi,r14
    0x23bc8e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc8e5: mov    rdi,r14
    0x23bc8e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc8ed: mov    rdi,rbx
    0x23bc8f0: pop    rbx
    0x23bc8f1: pop    r14
    0x23bc8f3: pop    r15
    0x23bc8f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc8fa: mov    r15,rax
    0x23bc8fd: mov    rdi,r14
    0x23bc900: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc905: mov    rdi,rbx
    0x23bc908: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc90d: mov    rdi,r15
    0x23bc910: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bc8c0";
}
// XP2 pending 0x23bc920
c6::requirements::PlayerHasCityOnEmergencyPlotContinent::~PlayerHasCityOnEmergencyPlotContinent() {
    /* XP2 assembly
    0x23bc920: push   rbx
    0x23bc921: mov    rbx,rdi
    0x23bc924: call   1f2fd40 <GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent::~PlayerHasCityOnEmergencyPlotContinent()@plt>
    0x23bc929: mov    rdi,rbx
    0x23bc92c: pop    rbx
    0x23bc92d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bc920";
}
// XP2 pending 0x23bc7f0
const char * c6::requirements::PlayerHasCityOnEmergencyPlotContinent::GetTypeName() {
    /* XP2 assembly
    0x23bc7f0: lea    rax,[rip+0xae39ed]        # 2ea01e4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaab4>
    0x23bc7f7: ret
    */
    throw "TODO: reconstruct 0x23bc7f0";
}
// XP2 pending 0x23bc800
void c6::requirements::PlayerHasCityOnEmergencyPlotContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bc800: ret
    */
    throw "TODO: reconstruct 0x23bc800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMountainCities
// XP2 pending 0x23c1220
c6::requirements::PlayerMountainCities::~PlayerMountainCities() {
    /* XP2 assembly
    0x23c1220: push   r15
    0x23c1222: push   r14
    0x23c1224: push   r13
    0x23c1226: push   r12
    0x23c1228: push   rbx
    0x23c1229: mov    r13,rdi
    0x23c122c: mov    rax,QWORD PTR [rip+0x17548e5]        # 3b15b18 <vtable for GameEffects::Requirements::PlayerMountainCities+0xe1248>
    0x23c1233: add    rax,0x10
    0x23c1237: mov    QWORD PTR [r13+0x0],rax
    0x23c123b: lea    r14,[r13+0x88]
    0x23c1242: mov    rdi,r14
    0x23c1245: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c124a: lea    r15,[r13+0x98]
    0x23c1251: mov    rdi,r15
    0x23c1254: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1259: lea    r12,[r13+0xa8]
    0x23c1260: mov    rdi,r12
    0x23c1263: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1268: lea    rbx,[r13+0xb8]
    0x23c126f: mov    rdi,rbx
    0x23c1272: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1277: mov    rdi,rbx
    0x23c127a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c127f: mov    rdi,r12
    0x23c1282: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1287: mov    rdi,r15
    0x23c128a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c128f: mov    rdi,r14
    0x23c1292: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1297: mov    rdi,r13
    0x23c129a: pop    rbx
    0x23c129b: pop    r12
    0x23c129d: pop    r13
    0x23c129f: pop    r14
    0x23c12a1: pop    r15
    0x23c12a3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c12a8: mov    rbx,rax
    0x23c12ab: lea    rdi,[r13+0xb8]
    0x23c12b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c12b7: lea    rdi,[r13+0xa8]
    0x23c12be: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c12c3: lea    rdi,[r13+0x98]
    0x23c12ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c12cf: mov    rdi,r14
    0x23c12d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c12d7: mov    rdi,r13
    0x23c12da: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c12df: mov    rdi,rbx
    0x23c12e2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c1220";
}
// XP2 pending 0x23c12f0
c6::requirements::PlayerMountainCities::~PlayerMountainCities() {
    /* XP2 assembly
    0x23c12f0: push   rbx
    0x23c12f1: mov    rbx,rdi
    0x23c12f4: call   1f2daa0 <GameEffects::Requirements::PlayerMountainCities::~PlayerMountainCities()@plt>
    0x23c12f9: mov    rdi,rbx
    0x23c12fc: pop    rbx
    0x23c12fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c12f0";
}
// XP2 pending 0x23c0e60
const char * c6::requirements::PlayerMountainCities::GetTypeName() {
    /* XP2 assembly
    0x23c0e60: lea    rax,[rip+0xadf68e]        # 2ea04f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xadc5>
    0x23c0e67: ret
    */
    throw "TODO: reconstruct 0x23c0e60";
}
// XP2 pending 0x23c0e70
void c6::requirements::PlayerMountainCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c0e70: ret
    */
    throw "TODO: reconstruct 0x23c0e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerOnNonHomeContinent
// XP2 pending 0x23c20d0
c6::requirements::PlayerOnNonHomeContinent::~PlayerOnNonHomeContinent() {
    /* XP2 assembly
    0x23c20d0: push   r15
    0x23c20d2: push   r14
    0x23c20d4: push   r13
    0x23c20d6: push   r12
    0x23c20d8: push   rbx
    0x23c20d9: mov    r13,rdi
    0x23c20dc: mov    rax,QWORD PTR [rip+0x1747f85]        # 3b0a068 <vtable for GameEffects::Requirements::PlayerOnNonHomeContinent+0xd5528>
    0x23c20e3: add    rax,0x10
    0x23c20e7: mov    QWORD PTR [r13+0x0],rax
    0x23c20eb: lea    r14,[r13+0x88]
    0x23c20f2: mov    rdi,r14
    0x23c20f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c20fa: lea    r15,[r13+0x98]
    0x23c2101: mov    rdi,r15
    0x23c2104: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c2109: lea    r12,[r13+0xa8]
    0x23c2110: mov    rdi,r12
    0x23c2113: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c2118: lea    rbx,[r13+0xb8]
    0x23c211f: mov    rdi,rbx
    0x23c2122: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c2127: mov    rdi,rbx
    0x23c212a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c212f: mov    rdi,r12
    0x23c2132: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2137: mov    rdi,r15
    0x23c213a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c213f: mov    rdi,r14
    0x23c2142: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2147: mov    rdi,r13
    0x23c214a: pop    rbx
    0x23c214b: pop    r12
    0x23c214d: pop    r13
    0x23c214f: pop    r14
    0x23c2151: pop    r15
    0x23c2153: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c2158: mov    rbx,rax
    0x23c215b: lea    rdi,[r13+0xb8]
    0x23c2162: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2167: lea    rdi,[r13+0xa8]
    0x23c216e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2173: lea    rdi,[r13+0x98]
    0x23c217a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c217f: mov    rdi,r14
    0x23c2182: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c2187: mov    rdi,r13
    0x23c218a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c218f: mov    rdi,rbx
    0x23c2192: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c20d0";
}
// XP2 pending 0x23c21a0
c6::requirements::PlayerOnNonHomeContinent::~PlayerOnNonHomeContinent() {
    /* XP2 assembly
    0x23c21a0: push   rbx
    0x23c21a1: mov    rbx,rdi
    0x23c21a4: call   1ec25e0 <GameEffects::Requirements::PlayerOnNonHomeContinent::~PlayerOnNonHomeContinent()@plt>
    0x23c21a9: mov    rdi,rbx
    0x23c21ac: pop    rbx
    0x23c21ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c21a0";
}
// XP2 pending 0x23c1e70
const char * c6::requirements::PlayerOnNonHomeContinent::GetTypeName() {
    /* XP2 assembly
    0x23c1e70: lea    rax,[rip+0xade703]        # 2ea057a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xae4a>
    0x23c1e77: ret
    */
    throw "TODO: reconstruct 0x23c1e70";
}
// XP2 pending 0x23c1e80
void c6::requirements::PlayerOnNonHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c1e80: ret
    */
    throw "TODO: reconstruct 0x23c1e80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerPeacefulOnContinent
// XP2 pending 0x23c25b0
c6::requirements::PlayerPeacefulOnContinent::~PlayerPeacefulOnContinent() {
    /* XP2 assembly
    0x23c25b0: push   r15
    0x23c25b2: push   r14
    0x23c25b4: push   rbx
    0x23c25b5: mov    rbx,rdi
    0x23c25b8: mov    rax,QWORD PTR [rip+0x175f5b1]        # 3b21b70 <vtable for GameEffects::Requirements::PlayerPeacefulOnContinent+0xecf60>
    0x23c25bf: add    rax,0x10
    0x23c25c3: mov    QWORD PTR [rbx],rax
    0x23c25c6: lea    r14,[rbx+0x88]
    0x23c25cd: mov    rdi,r14
    0x23c25d0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c25d5: mov    rdi,r14
    0x23c25d8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c25dd: mov    rdi,rbx
    0x23c25e0: pop    rbx
    0x23c25e1: pop    r14
    0x23c25e3: pop    r15
    0x23c25e5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c25ea: mov    r15,rax
    0x23c25ed: mov    rdi,r14
    0x23c25f0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c25f5: mov    rdi,rbx
    0x23c25f8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c25fd: mov    rdi,r15
    0x23c2600: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c25b0";
}
// XP2 pending 0x23c2610
c6::requirements::PlayerPeacefulOnContinent::~PlayerPeacefulOnContinent() {
    /* XP2 assembly
    0x23c2610: push   rbx
    0x23c2611: mov    rbx,rdi
    0x23c2614: call   1eca310 <GameEffects::Requirements::PlayerPeacefulOnContinent::~PlayerPeacefulOnContinent()@plt>
    0x23c2619: mov    rdi,rbx
    0x23c261c: pop    rbx
    0x23c261d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c2610";
}
// XP2 pending 0x23c24e0
const char * c6::requirements::PlayerPeacefulOnContinent::GetTypeName() {
    /* XP2 assembly
    0x23c24e0: lea    rax,[rip+0xade0bc]        # 2ea05a3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xae73>
    0x23c24e7: ret
    */
    throw "TODO: reconstruct 0x23c24e0";
}
// XP2 pending 0x23c24f0
void c6::requirements::PlayerPeacefulOnContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c24f0: ret
    */
    throw "TODO: reconstruct 0x23c24f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerSharesHomeContinent
// XP2 pending 0x23c3130
c6::requirements::PlayerSharesHomeContinent::~PlayerSharesHomeContinent() {
    /* XP2 assembly
    0x23c3130: push   r15
    0x23c3132: push   r14
    0x23c3134: push   r13
    0x23c3136: push   r12
    0x23c3138: push   rbx
    0x23c3139: mov    r13,rdi
    0x23c313c: mov    rax,QWORD PTR [rip+0x1759c2d]        # 3b1cd70 <vtable for GameEffects::Requirements::PlayerSharesHomeContinent+0xe7ef0>
    0x23c3143: add    rax,0x10
    0x23c3147: mov    QWORD PTR [r13+0x0],rax
    0x23c314b: lea    r14,[r13+0x88]
    0x23c3152: mov    rdi,r14
    0x23c3155: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c315a: lea    r15,[r13+0x98]
    0x23c3161: mov    rdi,r15
    0x23c3164: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c3169: lea    r12,[r13+0xa8]
    0x23c3170: mov    rdi,r12
    0x23c3173: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c3178: lea    rbx,[r13+0xb8]
    0x23c317f: mov    rdi,rbx
    0x23c3182: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c3187: mov    rdi,rbx
    0x23c318a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c318f: mov    rdi,r12
    0x23c3192: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c3197: mov    rdi,r15
    0x23c319a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c319f: mov    rdi,r14
    0x23c31a2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c31a7: mov    rdi,r13
    0x23c31aa: pop    rbx
    0x23c31ab: pop    r12
    0x23c31ad: pop    r13
    0x23c31af: pop    r14
    0x23c31b1: pop    r15
    0x23c31b3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c31b8: mov    rbx,rax
    0x23c31bb: lea    rdi,[r13+0xb8]
    0x23c31c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c31c7: lea    rdi,[r13+0xa8]
    0x23c31ce: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c31d3: lea    rdi,[r13+0x98]
    0x23c31da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c31df: mov    rdi,r14
    0x23c31e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c31e7: mov    rdi,r13
    0x23c31ea: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c31ef: mov    rdi,rbx
    0x23c31f2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c3130";
}
// XP2 pending 0x23c3200
c6::requirements::PlayerSharesHomeContinent::~PlayerSharesHomeContinent() {
    /* XP2 assembly
    0x23c3200: push   rbx
    0x23c3201: mov    rbx,rdi
    0x23c3204: call   1f8b550 <GameEffects::Requirements::PlayerSharesHomeContinent::~PlayerSharesHomeContinent()@plt>
    0x23c3209: mov    rdi,rbx
    0x23c320c: pop    rbx
    0x23c320d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c3200";
}
// XP2 pending 0x23c2ed0
const char * c6::requirements::PlayerSharesHomeContinent::GetTypeName() {
    /* XP2 assembly
    0x23c2ed0: lea    rax,[rip+0xadd748]        # 2ea061f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaeef>
    0x23c2ed7: ret
    */
    throw "TODO: reconstruct 0x23c2ed0";
}
// XP2 pending 0x23c2ee0
void c6::requirements::PlayerSharesHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c2ee0: ret
    */
    throw "TODO: reconstruct 0x23c2ee0";
}
#endif // XP2 scaffold
