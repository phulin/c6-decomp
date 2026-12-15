#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "Serialization/GameStream.hpp"

#include <array>

namespace GameCore::AI {

// Linux XP2 RVA 0x206d990
bool DiplomaticActionHandler::IsInitialized() const {
    return m_owner != PlayerTypes{-1} && m_opponent != PlayerTypes{-1};
}

// Linux XP2 RVA 0x206de30
GameCore::PlayerTypes DiplomaticActionHandler::GetOpponent() const { return m_opponent; }

// Linux XP2 RVA 0x206f960
void DiplomaticActionHandler::ClearAction(GameCore::AI::DiplomaticActions action) {
    m_desirability[unsigned(action)] = 0;
    m_cost[unsigned(action)] = 0;
}

// Linux XP2 RVA 0x20840e0
void DiplomaticActionHandler::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent) {
    m_evaluators = &Context::Globals::GetGame()->GetGlobalAi().GetDiplomaticActionEvaluators();
    m_owner = owner;
    m_opponent = opponent;
    const auto count = Definitions::GetDiplomaticActionDefinitions().GetCount();
    if (!m_isInitialized) {
        m_desirability.assign(count, FixedPoint{0});
        m_cost.assign(count, FixedPoint{1000});
    }
    m_desirabilityEvaluators.resize(count);
    for (unsigned i = 0; i < count; ++i)
        m_desirabilityEvaluators[i].Initialize(this, static_cast<DiplomaticActions>(i));
    m_isInitialized = true;
}

