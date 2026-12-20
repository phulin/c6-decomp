#include "GameEffects/Requirements/TeamHasMostWMDCityHits.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Processor.hpp"
#include <EASTL/vector.h>
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameEffects/Requirements/WMD.hpp"

namespace {
const GameEffects::ITeamInterface* WMDTeam(const GameEffects::IRequirement::Object& subject) {
    auto* object = const_cast<GameEffects::IModifierObject*>(subject.get());
    if (!object) return nullptr;
    const auto* team = object->QueryInterface<GameEffects::ITeamInterface>();
    return team ? team : object->QueryInterface<GameEffects::ITeamInterface>();
}
}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2395250
const char* TeamHasMostWMDCityHits::GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_WMD_CITY_HITS"; }

// Linux XP2 RVA 0x2395260
void TeamHasMostWMDCityHits::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2395270
void TeamHasMostWMDCityHits::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2395270: push   rbp
    0x2395271: push   r15
    0x2395273: push   r14
    0x2395275: push   r12
    0x2395277: push   rbx
    0x2395278: sub    rsp,0x30
    0x239527c: mov    r15,rsi
    0x239527f: mov    r12,rdi
    0x2395282: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2395287: mov    rbx,rax
    0x239528a: mov    rdi,QWORD PTR [rbx]
    0x239528d: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2395292: mov    r14,rax
    0x2395295: test   r14,r14
    0x2395298: je     2395408
    0x239529e: mov    rdi,QWORD PTR [rbx]
    0x23952a1: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x23952a6: test   rax,rax
    0x23952a9: jne    23952bc
    0x23952ab: mov    rdi,QWORD PTR [rbx]
    0x23952ae: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x23952b3: test   rax,rax
    0x23952b6: je     2395408
    0x23952bc: mov    rax,QWORD PTR [r14]
    0x23952bf: mov    rdi,r14
    0x23952c2: call   QWORD PTR [rax+0x8]
    0x23952c5: mov    r14,rax
    0x23952c8: test   r14,r14
    0x23952cb: je     2395408
    0x23952d1: mov    DWORD PTR [rsp+0xc],0x0
    0x23952d9: lea    rbx,[rsp+0x10]
    0x23952de: mov    rdi,rbx
    0x23952e1: call   1e1f2c0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::vector()@plt>
    0x23952e6: lea    rsi,[rsp+0xc]
    0x23952eb: mov    rdi,r12
    0x23952ee: mov    rdx,rbx
    0x23952f1: call   1e031f0 <GameEffects::Requirements::TeamHasMostWMDCityHits::CheckWMDHitCount(int&, eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>&) const@plt>
    0x23952f6: mov    ebx,eax
    0x23952f8: mov    esi,DWORD PTR [rsp+0xc]
    0x23952fc: mov    rdi,r15
    0x23952ff: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2395304: mov    rdi,r15
    0x2395307: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x239530c: lea    rdx,[rip+0xb075cc]        # 2e9c8df <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x71af>
    0x2395313: mov    rdi,r15
    0x2395316: mov    esi,eax
    0x2395318: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x239531d: xor    edi,edi
    0x239531f: test   bl,bl
    0x2395321: je     2395338
    0x2395323: lea    rdi,[rsp+0x10]
    0x2395328: call   1f6e390 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::size() const@plt>
    0x239532d: cmp    eax,0x1
    0x2395330: mov    edi,0x1
    0x2395335: adc    edi,0x0
    0x2395338: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x239533d: mov    rdi,r15
    0x2395340: mov    rsi,rax
    0x2395343: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2395348: mov    rdi,r15
    0x239534b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2395350: lea    rdx,[rip+0xb07599]        # 2e9c8f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x71c0>
    0x2395357: mov    rdi,r15
    0x239535a: mov    esi,eax
    0x239535c: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2395361: mov    rdi,r14
    0x2395364: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2395369: mov    rdi,rax
    0x239536c: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2395371: mov    r14,rax
    0x2395374: mov    rdi,r14
    0x2395377: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x239537c: mov    rbx,rax
    0x239537f: mov    rdi,r14
    0x2395382: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2395387: mov    r14,rax
    0x239538a: cmp    rbx,r14
    0x239538d: je     23953d3
    0x239538f: add    rbx,0x8
    0x2395393: xor    ebp,ebp
    0x2395395: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23953a0: mov    rdi,QWORD PTR [rbx-0x8]
    0x23953a4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23953a9: mov    rdi,rax
    0x23953ac: call   1efea20 <GameCore::Player::Stats::GetWMDCityHits() const@plt>
    0x23953b1: lea    rdx,[rbx+0x8]
    0x23953b5: mov    cl,0x1
    0x23953b7: test   eax,eax
    0x23953b9: jg     23953bd
    0x23953bb: mov    ecx,ebp
    0x23953bd: jg     23953c9
    0x23953bf: cmp    r14,rbx
    0x23953c2: mov    rbx,rdx
    0x23953c5: mov    ebp,ecx
    0x23953c7: jne    23953a0
    0x23953c9: add    cl,cl
    0x23953cb: and    cl,0x2
    0x23953ce: movzx  edi,cl
    0x23953d1: jmp    23953d5
    0x23953d3: xor    edi,edi
    0x23953d5: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x23953da: mov    rdi,r15
    0x23953dd: mov    rsi,rax
    0x23953e0: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x23953e5: mov    rdi,r15
    0x23953e8: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23953ed: lea    rdx,[rip+0xb07480]        # 2e9c874 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7144>
    0x23953f4: mov    rdi,r15
    0x23953f7: mov    esi,eax
    0x23953f9: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23953fe: lea    rdi,[rsp+0x10]
    0x2395403: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2395408: add    rsp,0x30
    0x239540c: pop    rbx
    0x239540d: pop    r12
    0x239540f: pop    r14
    0x2395411: pop    r15
    0x2395413: pop    rbp
    0x2395414: ret
    0x2395415: jmp    2395419
    0x2395417: jmp    2395419
    0x2395419: mov    rbx,rax
    0x239541c: lea    rdi,[rsp+0x10]
    0x2395421: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2395426: mov    rdi,rbx
    0x2395429: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2395270);
}

