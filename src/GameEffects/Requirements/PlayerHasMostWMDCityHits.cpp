#include "GameEffects/Requirements/PlayerHasMostWMDCityHits.hpp"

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

#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <stdexcept>

namespace Simulation::Requirements {

const Initialization::Initializer* WMDGame(const Object& context) {
    auto* object = const_cast<GameEffects::IModifierObject*>(context.get());
    const auto* view = object ? object->QueryInterface<GameEffects::IGameInterface>() : nullptr;
    return view && view->GetGame() ? RelationGame(context) : nullptr;
}

int WMDPlayerScore(const GameCore::Player::Instance& player, int turn) {
    const auto* upkeep = player.active_upkeep();
    if (!upkeep || !upkeep->scoring) throw std::logic_error("missing player scoring component");
    return upkeep->scoring->GetScore(turn);
}

} // namespace Simulation::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23844e0
const char* PlayerHasMostWMDCityHits::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MOST_WMD_CITY_HITS"; }

// Linux XP2 RVA 0x23844f0
void PlayerHasMostWMDCityHits::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2384500
void PlayerHasMostWMDCityHits::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2384500: push   rbp
    0x2384501: push   r15
    0x2384503: push   r14
    0x2384505: push   r13
    0x2384507: push   r12
    0x2384509: push   rbx
    0x238450a: sub    rsp,0x28
    0x238450e: mov    r15,rsi
    0x2384511: mov    r12,rdi
    0x2384514: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2384519: mov    rbx,rax
    0x238451c: mov    rdi,QWORD PTR [rbx]
    0x238451f: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2384524: mov    r14,rax
    0x2384527: test   r14,r14
    0x238452a: je     23846b8
    0x2384530: mov    rdi,QWORD PTR [rbx]
    0x2384533: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2384538: mov    r13,rax
    0x238453b: test   r13,r13
    0x238453e: jne    2384554
    0x2384540: mov    rdi,QWORD PTR [rbx]
    0x2384543: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2384548: mov    r13,rax
    0x238454b: test   r13,r13
    0x238454e: je     23846b8
    0x2384554: mov    rax,QWORD PTR [r14]
    0x2384557: mov    rdi,r14
    0x238455a: call   QWORD PTR [rax+0x8]
    0x238455d: mov    r14,rax
    0x2384560: test   r14,r14
    0x2384563: je     23846b8
    0x2384569: mov    rax,QWORD PTR [r13+0x0]
    0x238456d: mov    rdi,r13
    0x2384570: call   QWORD PTR [rax+0x8]
    0x2384573: mov    rbx,rax
    0x2384576: mov    rdi,rbx
    0x2384579: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x238457e: mov    rdi,rbx
    0x2384581: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2384586: mov    rdi,rax
    0x2384589: call   1efea20 <GameCore::Player::Stats::GetWMDCityHits() const@plt>
    0x238458e: mov    rdi,r15
    0x2384591: mov    esi,eax
    0x2384593: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2384598: mov    rdi,r15
    0x238459b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23845a0: lea    rdx,[rip+0xb18338]        # 2e9c8df <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x71af>
    0x23845a7: mov    rdi,r15
    0x23845aa: mov    esi,eax
    0x23845ac: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23845b1: lea    rbx,[rsp+0x8]
    0x23845b6: mov    rdi,rbx
    0x23845b9: call   1fa45d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::vector()@plt>
    0x23845be: lea    rsi,[rsp+0x4]
    0x23845c3: mov    rdi,r12
    0x23845c6: mov    rdx,rbx
    0x23845c9: call   1fb22e0 <GameEffects::Requirements::PlayerHasMostWMDCityHits::CheckWMDHitCount(int&, eastl::vector<GameCore::Player::Instance const*, eastl::allocator>&) const@plt>
    0x23845ce: xor    edi,edi
    0x23845d0: test   al,al
    0x23845d2: je     23845e9
    0x23845d4: lea    rdi,[rsp+0x8]
    0x23845d9: call   1f55e10 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::size() const@plt>
    0x23845de: cmp    eax,0x1
    0x23845e1: mov    edi,0x1
    0x23845e6: adc    edi,0x0
    0x23845e9: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x23845ee: mov    rdi,r15
    0x23845f1: mov    rsi,rax
    0x23845f4: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x23845f9: mov    rdi,r15
    0x23845fc: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2384601: lea    rdx,[rip+0xb182e8]        # 2e9c8f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x71c0>
    0x2384608: mov    rdi,r15
    0x238460b: mov    esi,eax
    0x238460d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2384612: mov    rdi,r14
    0x2384615: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x238461a: mov    rdi,rax
    0x238461d: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2384622: mov    r14,rax
    0x2384625: mov    rdi,r14
    0x2384628: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x238462d: mov    rbx,rax
    0x2384630: mov    rdi,r14
    0x2384633: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2384638: mov    r14,rax
    0x238463b: cmp    rbx,r14
    0x238463e: je     2384683
    0x2384640: add    rbx,0x8
    0x2384644: xor    ebp,ebp
    0x2384646: cs nop WORD PTR [rax+rax*1+0x0]
    0x2384650: mov    rdi,QWORD PTR [rbx-0x8]
    0x2384654: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2384659: mov    rdi,rax
    0x238465c: call   1efea20 <GameCore::Player::Stats::GetWMDCityHits() const@plt>
    0x2384661: lea    rdx,[rbx+0x8]
    0x2384665: mov    cl,0x1
    0x2384667: test   eax,eax
    0x2384669: jg     238466d
    0x238466b: mov    ecx,ebp
    0x238466d: jg     2384679
    0x238466f: cmp    r14,rbx
    0x2384672: mov    rbx,rdx
    0x2384675: mov    ebp,ecx
    0x2384677: jne    2384650
    0x2384679: add    cl,cl
    0x238467b: and    cl,0x2
    0x238467e: movzx  edi,cl
    0x2384681: jmp    2384685
    0x2384683: xor    edi,edi
    0x2384685: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238468a: mov    rdi,r15
    0x238468d: mov    rsi,rax
    0x2384690: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2384695: mov    rdi,r15
    0x2384698: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x238469d: lea    rdx,[rip+0xb181d0]        # 2e9c874 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7144>
    0x23846a4: mov    rdi,r15
    0x23846a7: mov    esi,eax
    0x23846a9: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23846ae: lea    rdi,[rsp+0x8]
    0x23846b3: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x23846b8: add    rsp,0x28
    0x23846bc: pop    rbx
    0x23846bd: pop    r12
    0x23846bf: pop    r13
    0x23846c1: pop    r14
    0x23846c3: pop    r15
    0x23846c5: pop    rbp
    0x23846c6: ret
    0x23846c7: jmp    23846cb
    0x23846c9: jmp    23846cb
    0x23846cb: mov    rbx,rax
    0x23846ce: lea    rdi,[rsp+0x8]
    0x23846d3: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x23846d8: mov    rdi,rbx
    0x23846db: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2384500);
}