// XP2 pending 0x2084330
AutoVariableString DiplomaticActionHandler::toString() const {
    /* XP2 assembly
    0x2084330: push   rbp
    0x2084331: push   r15
    0x2084333: push   r14
    0x2084335: push   r12
    0x2084337: push   rbx
    0x2084338: sub    rsp,0x10
    0x208433c: mov    rbx,rsi
    0x208433f: mov    r14,rdi
    0x2084342: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2084347: mov    esi,0x80
    0x208434c: mov    rdi,r14
    0x208434f: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2084354: mov    r15d,DWORD PTR [rbx+0x10]
    0x2084358: mov    r12d,DWORD PTR [rbx+0x14]
    0x208435c: movzx  ebp,BYTE PTR [rbx]
    0x208435f: lea    rdi,[rbx+0x18]
    0x2084363: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2084368: cvtss2sd xmm0,xmm0
    0x208436c: movsd  QWORD PTR [rsp+0x8],xmm0
    0x2084372: lea    rdi,[rbx+0x1c]
    0x2084376: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x208437b: cvtss2sd xmm0,xmm0
    0x208437f: movsd  QWORD PTR [rsp],xmm0
    0x2084384: lea    rdi,[rbx+0x20]
    0x2084388: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x208438d: cvtss2sd xmm2,xmm0
    0x2084391: lea    rsi,[rip+0xd81fd3]        # 2e0636b <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0x7b>
    0x2084398: mov    al,0x3
    0x208439a: mov    rdi,r14
    0x208439d: mov    edx,r15d
    0x20843a0: mov    ecx,r12d
    0x20843a3: mov    r8d,ebp
    0x20843a6: movsd  xmm0,QWORD PTR [rsp+0x8]
    0x20843ac: movsd  xmm1,QWORD PTR [rsp]
    0x20843b1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20843b6: lea    rsi,[rbx+0x48]
    0x20843ba: mov    rdi,r14
    0x20843bd: call   1fad7e0 <AutoVariableString& operator<< <FixedPointT<8u>, eastl::allocator>(AutoVariableString&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20843c2: lea    rsi,[rip+0xd81ffa]        # 2e063c3 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0xd3>
    0x20843c9: mov    rdi,r14
    0x20843cc: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x20843d1: add    rbx,0x68
    0x20843d5: mov    rdi,r14
    0x20843d8: mov    rsi,rbx
    0x20843db: call   1fad7e0 <AutoVariableString& operator<< <FixedPointT<8u>, eastl::allocator>(AutoVariableString&, eastl::vector<FixedPointT<8u>, eastl::allocator> const&)@plt>
    0x20843e0: mov    rax,r14
    0x20843e3: add    rsp,0x10
    0x20843e7: pop    rbx
    0x20843e8: pop    r12
    0x20843ea: pop    r14
    0x20843ec: pop    r15
    0x20843ee: pop    rbp
    0x20843ef: ret
    0x20843f0: mov    rbx,rax
    0x20843f3: mov    rdi,r14
    0x20843f6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20843fb: mov    rdi,rbx
    0x20843fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2084330);
}

// Linux XP2 RVA 0x2085820
DiplomaticActionHandler::DiplomaticActionHandler() {
    m_isInitialized = false;
    m_evaluators = nullptr;
    m_owner = m_opponent = PlayerTypes{-1};
}

// Linux XP2 RVA 0x20858b0
DiplomaticActionHandler::~DiplomaticActionHandler() = default;

// XP2 pending 0x20858e0
DiplomaticActionHandler::DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs) {
    /* XP2 assembly
    0x20858e0: push   r15
    0x20858e2: push   r14
    0x20858e4: push   r13
    0x20858e6: push   r12
    0x20858e8: push   rbx
    0x20858e9: mov    rbx,rdi
    0x20858ec: mov    BYTE PTR [rbx],0x0
    0x20858ef: mov    r15,rsi
    0x20858f2: mov    QWORD PTR [rbx+0x8],0x0
    0x20858fa: mov    QWORD PTR [rbx+0x10],0xffffffffffffffff
    0x2085902: lea    rdi,[rbx+0x18]
    0x2085906: xor    esi,esi
    0x2085908: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208590d: lea    rdi,[rbx+0x1c]
    0x2085911: xor    esi,esi
    0x2085913: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085918: lea    rdi,[rbx+0x20]
    0x208591c: xor    esi,esi
    0x208591e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085923: lea    r14,[rbx+0x28]
    0x2085927: mov    rdi,r14
    0x208592a: call   1f4b340 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::vector()@plt>
    0x208592f: lea    r12,[rbx+0x48]
    0x2085933: mov    rdi,r12
    0x2085936: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x208593b: lea    r13,[rbx+0x68]
    0x208593f: mov    rdi,r13
    0x2085942: call   1fa7c10 <eastl::vector<FixedPointT<8u>, eastl::allocator>::vector()@plt>
    0x2085947: mov    rdi,rbx
    0x208594a: mov    rsi,r15
    0x208594d: call   1e36dc0 <GameCore::AI::DiplomaticActionHandler::operator=(GameCore::AI::DiplomaticActionHandler&&)@plt>
    0x2085952: pop    rbx
    0x2085953: pop    r12
    0x2085955: pop    r13
    0x2085957: pop    r14
    0x2085959: pop    r15
    0x208595b: ret
    0x208595c: mov    rbx,rax
    0x208595f: mov    rdi,r13
    0x2085962: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2085967: jmp    208596c
    0x2085969: mov    rbx,rax
    0x208596c: mov    rdi,r12
    0x208596f: call   1f625b0 <eastl::vector<FixedPointT<8u>, eastl::allocator>::~vector()@plt>
    0x2085974: jmp    2085979
    0x2085976: mov    rbx,rax
    0x2085979: mov    rdi,r14
    0x208597c: call   1f95940 <eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>::~vector()@plt>
    0x2085981: mov    rdi,rbx
    0x2085984: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20858e0);
}

// XP2 pending 0x2085990
GameCore::AI::DiplomaticActionHandler & DiplomaticActionHandler::operator=(GameCore::AI::DiplomaticActionHandler && rhs) {
    /* XP2 assembly
    0x2085990: push   r15
    0x2085992: push   r14
    0x2085994: push   r13
    0x2085996: push   r12
    0x2085998: push   rbx
    0x2085999: sub    rsp,0x20
    0x208599d: mov    rbx,rsi
    0x20859a0: mov    r14,rdi
    0x20859a3: mov    al,BYTE PTR [r14]
    0x20859a6: mov    cl,BYTE PTR [rbx]
    0x20859a8: mov    BYTE PTR [r14],cl
    0x20859ab: mov    BYTE PTR [rbx],al
    0x20859ad: mov    rax,QWORD PTR [r14+0x8]
    0x20859b1: mov    rcx,QWORD PTR [rbx+0x8]
    0x20859b5: mov    QWORD PTR [r14+0x8],rcx
    0x20859b9: mov    QWORD PTR [rbx+0x8],rax
    0x20859bd: mov    eax,DWORD PTR [r14+0x10]
    0x20859c1: mov    ecx,DWORD PTR [rbx+0x10]
    0x20859c4: mov    DWORD PTR [r14+0x10],ecx
    0x20859c8: mov    DWORD PTR [rbx+0x10],eax
    0x20859cb: mov    eax,DWORD PTR [r14+0x14]
    0x20859cf: mov    ecx,DWORD PTR [rbx+0x14]
    0x20859d2: mov    DWORD PTR [r14+0x14],ecx
    0x20859d6: mov    DWORD PTR [rbx+0x14],eax
    0x20859d9: lea    r15,[r14+0x18]
    0x20859dd: lea    r12,[rbx+0x18]
    0x20859e1: lea    r13,[rsp+0x10]
    0x20859e6: mov    rdi,r13
    0x20859e9: mov    rsi,r15
    0x20859ec: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20859f1: mov    rdi,r15
    0x20859f4: mov    rsi,r12
    0x20859f7: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20859fc: mov    rdi,r12
    0x20859ff: mov    rsi,r13
    0x2085a02: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a07: lea    r15,[r14+0x1c]
    0x2085a0b: lea    r12,[rbx+0x1c]
    0x2085a0f: lea    r13,[rsp+0x18]
    0x2085a14: mov    rdi,r13
    0x2085a17: mov    rsi,r15
    0x2085a1a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085a1f: mov    rdi,r15
    0x2085a22: mov    rsi,r12
    0x2085a25: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a2a: mov    rdi,r12
    0x2085a2d: mov    rsi,r13
    0x2085a30: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a35: lea    r15,[r14+0x20]
    0x2085a39: lea    r12,[rbx+0x20]
    0x2085a3d: lea    r13,[rsp+0x8]
    0x2085a42: mov    rdi,r13
    0x2085a45: mov    rsi,r15
    0x2085a48: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2085a4d: mov    rdi,r15
    0x2085a50: mov    rsi,r12
    0x2085a53: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a58: mov    rdi,r12
    0x2085a5b: mov    rsi,r13
    0x2085a5e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085a63: lea    rdi,[r14+0x28]
    0x2085a67: lea    rsi,[rbx+0x28]
    0x2085a6b: call   1e86c50 <void eastl::swap<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticActionHandler::DesirabilityEvaluator, eastl::allocator>&)@plt>
    0x2085a70: lea    rdi,[r14+0x48]
    0x2085a74: lea    rsi,[rbx+0x48]
    0x2085a78: call   1fb7e60 <void eastl::swap<FixedPointT<8u>, eastl::allocator>(eastl::vector<FixedPointT<8u>, eastl::allocator>&, eastl::vector<FixedPointT<8u>, eastl::allocator>&)@plt>
    0x2085a7d: lea    rdi,[r14+0x68]
    0x2085a81: add    rbx,0x68
    0x2085a85: mov    rsi,rbx
    0x2085a88: call   1fb7e60 <void eastl::swap<FixedPointT<8u>, eastl::allocator>(eastl::vector<FixedPointT<8u>, eastl::allocator>&, eastl::vector<FixedPointT<8u>, eastl::allocator>&)@plt>
    0x2085a8d: mov    rax,r14
    0x2085a90: add    rsp,0x20
    0x2085a94: pop    rbx
    0x2085a95: pop    r12
    0x2085a97: pop    r13
    0x2085a99: pop    r14
    0x2085a9b: pop    r15
    0x2085a9d: ret
    */
    xp2::unimplemented(0x2085990);
}