// Linux XP2 RVA 0x2395430
bool TeamHasMostWMDCityHits::CheckWMDHitCount(int& subjectHits, eastl::vector<const GameCore::Player::List*>& tiedTeams) const {
    const auto* game = Simulation::Requirements::WMDGame(GetContext());
    if (!game) return false;
    const auto* team = WMDTeam(GetSubject());
    if (!team) return false;
    const auto* members = team->GetTeamPlayers();
    if (!members) return false;
    subjectHits = static_cast<int>(CountTeamWMDHits(members));
    if (subjectHits < m_minHitsRequired.AsInt()) return false;
    // XP2 includes the subject team in this pass.
    for (const auto& entry : game->GetPlayerManager().GetTeamPlayersMap()) {
        const int hits = static_cast<int>(CountTeamWMDHits(&entry.second));
        if (hits > subjectHits) return false;
        if (hits == subjectHits) tiedTeams.push_back(&entry.second);
    }
    return true;
}

// Linux XP2 RVA 0x23955c0
bool TeamHasMostWMDCityHits::OnInitialize(const RequirementParameters& parameters) {
    const ArgumentProcessor args(parameters);
    m_minHitsRequired = ArgumentNumeric::FromRaw(args.GetNumericValue("MinHitsRequired", 0));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnWMDDirectCityHitsChangedEventHandle.Unsubscribe();
    m_OnGameTurnIncrementedEventHandle = signals.turn_started.SubscribeHandle(
        // Linux XP2 RVA 0x2409430
        [this](const int&) { OnGameTurnStarted(); });
    m_OnWMDDirectCityHitsChangedEventHandle = signals.wmd_city_hits_changed.SubscribeHandle(
        // Linux XP2 RVA 0x2409510
        [this](const GameCore::Player::Instance* player, int) { OnWMDDirectCityHitsChanged(player); });
    return true;
}

