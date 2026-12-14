#include "c6/governor_requirements.hpp"
#include "c6/requirement_system.hpp"

namespace c6::governors {
namespace req = requirements;

void GovernorSignals::Dispatch(Signal event, const Instance& governor, Site* city, Int promotion) {
    switch (event) {
    case Signal::established: established.Emit(*city); break;
    case Signal::assigned: assigned.Emit(*city); break;
    case Signal::removed: removed.Emit(*city); break;
    case Signal::promoted: promoted.Emit(governor, promotion); break;
    case Signal::appointed: break;
    }
}

bool GovernorQueries::Register(modifiers::RequirementSystem& system, Hash type, std::string_view name) const {
    if (name == CityHasGovernor::GetTypeName())
        system.leaf_types[type].create = [q = *this] { return std::make_shared<CityHasGovernor>(q); };
    else if (name == CityHasGovernorWithXTitles::GetTypeName())
        system.leaf_types[type].create = [q = *this] { return std::make_shared<CityHasGovernorWithXTitles>(q); };
    else if (name == CityHasSpecificGovernorPromotion::GetTypeName())
        system.leaf_types[type].create = [q = *this] {
            return std::make_shared<CityHasSpecificGovernorPromotion>(q, -1);
        };
    else return false;
    return true;
}

GovernorRequirement::~GovernorRequirement() { Unsubscribe(); }

void GovernorRequirement::Unsubscribe() {
    if (auto stop = std::exchange(third_, {})) stop();
    if (auto stop = std::exchange(second_, {})) stop();
    if (auto stop = std::exchange(first_, {})) stop();
}

// Linux XP2 RVA 0x2429930
bool Instance::IsEstablished() const { return established; }

const Instance* GovernorRequirement::Assigned() const {
    auto view = queries_.city(GetSubject());
    if (!view) view = queries_.city(GetContext());
    if (!view || !*view) return nullptr;
    const auto* manager = queries_.player((*view)->identity.owner);
    const auto* governor = manager ? manager->GetAssignedGovernor(**view) : nullptr;
    if (!governor || (!governor->IsEstablished() && require_established_)) return nullptr;
    return governor;
}

void GovernorRequirement::CheckCity(const Site& site) {
    auto view = queries_.city(GetSubject());
    if (view && *view && (*view)->key() == site.key()) Invalidate();
}

// Linux XP2 RVA 0x23b1130
std::string_view CityHasGovernor::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_GOVERNOR";
}

// Linux XP2 RVA 0x23b1150
bool CityHasGovernor::OnInitialize(const req::Parameters& parameters) {
    Unsubscribe();
    if (queries_.arguments) {
        const auto args = queries_.arguments(parameters);
        require_established_ = args.established.value_or(true);
    }
    first_ = queries_.signals.established.Subscribe(
        // Linux XP2 RVA 0x240f930
        [this](const Site& site) { OnGovernorEstablished(site); });
    second_ = queries_.signals.assigned.Subscribe(
        // Linux XP2 RVA 0x240fa10
        [this](const Site& site) { OnGovernorAssigned(site); });
    third_ = queries_.signals.removed.Subscribe(
        // Linux XP2 RVA 0x240faf0
        [this](const Site& site) { OnGovernorRemoved(site); });
    return true;
}

// Linux XP2 RVA 0x23b1430
req::State CityHasGovernor::Test() { return Assigned() ? req::Met : req::NotMet; }