// Linux XP2 RVA 0x2085ab0
void DiplomaticActionHandler::Uninitialize() {
    m_isInitialized = false;
    m_evaluators = nullptr;
    m_owner = m_opponent = PlayerTypes{-1};
    m_desirabilityEvaluators.clear();
}

// Linux XP2 RVA 0x2085ad0
void DiplomaticActionHandler::Execute(const uint32_t nThreadID) {
    if (!IsInitialized()) return;
    const auto& game = Context::Globals::GetContext()->GetStream().game;
    const auto& owner = game.players.at(int(m_owner));
    const auto discount = [&] {
        return owner.grand_strategic_ai ? owner.GetGrandStrategicAI().GetPlayerDiscount()
                                        : GlobalAi::Get().GetDefaultAiDiscount();
    };
    m_allianceValue = ValueManager::AllianceValue(discount(), 0, owner, m_opponent);
    m_warValue = ValueManager::WarValue(discount(), 0, owner, m_opponent);
    m_warValuePenalties = ValueManager::WarCost(discount(), 0, owner, m_opponent);
    for (auto& evaluator : m_desirabilityEvaluators) evaluator.Evaluate();
}

static auto otherWarActions(const Simulation::AiIndices& indices) {
    return std::array{
        indices.DIPLOACTION_DECLARE_COLONIAL_WAR, indices.DIPLOACTION_DECLARE_FORMAL_WAR,
        indices.DIPLOACTION_DECLARE_HOLY_WAR, indices.DIPLOACTION_DECLARE_LIBERATION_WAR,
        indices.DIPLOACTION_DECLARE_PROTECTORATE_WAR, indices.DIPLOACTION_DECLARE_RECONQUEST_WAR,
        indices.DIPLOACTION_DECLARE_TERRITORIAL_WAR, indices.DIPLOACTION_DECLARE_WAR_MINOR_CIV,
        indices.DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, indices.DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION,
        indices.DIPLOACTION_DECLARE_IDEOLOGICAL_WAR};
}

