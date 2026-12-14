#include "c6/resource_requirements.hpp"

#include "c6/found_city.hpp"
#include "c6/plot_yield.hpp"
#include "c6/stockpile.hpp"

namespace c6::requirements {

const PlayerResources* ResourceRequirement::Stock(const PlayerView* p) const {
    if (!p) return nullptr;
    const auto it = resources_.stock.find(p->player.id);
    return it == resources_.stock.end() ? nullptr : it->second;
}

bool ResourceTypeRequirement::Matches(const PlayerView* player, Int resource) const {
    const auto* owner = ResolvePlayer(GetContext());
    return player && owner && &owner->player == &player->player && resource == type_;
}

// Linux XP2 RVA 0x23811d0
bool PlayerHasDesiredLuxury::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = resources_.constructed.Subscribe(
        // Linux XP2 RVA 0x2401bd0
        [this](const plot_yield::Plot* p) { OnLuxuriesChanged(p); });
    handles_[1] = resources_.destroyed.Subscribe(
        // Linux XP2 RVA 0x2401cb0
        [this](const plot_yield::Plot* p) { OnLuxuriesChanged(p); });
    // Linux XP2 RVA 0x2401d90
    auto changed = [this](const plot_yield::Plot* p) { OnLuxuriesChanged(p); };
    handles_[2] = resources_.pillaged.Subscribe(changed);
    handles_[3] = resources_.repaired.Subscribe(changed);
    handles_[4] = resources_.conquered.Subscribe(
        // Linux XP2 RVA 0x2401e70
        [this](Int, const found_city::Record* city) {
            const auto& rules = resources_.plots;
            const auto* p = city ? rules.map.GetPlot(city->identity.location) : nullptr;
            OnLuxuriesChanged(p ? &rules.plots.at(p->index) : nullptr);
        });
    handles_[5] = resources_.enacted.Subscribe(
        // Linux XP2 RVA 0x2401f60
        [this](Int a, Int b) { OnTradeDealChanged(a, b); });
    // Linux XP2 RVA 0x2402040
    auto item = [this](Int a, Int b) { OnTradeDealChanged(a, b); };
    handles_[6] = resources_.expired.Subscribe(item);
    handles_[7] = resources_.reneged.Subscribe(item);
    return true;
}

// Linux XP2 RVA 0x23817d0
State PlayerHasDesiredLuxury::Test() {
    const auto* context = Stock(ResolvePlayer(GetContext()));
    const auto* subject = Stock(ResolvePlayer(GetSubject()));
    if (!context || !subject) return NotMet;
    constexpr std::uint32_t luxury = 0xa9f06a65;
    const auto& definitions = resources_.plots.defs.resources;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        if (GrowthPlots::GetResourceClassTypeHash(definitions[i]) != luxury) continue;
        const Int id = static_cast<Int>(i);
        if (context->GetAvailableResourceAmount(id, true) == 0 &&
            subject->GetAvailableResourceAmount(id, true) > 0) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23818f0
void PlayerHasDesiredLuxury::OnLuxuriesChanged(const plot_yield::Plot* plot) {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (a && b && plot && (plot->owner == a->player.id || plot->owner == b->player.id)) Invalidate();
}

// Linux XP2 RVA 0x2381990
void PlayerHasDesiredLuxury::OnTradeDealChanged(Int first, Int second) {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (a && b && (a->player.id == first || a->player.id == second ||
                   b->player.id == first || b->player.id == second)) Invalidate();
}

// Linux XP2 RVA 0x2384ef0
bool PlayerHasResourceVisibility::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = resources_.visibility.Subscribe(
        // Linux XP2 RVA 0x2403a30
        [this](const PlayerView* p, Int type) { OnPlayerResourceVisibilityChanged(p, type); });
    return true;
}

// Linux XP2 RVA 0x2385080
State PlayerHasResourceVisibility::Test() {
    const auto* owner = ResolvePlayer(GetContext());
    const auto& rules = resources_.plots;
    const auto* p = owner ? rules.players.GetValidPlayer(owner->player.id) : nullptr;
    return p && rules.IsResourceVisible(*p, type_) ? Met : NotMet;
}

// Linux XP2 RVA 0x23850d0
void PlayerHasResourceVisibility::OnPlayerResourceVisibilityChanged(const PlayerView* p, Int type) {
    if (Matches(p, type)) Invalidate();
}