// Linux XP2 RVA 0x23b14c0
void CityHasGovernor::OnGovernorEstablished(const Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b1540
void CityHasGovernor::OnGovernorAssigned(const Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b15c0
void CityHasGovernor::OnGovernorRemoved(const Site& site) { CheckCity(site); }

CityHasGovernorWithXTitles::CityHasGovernorWithXTitles(GovernorQueries queries,
    std::optional<Int> amount_q8, std::optional<bool> established)
    : GovernorRequirement(std::move(queries), established), amount_q8_(amount_q8) {}

// Linux XP2 RVA 0x23b1640
std::string_view CityHasGovernorWithXTitles::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_GOVERNOR_WITH_X_TITLES";
}

// Linux XP2 RVA 0x23b1660
bool CityHasGovernorWithXTitles::OnInitialize(const req::Parameters& parameters) {
    Unsubscribe();
    if (queries_.arguments) {
        const auto args = queries_.arguments(parameters);
        require_established_ = args.established.value_or(true);
        amount_q8_ = args.amount_q8;
    }
    titles_ = amount_q8_.value_or(0) >> 8;
    first_ = queries_.signals.established.Subscribe(
        // Linux XP2 RVA 0x240fbd0
        [this](const Site& site) { OnGovernorEstablished(site); });
    second_ = queries_.signals.removed.Subscribe(
        // Linux XP2 RVA 0x240fcb0
        [this](const Site& site) { OnGovernorRemoved(site); });
    third_ = queries_.signals.promoted.Subscribe(
        // Linux XP2 RVA 0x240fd90
        [this](const Instance& governor, Int promotion) { OnGovernorPromoted(governor, promotion); });
    return true;
}

// Linux XP2 RVA 0x23b19b0
req::State CityHasGovernorWithXTitles::Test() {
    const auto* governor = Assigned();
    return governor && governor->GetNumTitles() >= titles_ ? req::Met : req::NotMet;
}

// Linux XP2 RVA 0x23b1a50
void CityHasGovernorWithXTitles::OnGovernorEstablished(const Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b1ad0
void CityHasGovernorWithXTitles::OnGovernorRemoved(const Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b1b50
void CityHasGovernorWithXTitles::OnGovernorPromoted(const Instance&, Int) { Invalidate(); }

CityHasSpecificGovernorPromotion::CityHasSpecificGovernorPromotion(
    GovernorQueries queries, Int promotion, std::optional<bool> established)
    : GovernorRequirement(std::move(queries), established), promotion_(promotion) {}

// Linux XP2 RVA 0x23b1fa0
std::string_view CityHasSpecificGovernorPromotion::GetTypeName() {
    return "REQUIREMENT_CITY_HAS_SPECIFIC_GOVERNOR_PROMOTION_TYPE";
}

// Linux XP2 RVA 0x23b1fc0
bool CityHasSpecificGovernorPromotion::OnInitialize(const req::Parameters& parameters) {
    Unsubscribe();
    if (queries_.arguments) {
        const auto args = queries_.arguments(parameters);
        require_established_ = args.established.value_or(true);
        promotion_ = args.promotion;
    }
    first_ = queries_.signals.established.Subscribe(
        // Linux XP2 RVA 0x2410030
        [this](const Site& site) { OnGovernorEstablished(site); });
    second_ = queries_.signals.removed.Subscribe(
        // Linux XP2 RVA 0x2410110
        [this](const Site& site) { OnGovernorRemoved(site); });
    return true;
}

// Linux XP2 RVA 0x23b2230
req::State CityHasSpecificGovernorPromotion::Test() {
    const auto* governor = Assigned();
    return governor && static_cast<Hash>(promotion_) < governor->promotions.size() &&
           governor->HasPromotion(promotion_) ? req::Met : req::NotMet;
}

// Linux XP2 RVA 0x23b22e0
void CityHasSpecificGovernorPromotion::OnGovernorEstablished(const Site& site) { CheckCity(site); }

// Linux XP2 RVA 0x23b2360
void CityHasSpecificGovernorPromotion::OnGovernorRemoved(const Site& site) { CheckCity(site); }

} // namespace c6::governors

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasGovernor
// XP2 pending 0x23b1360
c6::governors::CityHasGovernor::~CityHasGovernor() {
    /* XP2 assembly
    0x23b1360: push   r15
    0x23b1362: push   r14
    0x23b1364: push   r12
    0x23b1366: push   rbx
    0x23b1367: push   rax
    0x23b1368: mov    r12,rdi
    0x23b136b: mov    rax,QWORD PTR [rip+0x1768a16]        # 3b19d88 <vtable for GameEffects::Requirements::CityHasGovernor+0xe8168>
    0x23b1372: add    rax,0x10
    0x23b1376: mov    QWORD PTR [r12],rax
    0x23b137a: lea    r14,[r12+0x90]
    0x23b1382: mov    rdi,r14
    0x23b1385: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b138a: lea    r15,[r12+0xa0]
    0x23b1392: mov    rdi,r15
    0x23b1395: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b139a: lea    rbx,[r12+0xb0]
    0x23b13a2: mov    rdi,rbx
    0x23b13a5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b13aa: mov    rdi,rbx
    0x23b13ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13b2: mov    rdi,r15
    0x23b13b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13ba: mov    rdi,r14
    0x23b13bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13c2: mov    rdi,r12
    0x23b13c5: add    rsp,0x8
    0x23b13c9: pop    rbx
    0x23b13ca: pop    r12
    0x23b13cc: pop    r14
    0x23b13ce: pop    r15
    0x23b13d0: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b13d5: mov    rbx,rax
    0x23b13d8: lea    rdi,[r12+0xb0]
    0x23b13e0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13e5: lea    rdi,[r12+0xa0]
    0x23b13ed: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13f2: mov    rdi,r14
    0x23b13f5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b13fa: mov    rdi,r12
    0x23b13fd: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b1402: mov    rdi,rbx
    0x23b1405: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b1360";
}
// XP2 pending 0x23b1410
c6::governors::CityHasGovernor::~CityHasGovernor() {
    /* XP2 assembly
    0x23b1410: push   rbx
    0x23b1411: mov    rbx,rdi
    0x23b1414: call   1f33b80 <GameEffects::Requirements::CityHasGovernor::~CityHasGovernor()@plt>
    0x23b1419: mov    rdi,rbx
    0x23b141c: pop    rbx
    0x23b141d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b1410";
}
// XP2 pending 0x23b1140
void c6::governors::CityHasGovernor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b1140: ret
    */
    throw "TODO: reconstruct 0x23b1140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasGovernorWithXTitles
// XP2 pending 0x23b18e0
c6::governors::CityHasGovernorWithXTitles::~CityHasGovernorWithXTitles() {
    /* XP2 assembly
    0x23b18e0: push   r15
    0x23b18e2: push   r14
    0x23b18e4: push   r12
    0x23b18e6: push   rbx
    0x23b18e7: push   rax
    0x23b18e8: mov    r12,rdi
    0x23b18eb: mov    rax,QWORD PTR [rip+0x176275e]        # 3b14050 <vtable for GameEffects::Requirements::CityHasGovernorWithXTitles+0xe2360>
    0x23b18f2: add    rax,0x10
    0x23b18f6: mov    QWORD PTR [r12],rax
    0x23b18fa: lea    r14,[r12+0x90]
    0x23b1902: mov    rdi,r14
    0x23b1905: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b190a: lea    r15,[r12+0xa0]
    0x23b1912: mov    rdi,r15
    0x23b1915: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b191a: lea    rbx,[r12+0xb0]
    0x23b1922: mov    rdi,rbx
    0x23b1925: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b192a: mov    rdi,rbx
    0x23b192d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1932: mov    rdi,r15
    0x23b1935: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b193a: mov    rdi,r14
    0x23b193d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1942: mov    rdi,r12
    0x23b1945: add    rsp,0x8
    0x23b1949: pop    rbx
    0x23b194a: pop    r12
    0x23b194c: pop    r14
    0x23b194e: pop    r15
    0x23b1950: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b1955: mov    rbx,rax
    0x23b1958: lea    rdi,[r12+0xb0]
    0x23b1960: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1965: lea    rdi,[r12+0xa0]
    0x23b196d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b1972: mov    rdi,r14
    0x23b1975: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b197a: mov    rdi,r12
    0x23b197d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b1982: mov    rdi,rbx
    0x23b1985: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b18e0";
}
// XP2 pending 0x23b1990
c6::governors::CityHasGovernorWithXTitles::~CityHasGovernorWithXTitles() {
    /* XP2 assembly
    0x23b1990: push   rbx
    0x23b1991: mov    rbx,rdi
    0x23b1994: call   1e83880 <GameEffects::Requirements::CityHasGovernorWithXTitles::~CityHasGovernorWithXTitles()@plt>
    0x23b1999: mov    rdi,rbx
    0x23b199c: pop    rbx
    0x23b199d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b1990";
}
// XP2 pending 0x23b1650
void c6::governors::CityHasGovernorWithXTitles::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b1650: ret
    */
    throw "TODO: reconstruct 0x23b1650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityHasSpecificGovernorPromotion
// XP2 pending 0x23b2190
c6::governors::CityHasSpecificGovernorPromotion::~CityHasSpecificGovernorPromotion() {
    /* XP2 assembly
    0x23b2190: push   r15
    0x23b2192: push   r14
    0x23b2194: push   rbx
    0x23b2195: mov    r15,rdi
    0x23b2198: mov    rax,QWORD PTR [rip+0x176a969]        # 3b1cb08 <vtable for GameEffects::Requirements::CityHasSpecificGovernorPromotion+0xeac78>
    0x23b219f: add    rax,0x10
    0x23b21a3: mov    QWORD PTR [r15],rax
    0x23b21a6: lea    r14,[r15+0x90]
    0x23b21ad: mov    rdi,r14
    0x23b21b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b21b5: lea    rbx,[r15+0xa0]
    0x23b21bc: mov    rdi,rbx
    0x23b21bf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b21c4: mov    rdi,rbx
    0x23b21c7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b21cc: mov    rdi,r14
    0x23b21cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b21d4: mov    rdi,r15
    0x23b21d7: pop    rbx
    0x23b21d8: pop    r14
    0x23b21da: pop    r15
    0x23b21dc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b21e1: mov    rbx,rax
    0x23b21e4: lea    rdi,[r15+0xa0]
    0x23b21eb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b21f0: mov    rdi,r14
    0x23b21f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b21f8: mov    rdi,r15
    0x23b21fb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b2200: mov    rdi,rbx
    0x23b2203: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b2190";
}
// XP2 pending 0x23b2210
c6::governors::CityHasSpecificGovernorPromotion::~CityHasSpecificGovernorPromotion() {
    /* XP2 assembly
    0x23b2210: push   rbx
    0x23b2211: mov    rbx,rdi
    0x23b2214: call   1e53b10 <GameEffects::Requirements::CityHasSpecificGovernorPromotion::~CityHasSpecificGovernorPromotion()@plt>
    0x23b2219: mov    rdi,rbx
    0x23b221c: pop    rbx
    0x23b221d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b2210";
}
// XP2 pending 0x23b1fb0
void c6::governors::CityHasSpecificGovernorPromotion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b1fb0: ret
    */
    throw "TODO: reconstruct 0x23b1fb0";
}
#endif // XP2 scaffold