// Linux XP2 RVA 0x2085cc0
void DiplomaticActionHandler::ChangeDesirability(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value) {
    if (unsigned(action) >= m_desirability.size()) return;
    m_desirability[unsigned(action)] += value;
    const auto& indices = GlobalAi::Get().indices;
    if (action == indices.DIPLOACTION_DECLARE_SURPRISE_WAR)
        for (const auto related : otherWarActions(indices)) ChangeDesirability(related, value);
}

// Linux XP2 RVA 0x2085ec0
void DiplomaticActionHandler::ChangeCost(GameCore::AI::DiplomaticActions action, GameCore::FixedPoint value) {
    if (unsigned(action) >= m_cost.size()) return;
    m_cost[unsigned(action)] += value;
    const auto& indices = GlobalAi::Get().indices;
    if (action == indices.DIPLOACTION_DECLARE_SURPRISE_WAR)
        for (const auto related : otherWarActions(indices)) ChangeCost(related, value);
}

// Linux XP2 RVA 0x20860c0
GameCore::FixedPoint DiplomaticActionHandler::Desirability(GameCore::AI::DiplomaticActions action, int * dealInfo, unsigned int * secondParam, GameCore::AI::DealDirection direction) const {
    if (!IsInitialized()) return {};
    if (!m_evaluators->MustReevaluate(action) && action != DiplomaticActions{-1})
        return m_desirability[unsigned(action)];
    const auto& game = Context::Globals::GetContext()->GetStream().game;
    const auto& owner = game.players.at(int(m_owner));
    const auto& opponent = game.players.at(int(m_opponent));
    int extra = -1;
    unsigned second = ~0u;
    return m_evaluators->EvaluateDeal(action, owner, opponent, dealInfo ? *dealInfo : extra,
                                      secondParam ? *secondParam : second, direction);
}