// Linux XP2 RVA 0x23be420
bool PlayerHasResourceOwned::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = resources_.resources.Subscribe(
        // Linux XP2 RVA 0x2414860
        [this](const PlayerView* p, Int type, ResourceOwnership, Int) { OnPlayerResourcesChanged(p, type); });
    return true;
}

// Linux XP2 RVA 0x23be5b0
State PlayerHasResourceOwned::Test() {
    const auto* stock = Stock(ResolvePlayer(GetContext()));
    return stock && stock->HasResource(type_, ResourceOwnership::Owned) ? Met : NotMet;
}

// Linux XP2 RVA 0x23be600
void PlayerHasResourceOwned::OnPlayerResourcesChanged(const PlayerView* player, Int type) {
    if (Matches(player, type)) Invalidate();
}

// Linux XP2 RVA 0x23f30b0
bool PlayerHasResourceImproved::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = resources_.resources.Subscribe(
        // Linux XP2 RVA 0x241a6e0
        [this](const PlayerView* p, Int type, ResourceOwnership, Int) { OnPlayerResourcesChanged(p, type); });
    return true;
}

// Linux XP2 RVA 0x23f3240
State PlayerHasResourceImproved::Test() {
    const auto* p = ResolvePlayer(GetContext());
    if (!p) return NotMet;
    const auto cities = resources_.cities.find(p->player.id);
    if (cities != resources_.cities.end()) {
        for (const auto& area : cities->second)
            if (area.CountLocalResourceTypes(type_, true) > 0) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23f3330
void PlayerHasResourceImproved::OnPlayerResourcesChanged(const PlayerView* p, Int type) {
    if (Matches(p, type)) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasDesiredLuxury
// XP2 pending 0x2381640
c6::requirements::PlayerHasDesiredLuxury::~PlayerHasDesiredLuxury() {
    /* XP2 assembly
    0x2381640: push   rbp
    0x2381641: push   r15
    0x2381643: push   r14
    0x2381645: push   r13
    0x2381647: push   r12
    0x2381649: push   rbx
    0x238164a: sub    rsp,0x18
    0x238164e: mov    rbx,rdi
    0x2381651: mov    rax,QWORD PTR [rip+0x178a4b8]        # 3b0bb10 <vtable for GameEffects::Requirements::PlayerHasDesiredLuxury+0xdf300>
    0x2381658: add    rax,0x10
    0x238165c: mov    QWORD PTR [rbx],rax
    0x238165f: lea    rdi,[rbx+0x88]
    0x2381666: mov    QWORD PTR [rsp],rdi
    0x238166a: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238166f: lea    rdi,[rbx+0x98]
    0x2381676: mov    QWORD PTR [rsp+0x10],rdi
    0x238167b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2381680: lea    rdi,[rbx+0xa8]
    0x2381687: mov    QWORD PTR [rsp+0x8],rdi
    0x238168c: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2381691: lea    r13,[rbx+0xb8]
    0x2381698: mov    rdi,r13
    0x238169b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23816a0: lea    rbp,[rbx+0xc8]
    0x23816a7: mov    rdi,rbp
    0x23816aa: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23816af: lea    r14,[rbx+0xd8]
    0x23816b6: mov    rdi,r14
    0x23816b9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23816be: lea    r15,[rbx+0xe8]
    0x23816c5: mov    rdi,r15
    0x23816c8: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23816cd: lea    r12,[rbx+0xf8]
    0x23816d4: mov    rdi,r12
    0x23816d7: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23816dc: mov    rdi,r12
    0x23816df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23816e4: mov    rdi,r15
    0x23816e7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23816ec: mov    rdi,r14
    0x23816ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23816f4: mov    rdi,rbp
    0x23816f7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23816fc: mov    rdi,r13
    0x23816ff: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381704: mov    rdi,QWORD PTR [rsp+0x8]
    0x2381709: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238170e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2381713: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381718: mov    rdi,QWORD PTR [rsp]
    0x238171c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381721: mov    rdi,rbx
    0x2381724: add    rsp,0x18
    0x2381728: pop    rbx
    0x2381729: pop    r12
    0x238172b: pop    r13
    0x238172d: pop    r14
    0x238172f: pop    r15
    0x2381731: pop    rbp
    0x2381732: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2381737: mov    rbp,rax
    0x238173a: lea    rdi,[rbx+0xf8]
    0x2381741: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381746: lea    rdi,[rbx+0xe8]
    0x238174d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381752: lea    rdi,[rbx+0xd8]
    0x2381759: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238175e: lea    rdi,[rbx+0xc8]
    0x2381765: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238176a: lea    rdi,[rbx+0xb8]
    0x2381771: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381776: lea    rdi,[rbx+0xa8]
    0x238177d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381782: lea    rdi,[rbx+0x98]
    0x2381789: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238178e: mov    rdi,QWORD PTR [rsp]
    0x2381792: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2381797: mov    rdi,rbx
    0x238179a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238179f: mov    rdi,rbp
    0x23817a2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2381640";
}
// XP2 pending 0x23817b0
c6::requirements::PlayerHasDesiredLuxury::~PlayerHasDesiredLuxury() {
    /* XP2 assembly
    0x23817b0: push   rbx
    0x23817b1: mov    rbx,rdi
    0x23817b4: call   1f0ce80 <GameEffects::Requirements::PlayerHasDesiredLuxury::~PlayerHasDesiredLuxury()@plt>
    0x23817b9: mov    rdi,rbx
    0x23817bc: pop    rbx
    0x23817bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23817b0";
}
// XP2 pending 0x23811b0
const char * c6::requirements::PlayerHasDesiredLuxury::GetTypeName() {
    /* XP2 assembly
    0x23811b0: lea    rax,[rip+0xb1b532]        # 2e9c6e9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6fb9>
    0x23811b7: ret
    */
    throw "TODO: reconstruct 0x23811b0";
}
// XP2 pending 0x23811c0
void c6::requirements::PlayerHasDesiredLuxury::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23811c0: ret
    */
    throw "TODO: reconstruct 0x23811c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceImproved
// XP2 pending 0x23f31c0
c6::requirements::PlayerHasResourceImproved::~PlayerHasResourceImproved() {
    /* XP2 assembly
    0x23f31c0: push   r15
    0x23f31c2: push   r14
    0x23f31c4: push   rbx
    0x23f31c5: mov    rbx,rdi
    0x23f31c8: mov    rax,QWORD PTR [rip+0x1718be1]        # 3b0bdb0 <vtable for GameEffects::Requirements::PlayerHasResourceImproved+0xd3db0>
    0x23f31cf: add    rax,0x10
    0x23f31d3: mov    QWORD PTR [rbx],rax
    0x23f31d6: lea    r14,[rbx+0x90]
    0x23f31dd: mov    rdi,r14
    0x23f31e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f31e5: mov    rdi,r14
    0x23f31e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f31ed: mov    rdi,rbx
    0x23f31f0: pop    rbx
    0x23f31f1: pop    r14
    0x23f31f3: pop    r15
    0x23f31f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f31fa: mov    r15,rax
    0x23f31fd: mov    rdi,r14
    0x23f3200: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3205: mov    rdi,rbx
    0x23f3208: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f320d: mov    rdi,r15
    0x23f3210: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f31c0";
}
// XP2 pending 0x23f3220
c6::requirements::PlayerHasResourceImproved::~PlayerHasResourceImproved() {
    /* XP2 assembly
    0x23f3220: push   rbx
    0x23f3221: mov    rbx,rdi
    0x23f3224: call   1eb2860 <GameEffects::Requirements::PlayerHasResourceImproved::~PlayerHasResourceImproved()@plt>
    0x23f3229: mov    rdi,rbx
    0x23f322c: pop    rbx
    0x23f322d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f3220";
}
// XP2 pending 0x23f3090
const char * c6::requirements::PlayerHasResourceImproved::GetTypeName() {
    /* XP2 assembly
    0x23f3090: lea    rax,[rip+0xab245d]        # 2ea54f4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfdc4>
    0x23f3097: ret
    */
    throw "TODO: reconstruct 0x23f3090";
}
// XP2 pending 0x23f30a0
void c6::requirements::PlayerHasResourceImproved::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f30a0: ret
    */
    throw "TODO: reconstruct 0x23f30a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceOwned
// XP2 pending 0x23be530
c6::requirements::PlayerHasResourceOwned::~PlayerHasResourceOwned() {
    /* XP2 assembly
    0x23be530: push   r15
    0x23be532: push   r14
    0x23be534: push   rbx
    0x23be535: mov    rbx,rdi
    0x23be538: mov    rax,QWORD PTR [rip+0x17614b1]        # 3b1f9f0 <vtable for GameEffects::Requirements::PlayerHasResourceOwned+0xeb940>
    0x23be53f: add    rax,0x10
    0x23be543: mov    QWORD PTR [rbx],rax
    0x23be546: lea    r14,[rbx+0x90]
    0x23be54d: mov    rdi,r14
    0x23be550: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23be555: mov    rdi,r14
    0x23be558: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be55d: mov    rdi,rbx
    0x23be560: pop    rbx
    0x23be561: pop    r14
    0x23be563: pop    r15
    0x23be565: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be56a: mov    r15,rax
    0x23be56d: mov    rdi,r14
    0x23be570: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23be575: mov    rdi,rbx
    0x23be578: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23be57d: mov    rdi,r15
    0x23be580: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23be530";
}
// XP2 pending 0x23be590
c6::requirements::PlayerHasResourceOwned::~PlayerHasResourceOwned() {
    /* XP2 assembly
    0x23be590: push   rbx
    0x23be591: mov    rbx,rdi
    0x23be594: call   1ef06d0 <GameEffects::Requirements::PlayerHasResourceOwned::~PlayerHasResourceOwned()@plt>
    0x23be599: mov    rdi,rbx
    0x23be59c: pop    rbx
    0x23be59d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23be590";
}
// XP2 pending 0x23be400
const char * c6::requirements::PlayerHasResourceOwned::GetTypeName() {
    /* XP2 assembly
    0x23be400: lea    rax,[rip+0xae1f37]        # 2ea033e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xac0e>
    0x23be407: ret
    */
    throw "TODO: reconstruct 0x23be400";
}
// XP2 pending 0x23be410
void c6::requirements::PlayerHasResourceOwned::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23be410: ret
    */
    throw "TODO: reconstruct 0x23be410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasResourceVisibility
// XP2 pending 0x2385000
c6::requirements::PlayerHasResourceVisibility::~PlayerHasResourceVisibility() {
    /* XP2 assembly
    0x2385000: push   r15
    0x2385002: push   r14
    0x2385004: push   rbx
    0x2385005: mov    rbx,rdi
    0x2385008: mov    rax,QWORD PTR [rip+0x1798f11]        # 3b1df20 <vtable for GameEffects::Requirements::PlayerHasResourceVisibility+0xf0ef0>
    0x238500f: add    rax,0x10
    0x2385013: mov    QWORD PTR [rbx],rax
    0x2385016: lea    r14,[rbx+0x90]
    0x238501d: mov    rdi,r14
    0x2385020: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2385025: mov    rdi,r14
    0x2385028: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238502d: mov    rdi,rbx
    0x2385030: pop    rbx
    0x2385031: pop    r14
    0x2385033: pop    r15
    0x2385035: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238503a: mov    r15,rax
    0x238503d: mov    rdi,r14
    0x2385040: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385045: mov    rdi,rbx
    0x2385048: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238504d: mov    rdi,r15
    0x2385050: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2385000";
}
// XP2 pending 0x2385060
c6::requirements::PlayerHasResourceVisibility::~PlayerHasResourceVisibility() {
    /* XP2 assembly
    0x2385060: push   rbx
    0x2385061: mov    rbx,rdi
    0x2385064: call   1e25710 <GameEffects::Requirements::PlayerHasResourceVisibility::~PlayerHasResourceVisibility()@plt>
    0x2385069: mov    rdi,rbx
    0x238506c: pop    rbx
    0x238506d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2385060";
}
// XP2 pending 0x2384ed0
const char * c6::requirements::PlayerHasResourceVisibility::GetTypeName() {
    /* XP2 assembly
    0x2384ed0: lea    rax,[rip+0xb17a96]        # 2e9c96d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x723d>
    0x2384ed7: ret
    */
    throw "TODO: reconstruct 0x2384ed0";
}
// XP2 pending 0x2384ee0
void c6::requirements::PlayerHasResourceVisibility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2384ee0: ret
    */
    throw "TODO: reconstruct 0x2384ee0";
}
#endif // XP2 scaffold