// Linux XP2 RVA 0x2395780
// Linux XP2 RVA 0x2395800
TeamHasMostWMDCityHits::~TeamHasMostWMDCityHits() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnWMDDirectCityHitsChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2395820
RequirementState TeamHasMostWMDCityHits::Test() {
    const auto* game = Simulation::Requirements::WMDGame(GetContext());
    if (!game) return RequirementState::NotMet;
    const auto* team = WMDTeam(GetSubject());
    if (!team) return RequirementState::NotMet;
    eastl::vector<const GameCore::Player::List*> tied;
    int hits = 0;
    if (!CheckWMDHitCount(hits, tied)) return RequirementState::NotMet;
    if (tied.empty()) return RequirementState::Met;
    const auto* members = team->GetTeamPlayers();
    const int score = static_cast<int>(CountTeamScore(members));
    for (auto it = tied.begin(); it != tied.end();) {
        const int other = static_cast<int>(CountTeamScore(*it));
        if (other > score) return RequirementState::NotMet;
        if (other < score) it = tied.erase(it);
        else ++it;
    }
    if (tied.empty()) return RequirementState::Met;
    const auto id = FindLowestPlayerID(members);
    for (const auto* other : tied)
        if (FindLowestPlayerID(other) < id) return RequirementState::NotMet;
    return RequirementState::Met;
}

// Linux XP2 RVA 0x23959f0
unsigned int TeamHasMostWMDCityHits::CountTeamScore(const GameCore::Player::List* teamMembers) const {
    unsigned total = 0;
    if (!teamMembers || teamMembers->empty()) return total;
    const int turn = Simulation::Requirements::RelationGame(GetContext())->processor.turn;
    std::for_each(teamMembers->begin(), teamMembers->end(),
        // Linux XP2 RVA 0x2409540
        [&total, turn](const GameCore::Player::Instance* player) {
            total += Simulation::Requirements::WMDPlayerScore(*player, turn);
        });
    return total;
}

// Linux XP2 RVA 0x2395a70
GameCore::PlayerTypes TeamHasMostWMDCityHits::FindLowestPlayerID(const GameCore::Player::List* teamMembers) const {
    auto lowest = GameCore::PlayerTypes(-1);
    if (!teamMembers) return lowest;
    std::for_each(teamMembers->begin(), teamMembers->end(),
        // Linux XP2 RVA 0x2409560
        [&lowest](const GameCore::Player::Instance* player) {
            if (lowest == GameCore::PlayerTypes(-1) || player->GetID() < int(lowest))
                lowest = GameCore::PlayerTypes(player->GetID());
        });
    return lowest;
}

// Linux XP2 RVA 0x2395af0
unsigned int TeamHasMostWMDCityHits::CountTeamWMDHits(const GameCore::Player::List* teamMembers) const {
    unsigned total = 0;
    if (!teamMembers) return total;
    std::for_each(teamMembers->begin(), teamMembers->end(),
        // Linux XP2 RVA 0x2409520
        [&total](const GameCore::Player::Instance* player) {
            total += player->GetStats()->GetWMDCityHits();
        });
    return total;
}

// Linux XP2 RVA 0x2395b70
void TeamHasMostWMDCityHits::OnGameTurnStarted() {
    Invalidate();
}

// Linux XP2 RVA 0x2395b80
void TeamHasMostWMDCityHits::OnWMDDirectCityHitsChanged(const GameCore::Player::Instance*) {
    Invalidate();
}

// Linux XP2 RVA 0x2554450
TeamHasMostWMDCityHits::TeamHasMostWMDCityHits() = default;

} // namespace GameEffects::Requirements