// Linux XP2 RVA 0x20861a0
GameCore::FixedPoint DiplomaticActionHandler::Cost(GameCore::AI::DiplomaticActions action, int * dealInfo, unsigned int * secondParam, GameCore::AI::DealDirection direction) const {
    if (!IsInitialized()) return {};
    if (!m_evaluators->MustReevaluate(action) && action != DiplomaticActions{-1})
        return m_cost[unsigned(action)];
    const auto& game = Context::Globals::GetContext()->GetStream().game;
    const auto& owner = game.players.at(int(m_owner));
    const auto& opponent = game.players.at(int(m_opponent));
    int extra = -1;
    unsigned second = ~0u;
    return m_evaluators->EvaluateDeal(action, owner, opponent, dealInfo ? *dealInfo : extra,
                                      secondParam ? *secondParam : second, direction);
}

// XP2 pending 0x2086280
bool DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const {
    /* XP2 assembly
    0x2086280: push   rbp
    0x2086281: push   r15
    0x2086283: push   r14
    0x2086285: push   r12
    0x2086287: push   rbx
    0x2086288: mov    r14d,edx
    0x208628b: mov    ebx,esi
    0x208628d: mov    rbp,rdi
    0x2086290: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x2086295: test   al,al
    0x2086297: je     20862c8
    0x2086299: mov    edi,DWORD PTR [rbp+0x10]
    0x208629c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20862a1: mov    r15,rax
    0x20862a4: mov    edi,DWORD PTR [rbp+0x14]
    0x20862a7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20862ac: mov    r12,rax
    0x20862af: mov    rdi,r15
    0x20862b2: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20862b7: mov    esi,DWORD PTR [rbp+0x14]
    0x20862ba: mov    rdi,rax
    0x20862bd: mov    edx,ebx
    0x20862bf: call   1e20400 <GameCore::AI::Diplomatic::GetPartnerActionClosed(GameCore::PlayerTypes, GameCore::AI::DiplomaticActions) const@plt>
    0x20862c4: test   al,al
    0x20862c6: je     20862d3
    0x20862c8: xor    eax,eax
    0x20862ca: pop    rbx
    0x20862cb: pop    r12
    0x20862cd: pop    r14
    0x20862cf: pop    r15
    0x20862d1: pop    rbp
    0x20862d2: ret
    0x20862d3: mov    rdi,QWORD PTR [rbp+0x8]
    0x20862d7: movzx  r8d,r14b
    0x20862db: mov    esi,ebx
    0x20862dd: mov    rdx,r15
    0x20862e0: mov    rcx,r12
    0x20862e3: pop    rbx
    0x20862e4: pop    r12
    0x20862e6: pop    r14
    0x20862e8: pop    r15
    0x20862ea: pop    rbp
    0x20862eb: jmp    1f24100 <GameCore::AI::DiplomaticActionEvaluators::IsReady(GameCore::AI::DiplomaticActions, GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool) const@plt>
    */
    xp2::unimplemented(0x2086280);
}