namespace {
const GameCore::Player::Instance* WMDSubjectPlayer(const IRequirement::Object& subject) {
    const auto* view = Simulation::Requirements::RelationPlayerInterface(subject);
    if (!view) view = Simulation::Requirements::RelationPlayerInterface(subject);
    return view ? view->GetPlayer() : nullptr;
}
}

// Linux XP2 RVA 0x23846e0
bool PlayerHasMostWMDCityHits::CheckWMDHitCount(int& subjectHits, PlayerInstancePtrVec& tiedPlayers) const {
    const auto* game = Simulation::Requirements::WMDGame(GetContext());
    if (!game) return false;
    const auto* player = WMDSubjectPlayer(GetSubject());
    if (!player) return false;
    const int id = player->GetID();
    const auto* stats = player->GetStats();
    if (!stats) return false;
    subjectHits = stats->GetWMDCityHits();
    if (subjectHits < m_minHitsRequired.AsInt()) return false;
    for (int otherID : game->GetPlayerManager().GetAliveMajors()) {
        const auto* other = game->GetPlayer(otherID);
        if (!other || other->GetID() == id) continue;
        const auto* otherStats = other->GetStats();
        if (!otherStats) return false;
        const int hits = otherStats->GetWMDCityHits();
        if (hits > subjectHits) return false;
        if (hits == subjectHits) tiedPlayers.push_back(other);
    }
    return true;
}

// Linux XP2 RVA 0x2384820
bool PlayerHasMostWMDCityHits::OnInitialize(const RequirementParameters& parameters) {
    const ArgumentProcessor args(parameters);
    m_minHitsRequired = ArgumentNumeric::FromRaw(args.GetNumericValue("MinHitsRequired", 0));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnWMDDirectCityHitsChangedEventHandle.Unsubscribe();
    m_OnGameTurnIncrementedEventHandle = signals.turn_started.SubscribeHandle(
        // Linux XP2 RVA 0x2403790
        [this](const int&) { OnGameTurnStarted(); });
    m_OnWMDDirectCityHitsChangedEventHandle = signals.wmd_city_hits_changed.SubscribeHandle(
        // Linux XP2 RVA 0x2403870
        [this](const GameCore::Player::Instance* player, int) { OnWMDDirectCityHitsChanged(player); });
    return true;
}

// Linux XP2 RVA 0x23849e0
// Linux XP2 RVA 0x2384a60
PlayerHasMostWMDCityHits::~PlayerHasMostWMDCityHits() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnWMDDirectCityHitsChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2384a80
RequirementState PlayerHasMostWMDCityHits::Test() {
    const auto* game = Simulation::Requirements::WMDGame(GetContext());
    if (!game) return RequirementState::NotMet;
    const auto* player = WMDSubjectPlayer(GetSubject());
    if (!player) return RequirementState::NotMet;
    const int id = player->GetID();
    PlayerInstancePtrVec tied;
    int hits = 0;
    if (!CheckWMDHitCount(hits, tied)) return RequirementState::NotMet;
    if (tied.empty()) return RequirementState::Met;
    const int score = Simulation::Requirements::WMDPlayerScore(*player, game->processor.turn);
    for (auto it = tied.begin(); it != tied.end();) {
        const int other = Simulation::Requirements::WMDPlayerScore(**it, game->processor.turn);
        if (other > score) return RequirementState::NotMet;
        if (other < score) it = tied.erase(it);
        else ++it;
    }
    for (const auto* other : tied)
        if (other->GetID() < id) return RequirementState::NotMet;
    return RequirementState::Met;
}

// Linux XP2 RVA 0x2384c60
void PlayerHasMostWMDCityHits::OnGameTurnStarted() {
    Invalidate();
}

// Linux XP2 RVA 0x2384c70
void PlayerHasMostWMDCityHits::OnWMDDirectCityHitsChanged(const GameCore::Player::Instance*) {
    Invalidate();
}

// Linux XP2 RVA 0x2528260
PlayerHasMostWMDCityHits::PlayerHasMostWMDCityHits() = default;

} // namespace GameEffects::Requirements