// XP2 pending 0x20862f0
void DiplomaticActionHandler::PrepareForAction(GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x20862f0: push   rbp
    0x20862f1: push   r14
    0x20862f3: push   rbx
    0x20862f4: mov    ebp,esi
    0x20862f6: mov    rbx,rdi
    0x20862f9: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x20862fe: test   al,al
    0x2086300: je     208632a
    0x2086302: mov    edi,DWORD PTR [rbx+0x10]
    0x2086305: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208630a: mov    r14,rax
    0x208630d: mov    edi,DWORD PTR [rbx+0x14]
    0x2086310: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2086315: mov    rdi,QWORD PTR [rbx+0x8]
    0x2086319: mov    esi,ebp
    0x208631b: mov    rdx,r14
    0x208631e: mov    rcx,rax
    0x2086321: pop    rbx
    0x2086322: pop    r14
    0x2086324: pop    rbp
    0x2086325: jmp    1e74b60 <GameCore::AI::DiplomaticActionEvaluators::PrepareForAction(GameCore::AI::DiplomaticActions, GameCore::Player::Instance&, GameCore::Player::Instance const&)@plt>
    0x208632a: pop    rbx
    0x208632b: pop    r14
    0x208632d: pop    rbp
    0x208632e: ret
    */
    xp2::unimplemented(0x20862f0);
}

// XP2 pending 0x2086330
void DiplomaticActionHandler::TakeAction(GameCore::AI::DiplomaticActions action) {
    /* XP2 assembly
    0x2086330: push   rbp
    0x2086331: push   r14
    0x2086333: push   rbx
    0x2086334: mov    ebp,esi
    0x2086336: mov    rbx,rdi
    0x2086339: call   1f38210 <GameCore::AI::DiplomaticActionHandler::IsInitialized() const@plt>
    0x208633e: test   al,al
    0x2086340: je     208636a
    0x2086342: mov    edi,DWORD PTR [rbx+0x10]
    0x2086345: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208634a: mov    r14,rax
    0x208634d: mov    edi,DWORD PTR [rbx+0x14]
    0x2086350: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2086355: mov    rdi,QWORD PTR [rbx+0x8]
    0x2086359: mov    esi,ebp
    0x208635b: mov    rdx,r14
    0x208635e: mov    rcx,rax
    0x2086361: pop    rbx
    0x2086362: pop    r14
    0x2086364: pop    rbp
    0x2086365: jmp    1e5cc20 <GameCore::AI::DiplomaticActionEvaluators::TakeAction(GameCore::AI::DiplomaticActions, GameCore::Player::Instance&, GameCore::Player::Instance const&)@plt>
    0x208636a: pop    rbx
    0x208636b: pop    r14
    0x208636d: pop    rbp
    0x208636e: ret
    */
    xp2::unimplemented(0x2086330);
}

// Linux XP2 RVA 0x208e8f0
GameCore::FixedPoint DiplomaticActionHandler::GetWarValue() const {
    return m_warValue;
}

// Linux XP2 RVA 0x208e910
GameCore::FixedPoint DiplomaticActionHandler::GetWarCost() const {
    return m_warValuePenalties;
}

// Linux XP2 RVA 0x208eb90
GameCore::FixedPoint DiplomaticActionHandler::GetAllianceValue() const {
    return m_allianceValue;
}

// Linux XP2 RVA 0x2085aa0
void DiplomaticActionHandler::DesirabilityEvaluator::Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action) {
    m_parent = parent;
    m_action = action;
}

// Linux XP2 RVA 0x2085c00
void DiplomaticActionHandler::DesirabilityEvaluator::Evaluate() {
    const auto& game = Context::Globals::GetContext()->GetStream().game;
    const auto& owner = game.players.at(int(m_parent->m_owner));
    const auto& opponent = game.players.at(int(m_parent->m_opponent));
    const auto& ai = owner.GetDiplomaticAI();
    m_parent->m_cost[unsigned(m_action)] = m_parent->m_evaluators->Cost(m_action, owner, opponent, &ai);
    m_parent->m_desirability[unsigned(m_action)] =
        m_parent->m_evaluators->Desirability(m_action, owner, opponent, &ai);
}

// Linux XP2 RVA 0x2086370
DiplomaticActionHandler::DesirabilityEvaluator::DesirabilityEvaluator() {
    m_parent = nullptr;
    m_action = DiplomaticActions{-1};
}

} // namespace GameCore::AI
