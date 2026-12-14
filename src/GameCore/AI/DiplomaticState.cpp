#include "GameCore/AI/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "Serialization/GameStream.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x206d8d0
bool DiplomaticState::IsValid() const { return m_isActive; }

// Linux XP2 RVA 0x206d8e0
GameCore::PlayerTypes DiplomaticState::GetOpponent() const { return m_opponent; }

// Linux XP2 RVA 0x206d8f0
void DiplomaticState::Activate(bool active) { this->m_isActive = active; }

// Linux XP2 RVA 0x206d940
bool DiplomaticState::HasChangedState() const { return m_hasChangedState; }

// Linux XP2 RVA 0x206d950
const GameCore::AI::ActionList & DiplomaticState::GetAllowedActions() const {
    return m_allowedActions;
}

// Linux XP2 RVA 0x206df60
const char * DiplomaticState::GetStateName() const {
    return m_stateName.c_str();
}

// Linux XP2 RVA 0x206df70
int DiplomaticState::GetStateIndex() const { return m_stateIndex; }

// Linux XP2 RVA 0x206e000
GameCore::FixedPoint DiplomaticState::GetDiplomaticBonus() const {
    return m_diplomaticBonus;
}

// Linux XP2 RVA 0x206f940
const GameCore::AI::ActionList & DiplomaticState::GetResponseActions() const {
    return m_responseActions;
}

// Linux XP2 RVA 0x2094e90
void DiplomaticState::ChangeState(int stateIndex, bool fromLoad) {
    const auto* row = Definitions::GetDiplomaticStateDefinitions().At(stateIndex);
    if (!row) return;
    const int previous = m_stateIndex;
    m_stateName = row->GetStateType();
    m_stateIndex = stateIndex;
    m_diplomaticBonus = row->GetDiplomaticYieldBonus() * 0.01f;
    m_hasChangedState = true;
    m_allowedActions.clear();
    m_responseActions.clear();
    m_transitions.clear();
    m_transitions.reserve(row->GetTransitionsOut().GetCount());
    m_triggers.clear();
    m_triggers.reserve(Definitions::GetDiplomaticTriggerDefinitions().GetCount());

    for (const auto* link : row->GetValidActions()) {
        if (!link || !link->GetDiplomaticActionReference()) continue;
        auto& list = link->IsAiAllowed() && !link->GetTransitionStateReference()
            ? m_allowedActions : m_responseActions;
        list.push_back(static_cast<DiplomaticActions>(link->GetDiplomaticActionReference()->GetCollectionIndex()));
    }
    std::sort(m_allowedActions.begin(), m_allowedActions.end());
    std::sort(m_responseActions.begin(), m_responseActions.end());
    for (const auto* transition : row->GetTransitionsOut()) {
        m_transitions.emplace_back();
        m_transitions.back().Initialize(transition->GetCollectionIndex(), m_allowedActions);
    }

    auto& game = Context::Globals::GetContext()->stream.game;
    const auto level = [&](PlayerTypes id) {
        return game.config.GetPlayerConfiguration(static_cast<unsigned>(id)).GetCivilizationLevelTypeID();
    };
    const auto ownerLevel = level(m_owner);
    const auto opponentLevel = level(m_opponent);
    for (const auto& transition : Definitions::GetDiplomaticTriggeredTransitionDefinitions()) {
        if (transition->GetCivLevelReference()->GetCivilizationLevelTypeHash() != ownerLevel ||
            transition->GetOpponentCivLevelReference()->GetCivilizationLevelTypeHash() != opponentLevel) continue;
        const auto& required = transition->GetTriggerReference()->GetRequiredStateCollection();
        if (required.GetCount() && !required.Contains(row)) continue;
        m_triggers.emplace_back();
        m_triggers.back().Initialize(transition.get());
    }
    if (m_isActive && !fromLoad) {
        auto& owner = game.players.at(static_cast<unsigned>(m_owner));
        if (owner.player_signals)
            owner.GetSignals().changed_diplomatic_state.Emit(static_cast<int>(m_opponent), previous, m_stateIndex);
    }
}

// XP2 pending 0x2095280
AutoVariableString DiplomaticState::toString() const {
    /* XP2 assembly
    0x2095280: push   rbp
    0x2095281: push   r15
    0x2095283: push   r14
    0x2095285: push   r13
    0x2095287: push   r12
    0x2095289: push   rbx
    0x209528a: push   rax
    0x209528b: mov    rbx,rsi
    0x209528e: mov    r14,rdi
    0x2095291: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2095296: mov    esi,0x200
    0x209529b: mov    rdi,r14
    0x209529e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x20952a3: mov    eax,DWORD PTR [rbx]
    0x20952a5: mov    DWORD PTR [rsp+0x4],eax
    0x20952a9: mov    eax,DWORD PTR [rbx+0xc0]
    0x20952af: mov    DWORD PTR [rsp],eax
    0x20952b2: lea    rdi,[rbx+0x8]
    0x20952b6: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20952bb: mov    r13,rax
    0x20952be: mov    ebp,DWORD PTR [rbx+0x10]
    0x20952c1: movzx  r15d,BYTE PTR [rbx+0x18]
    0x20952c6: movzx  r12d,BYTE PTR [rbx+0x19]
    0x20952cb: lea    rdi,[rbx+0x14]
    0x20952cf: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x20952d4: cvtss2sd xmm0,xmm0
    0x20952d8: lea    rsi,[rip+0xd72b65]        # 2e07e44 <typeinfo name for GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}+0xb4>
    0x20952df: mov    al,0x1
    0x20952e1: mov    rdi,r14
    0x20952e4: mov    edx,DWORD PTR [rsp]
    0x20952e7: mov    ecx,DWORD PTR [rsp+0x4]
    0x20952eb: mov    r8,r13
    0x20952ee: mov    r9d,ebp
    0x20952f1: push   r12
    0x20952f3: push   r15
    0x20952f5: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x20952fa: add    rsp,0x10
    0x20952fe: lea    rsi,[rbx+0x20]
    0x2095302: mov    rdi,r14
    0x2095305: call   1f54050 <AutoVariableString& operator<< <GameCore::AI::DiplomaticActions, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x209530a: lea    rsi,[rbx+0x40]
    0x209530e: mov    rdi,r14
    0x2095311: call   1f54050 <AutoVariableString& operator<< <GameCore::AI::DiplomaticActions, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x2095316: lea    rsi,[rip+0xd72b82]        # 2e07e9f <typeinfo name for GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}+0x10f>
    0x209531d: mov    rdi,r14
    0x2095320: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2095325: add    rbx,0x60
    0x2095329: mov    rdi,r14
    0x209532c: mov    rsi,rbx
    0x209532f: call   1f54050 <AutoVariableString& operator<< <GameCore::AI::DiplomaticActions, eastl::allocator>(AutoVariableString&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator> const&)@plt>
    0x2095334: mov    rax,r14
    0x2095337: add    rsp,0x8
    0x209533b: pop    rbx
    0x209533c: pop    r12
    0x209533e: pop    r13
    0x2095340: pop    r14
    0x2095342: pop    r15
    0x2095344: pop    rbp
    0x2095345: ret
    0x2095346: mov    rbx,rax
    0x2095349: mov    rdi,r14
    0x209534c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2095351: mov    rdi,rbx
    0x2095354: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2095280);
}

// Linux XP2 RVA 0x2095c90
DiplomaticState::DiplomaticState() = default;

// Linux XP2 RVA 0x2095d70
DiplomaticState::~DiplomaticState() {
    m_transitions.clear();
    m_triggers.clear();
}

// XP2 pending 0x2095de0
DiplomaticState::DiplomaticState(GameCore::AI::DiplomaticState && rhs) {
    /* XP2 assembly
    0x2095de0: push   rbp
    0x2095de1: push   r15
    0x2095de3: push   r14
    0x2095de5: push   r13
    0x2095de7: push   r12
    0x2095de9: push   rbx
    0x2095dea: sub    rsp,0x18
    0x2095dee: mov    r13,rsi
    0x2095df1: mov    rbx,rdi
    0x2095df4: mov    DWORD PTR [rbx],0xffffffff
    0x2095dfa: lea    rdi,[rbx+0x8]
    0x2095dfe: mov    QWORD PTR [rsp+0x10],rdi
    0x2095e03: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2095e08: mov    DWORD PTR [rbx+0x10],0xffffffff
    0x2095e0f: lea    rdi,[rbx+0x14]
    0x2095e13: xor    esi,esi
    0x2095e15: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2095e1a: mov    WORD PTR [rbx+0x18],0x0
    0x2095e20: mov    BYTE PTR [rbx+0x1a],0x0
    0x2095e24: lea    rbp,[rbx+0x20]
    0x2095e28: mov    rdi,rbp
    0x2095e2b: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095e30: lea    r12,[rbx+0x40]
    0x2095e34: mov    rdi,r12
    0x2095e37: mov    QWORD PTR [rsp+0x8],rbp
    0x2095e3c: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095e41: lea    rbp,[rbx+0x60]
    0x2095e45: mov    rdi,rbp
    0x2095e48: call   1f3bbf0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::vector()@plt>
    0x2095e4d: mov    r14,rbx
    0x2095e50: sub    r14,0xffffffffffffff80
    0x2095e54: mov    rdi,r14
    0x2095e57: call   1eab4b0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::vector()@plt>
    0x2095e5c: lea    r15,[rbx+0xa0]
    0x2095e63: mov    rdi,r15
    0x2095e66: call   1f9bad0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::vector()@plt>
    0x2095e6b: mov    DWORD PTR [rbx+0xc0],0xffffffff
    0x2095e75: mov    rdi,rbx
    0x2095e78: mov    rsi,r13
    0x2095e7b: call   1f794f0 <GameCore::AI::DiplomaticState::operator=(GameCore::AI::DiplomaticState&&)@plt>
    0x2095e80: add    rsp,0x18
    0x2095e84: pop    rbx
    0x2095e85: pop    r12
    0x2095e87: pop    r13
    0x2095e89: pop    r14
    0x2095e8b: pop    r15
    0x2095e8d: pop    rbp
    0x2095e8e: ret
    0x2095e8f: mov    rbx,rax
    0x2095e92: mov    rdi,r15
    0x2095e95: call   1f8e9b0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::~vector()@plt>
    0x2095e9a: jmp    2095e9f
    0x2095e9c: mov    rbx,rax
    0x2095e9f: mov    rdi,r14
    0x2095ea2: call   1e57cd0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::~vector()@plt>
    0x2095ea7: jmp    2095eac
    0x2095ea9: mov    rbx,rax
    0x2095eac: mov    rdi,rbp
    0x2095eaf: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095eb4: jmp    2095eb9
    0x2095eb6: mov    rbx,rax
    0x2095eb9: mov    rdi,r12
    0x2095ebc: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095ec1: jmp    2095ec6
    0x2095ec3: mov    rbx,rax
    0x2095ec6: mov    rdi,QWORD PTR [rsp+0x8]
    0x2095ecb: call   1e5fd90 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::~vector()@plt>
    0x2095ed0: jmp    2095ed5
    0x2095ed2: mov    rbx,rax
    0x2095ed5: mov    rdi,QWORD PTR [rsp+0x10]
    0x2095eda: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2095edf: mov    rdi,rbx
    0x2095ee2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2095de0);
}

// XP2 pending 0x2095ef0
GameCore::AI::DiplomaticState & DiplomaticState::operator=(GameCore::AI::DiplomaticState && rhs) {
    /* XP2 assembly
    0x2095ef0: push   r15
    0x2095ef2: push   r14
    0x2095ef4: push   r13
    0x2095ef6: push   r12
    0x2095ef8: push   rbx
    0x2095ef9: sub    rsp,0x10
    0x2095efd: mov    rbx,rsi
    0x2095f00: mov    r14,rdi
    0x2095f03: mov    eax,DWORD PTR [r14+0xc0]
    0x2095f0a: mov    ecx,DWORD PTR [rbx+0xc0]
    0x2095f10: mov    DWORD PTR [r14+0xc0],ecx
    0x2095f17: mov    DWORD PTR [rbx+0xc0],eax
    0x2095f1d: mov    eax,DWORD PTR [r14]
    0x2095f20: mov    ecx,DWORD PTR [rbx]
    0x2095f22: mov    DWORD PTR [r14],ecx
    0x2095f25: mov    DWORD PTR [rbx],eax
    0x2095f27: lea    r12,[r14+0x8]
    0x2095f2b: lea    r15,[rbx+0x8]
    0x2095f2f: mov    rdi,rsp
    0x2095f32: mov    rsi,r12
    0x2095f35: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2095f3a: mov    rdi,r12
    0x2095f3d: mov    rsi,r15
    0x2095f40: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2095f45: mov    rsi,rsp
    0x2095f48: mov    rdi,r15
    0x2095f4b: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2095f50: mov    rdi,rsp
    0x2095f53: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2095f58: mov    eax,DWORD PTR [r14+0x10]
    0x2095f5c: mov    ecx,DWORD PTR [rbx+0x10]
    0x2095f5f: mov    DWORD PTR [r14+0x10],ecx
    0x2095f63: mov    DWORD PTR [rbx+0x10],eax
    0x2095f66: lea    r15,[r14+0x14]
    0x2095f6a: lea    r12,[rbx+0x14]
    0x2095f6e: lea    r13,[rsp+0x8]
    0x2095f73: mov    rdi,r13
    0x2095f76: mov    rsi,r15
    0x2095f79: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2095f7e: mov    rdi,r15
    0x2095f81: mov    rsi,r12
    0x2095f84: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2095f89: mov    rdi,r12
    0x2095f8c: mov    rsi,r13
    0x2095f8f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2095f94: mov    al,BYTE PTR [r14+0x18]
    0x2095f98: mov    cl,BYTE PTR [rbx+0x18]
    0x2095f9b: mov    BYTE PTR [r14+0x18],cl
    0x2095f9f: mov    BYTE PTR [rbx+0x18],al
    0x2095fa2: mov    al,BYTE PTR [r14+0x19]
    0x2095fa6: mov    cl,BYTE PTR [rbx+0x19]
    0x2095fa9: mov    BYTE PTR [r14+0x19],cl
    0x2095fad: mov    BYTE PTR [rbx+0x19],al
    0x2095fb0: mov    al,BYTE PTR [r14+0x1a]
    0x2095fb4: mov    cl,BYTE PTR [rbx+0x1a]
    0x2095fb7: mov    BYTE PTR [r14+0x1a],cl
    0x2095fbb: mov    BYTE PTR [rbx+0x1a],al
    0x2095fbe: lea    rdi,[r14+0x20]
    0x2095fc2: lea    rsi,[rbx+0x20]
    0x2095fc6: call   1eb27f0 <void eastl::swap<GameCore::AI::DiplomaticActions, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&)@plt>
    0x2095fcb: lea    rdi,[r14+0x40]
    0x2095fcf: lea    rsi,[rbx+0x40]
    0x2095fd3: call   1eb27f0 <void eastl::swap<GameCore::AI::DiplomaticActions, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&)@plt>
    0x2095fd8: lea    rdi,[r14+0x60]
    0x2095fdc: lea    rsi,[rbx+0x60]
    0x2095fe0: call   1eb27f0 <void eastl::swap<GameCore::AI::DiplomaticActions, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>&)@plt>
    0x2095fe5: mov    rdi,r14
    0x2095fe8: sub    rdi,0xffffffffffffff80
    0x2095fec: mov    rsi,rbx
    0x2095fef: sub    rsi,0xffffffffffffff80
    0x2095ff3: call   1faa840 <void eastl::swap<GameCore::AI::DiplomaticTransition, eastl::allocator>(eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>&, eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>&)@plt>
    0x2095ff8: lea    rdi,[r14+0xa0]
    0x2095fff: add    rbx,0xa0
    0x2096006: mov    rsi,rbx
    0x2096009: call   1f8e210 <void eastl::swap<GameCore::AI::TriggeredTransition, eastl::allocator>(eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>&, eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>&)@plt>
    0x209600e: mov    rax,r14
    0x2096011: add    rsp,0x10
    0x2096015: pop    rbx
    0x2096016: pop    r12
    0x2096018: pop    r13
    0x209601a: pop    r14
    0x209601c: pop    r15
    0x209601e: ret
    0x209601f: mov    rbx,rax
    0x2096022: mov    rdi,rsp
    0x2096025: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x209602a: mov    rdi,rbx
    0x209602d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2095ef0);
}

// Linux XP2 RVA 0x2096040
void DiplomaticState::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent, bool allowSecondStateChange) {
    const bool changed = m_hasChangedState;
    m_isActive = m_isUpdating = m_hasChangedState = false;
    m_diplomaticBonus = 0;
    m_opponent = opponent;
    m_owner = owner;
    if (changed && !allowSecondStateChange) return;

    const auto* context = Context::Globals::GetContext();
    if (!context || !Context::Globals::GetDefinitions()) return;
    const auto& game = context->stream.game;
    const auto id = static_cast<unsigned>(owner);
    if (id >= game.players.size()) return;
    const auto* level = Definitions::GetCivilizationLevelDefinitions().Find(game.players[id].GetLevel(game.config));
    if (!level) return;
    const auto other = game.config.GetPlayerConfiguration(static_cast<unsigned>(opponent)).GetCivilizationLevelTypeID();
    for (const auto* start : level->GetDiplomaticStartCollection()) {
        if (start && start->GetOpponentCivLevelReference() &&
            start->GetOpponentCivLevelReference()->GetTypeHash() == other) {
            if (const auto* state = start->GetDiplomaticStateReference())
                ChangeState(state->GetCollectionIndex(), false);
            return;
        }
    }
}

// XP2 pending 0x2096140
void DiplomaticState::Uninitialize(GameCore::AI::Diplomatic * ownerDiplomacy) {
    /* XP2 assembly
    0x2096140: push   rbx
    0x2096141: mov    rbx,rdi
    0x2096144: mov    DWORD PTR [rbx],0xffffffff
    0x209614a: mov    rdi,rsi
    0x209614d: call   1f48050 <GameCore::AI::Diplomatic::GetPlayerId() const@plt>
    0x2096152: mov    edi,eax
    0x2096154: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2096159: mov    DWORD PTR [rbx+0xc0],0xffffffff
    0x2096163: mov    WORD PTR [rbx+0x19],0x0
    0x2096169: lea    rdi,[rbx+0x14]
    0x209616d: xor    esi,esi
    0x209616f: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2096174: lea    rdi,[rbx+0x8]
    0x2096178: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x209617d: mov    DWORD PTR [rbx+0x10],0xffffffff
    0x2096184: lea    rdi,[rbx+0x20]
    0x2096188: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x209618d: lea    rdi,[rbx+0x40]
    0x2096191: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x2096196: lea    rdi,[rbx+0x60]
    0x209619a: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x209619f: mov    rdi,rbx
    0x20961a2: sub    rdi,0xffffffffffffff80
    0x20961a6: call   1e68c30 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::clear()@plt>
    0x20961ab: add    rbx,0xa0
    0x20961b2: mov    rdi,rbx
    0x20961b5: pop    rbx
    0x20961b6: jmp    1e782a0 <eastl::vector<GameCore::AI::TriggeredTransition, eastl::allocator>::clear()@plt>
    */
    xp2::unimplemented(0x2096140);
}

// XP2 pending 0x20961c0
void DiplomaticState::InitializeSignals(GameCore::AI::Diplomatic * ownerDiplomacy) {
    /* XP2 assembly
    0x20961c0: ret
    */
    xp2::unimplemented(0x20961c0);
}

// XP2 pending 0x20961d0
void DiplomaticState::UpdateState(GameCore::AI::Diplomatic * ownerDiplomacy) {
    /* XP2 assembly
    0x20961d0: push   rbp
    0x20961d1: push   r15
    0x20961d3: push   r14
    0x20961d5: push   r13
    0x20961d7: push   r12
    0x20961d9: push   rbx
    0x20961da: sub    rsp,0x48
    0x20961de: mov    r12,rsi
    0x20961e1: mov    rbx,rdi
    0x20961e4: cmp    BYTE PTR [rbx+0x18],0x0
    0x20961e8: je     20964bb
    0x20961ee: cmp    BYTE PTR [rbx+0x19],0x0
    0x20961f2: jne    20964bb
    0x20961f8: cmp    DWORD PTR [rbx],0xffffffff
    0x20961fb: je     20964bb
    0x2096201: mov    WORD PTR [rbx+0x19],0x1
    0x2096207: lea    r15,[rbx+0x60]
    0x209620b: mov    rdi,r15
    0x209620e: call   1ec1080 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::clear()@plt>
    0x2096213: mov    QWORD PTR [rsp+0x10],rbx
    0x2096218: lea    rbx,[rbx+0x20]
    0x209621c: mov    rdi,rbx
    0x209621f: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x2096224: mov    rbp,rax
    0x2096227: mov    rdi,rbx
    0x209622a: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x209622f: mov    rbx,rax
    0x2096232: cmp    rbp,rbx
    0x2096235: je     2096298
    0x2096237: lea    r13,[rsp+0x40]
    0x209623c: lea    r14,[rsp+0x20]
    0x2096241: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2096250: mov    edx,DWORD PTR [rbp+0x0]
    0x2096253: mov    DWORD PTR [rsp+0x8],edx
    0x2096257: mov    rax,QWORD PTR [rsp+0x10]
    0x209625c: mov    ecx,DWORD PTR [rax]
    0x209625e: mov    rdi,r13
    0x2096261: mov    rsi,r12
    0x2096264: call   1eb2780 <GameCore::AI::Diplomatic::DealValue(GameCore::AI::DiplomaticActions, GameCore::PlayerTypes) const@plt>
    0x2096269: xor    esi,esi
    0x209626b: mov    rdi,r14
    0x209626e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2096273: mov    rdi,r13
    0x2096276: mov    rsi,r14
    0x2096279: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x209627e: test   al,al
    0x2096280: je     209628f
    0x2096282: mov    rdi,r15
    0x2096285: lea    rsi,[rsp+0x8]
    0x209628a: call   1f97460 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::push_back(GameCore::AI::DiplomaticActions const&)@plt>
    0x209628f: add    rbp,0x4
    0x2096293: cmp    rbx,rbp
    0x2096296: jne    2096250
    0x2096298: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x209629d: mov    rdi,rax
    0x20962a0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20962a5: mov    r14,QWORD PTR [rsp+0x10]
    0x20962aa: sub    r14,0xffffffffffffff80
    0x20962ae: mov    rdi,r14
    0x20962b1: call   1e78cb0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::begin()@plt>
    0x20962b6: mov    rbx,rax
    0x20962b9: mov    rdi,r14
    0x20962bc: call   1fb2130 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::end()@plt>
    0x20962c1: mov    rbp,rax
    0x20962c4: cmp    rbx,rbp
    0x20962c7: je     2096309
    0x20962c9: nop    DWORD PTR [rax+0x0]
    0x20962d0: mov    rdi,rbx
    0x20962d3: call   1fa3480 <GameCore::AI::DiplomaticTransition::MustTransition() const@plt>
    0x20962d8: test   al,al
    0x20962da: je     20962fd
    0x20962dc: mov    rdi,rbx
    0x20962df: call   1eea6e0 <GameCore::AI::DiplomaticTransition::RunTransitionScript()@plt>
    0x20962e4: mov    rcx,QWORD PTR [rsp+0x10]
    0x20962e9: movzx  ecx,BYTE PTR [rcx+0x1a]
    0x20962ed: test   al,al
    0x20962ef: jne    20964ae
    0x20962f5: test   cl,cl
    0x20962f7: jne    20964b2
    0x20962fd: add    rbx,0xc8
    0x2096304: cmp    rbp,rbx
    0x2096307: jne    20962d0
    0x2096309: mov    QWORD PTR [rsp+0x30],r15
    0x209630e: lea    rdi,[rsp+0x8]
    0x2096313: xor    esi,esi
    0x2096315: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x209631a: mov    rdi,r14
    0x209631d: call   1e78cb0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::begin()@plt>
    0x2096322: mov    rbx,rax
    0x2096325: mov    rdi,r14
    0x2096328: call   1fb2130 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::end()@plt>
    0x209632d: mov    r15,rax
    0x2096330: cmp    rbx,r15
    0x2096333: je     20964b2
    0x2096339: xor    eax,eax
    0x209633b: mov    QWORD PTR [rsp+0x18],rax
    0x2096340: mov    QWORD PTR [rsp+0x28],r15
    0x2096345: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2096350: mov    rdi,rbx
    0x2096353: call   1e11c70 <GameCore::AI::DiplomaticTransition::WantsTransition() const@plt>
    0x2096358: test   al,al
    0x209635a: je     2096465
    0x2096360: mov    rbp,QWORD PTR [rsp+0x30]
    0x2096365: mov    rdi,rbp
    0x2096368: call   1e37fe0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::begin()@plt>
    0x209636d: mov    r14,rax
    0x2096370: mov    rdi,rbp
    0x2096373: call   1e257e0 <eastl::vector<GameCore::AI::DiplomaticActions, eastl::allocator>::end()@plt>
    0x2096378: mov    r12,rax
    0x209637b: cmp    r14,r12
    0x209637e: je     2096402
    0x2096384: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2096389: mov    esi,DWORD PTR [r14]
    0x209638c: mov    rdi,rax
    0x209638f: call   1e088e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::At(unsigned int) const@plt>
    0x2096394: mov    rdi,rax
    0x2096397: call   1e95ff0 <GameCore::Definition::DiplomaticAction::GetValidStates() const@plt>
    0x209639c: mov    r13,rax
    0x209639f: mov    rdi,r13
    0x20963a2: call   1e2be80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::begin() const@plt>
    0x20963a7: mov    rbp,rax
    0x20963aa: mov    rdi,r13
    0x20963ad: call   1e63800 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::end() const@plt>
    0x20963b2: mov    r13,rax
    0x20963b5: cmp    rbp,r13
    0x20963b8: je     2096465
    0x20963be: xchg   ax,ax
    0x20963c0: mov    rdi,QWORD PTR [rbp+0x0]
    0x20963c4: test   rdi,rdi
    0x20963c7: je     20963de
    0x20963c9: call   1ec8b40 <GameCore::Definition::DiplomaticState::GetCollectionIndex() const@plt>
    0x20963ce: mov    r15d,eax
    0x20963d1: mov    rdi,rbx
    0x20963d4: call   1e164c0 <GameCore::AI::DiplomaticTransition::GetTransitionIndex() const@plt>
    0x20963d9: cmp    r15d,eax
    0x20963dc: je     20963f0
    0x20963de: add    rbp,0x8
    0x20963e2: cmp    r13,rbp
    0x20963e5: jne    20963c0
    0x20963e7: jmp    2096460
    0x20963e9: nop    DWORD PTR [rax+0x0]
    0x20963f0: add    r14,0x4
    0x20963f4: cmp    r14,r12
    0x20963f7: mov    r15,QWORD PTR [rsp+0x28]
    0x20963fc: jne    2096384
    0x2096402: cmp    QWORD PTR [rsp+0x18],0x0
    0x2096408: je     209642b
    0x209640a: lea    rbp,[rsp+0x38]
    0x209640f: mov    rdi,rbp
    0x2096412: mov    rsi,rbx
    0x2096415: call   1ebc600 <GameCore::AI::DiplomaticTransition::TransitionScore() const@plt>
    0x209641a: mov    rdi,rbp
    0x209641d: lea    rsi,[rsp+0x8]
    0x2096422: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2096427: test   al,al
    0x2096429: je     2096465
    0x209642b: lea    rbp,[rsp+0x20]
    0x2096430: mov    rdi,rbp
    0x2096433: mov    rsi,rbx
    0x2096436: call   1ebc600 <GameCore::AI::DiplomaticTransition::TransitionScore() const@plt>
    0x209643b: lea    rdi,[rsp+0x8]
    0x2096440: mov    rsi,rbp
    0x2096443: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2096448: mov    rax,rbx
    0x209644b: mov    QWORD PTR [rsp+0x18],rax
    0x2096450: jmp    2096465
    0x2096452: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2096460: mov    r15,QWORD PTR [rsp+0x28]
    0x2096465: add    rbx,0xc8
    0x209646c: cmp    rbx,r15
    0x209646f: jne    2096350
    0x2096475: mov    rbx,QWORD PTR [rsp+0x18]
    0x209647a: test   rbx,rbx
    0x209647d: je     20964b2
    0x209647f: mov    rdi,rbx
    0x2096482: call   1eea6e0 <GameCore::AI::DiplomaticTransition::RunTransitionScript()@plt>
    0x2096487: test   al,al
    0x2096489: je     20964b2
    0x209648b: mov    rax,QWORD PTR [rsp+0x10]
    0x2096490: cmp    BYTE PTR [rax+0x1a],0x0
    0x2096494: jne    20964b2
    0x2096496: mov    rdi,rbx
    0x2096499: call   1e4f780 <GameCore::AI::DiplomaticTransition::GetStateIndex() const@plt>
    0x209649e: xor    edx,edx
    0x20964a0: mov    rdi,QWORD PTR [rsp+0x10]
    0x20964a5: mov    esi,eax
    0x20964a7: call   1f96170 <GameCore::AI::DiplomaticState::ChangeState(int, bool)@plt>
    0x20964ac: jmp    20964b2
    0x20964ae: test   cl,cl
    0x20964b0: je     20964ca
    0x20964b2: mov    rax,QWORD PTR [rsp+0x10]
    0x20964b7: mov    BYTE PTR [rax+0x19],0x0
    0x20964bb: add    rsp,0x48
    0x20964bf: pop    rbx
    0x20964c0: pop    r12
    0x20964c2: pop    r13
    0x20964c4: pop    r14
    0x20964c6: pop    r15
    0x20964c8: pop    rbp
    0x20964c9: ret
    0x20964ca: mov    rdi,rbx
    0x20964cd: call   1e4f780 <GameCore::AI::DiplomaticTransition::GetStateIndex() const@plt>
    0x20964d2: xor    edx,edx
    0x20964d4: mov    rbx,QWORD PTR [rsp+0x10]
    0x20964d9: mov    rdi,rbx
    0x20964dc: mov    esi,eax
    0x20964de: call   1f96170 <GameCore::AI::DiplomaticState::ChangeState(int, bool)@plt>
    0x20964e3: mov    BYTE PTR [rbx+0x19],0x0
    0x20964e7: jmp    20964bb
    */
    xp2::unimplemented(0x20961d0);
}

// XP2 pending 0x20964f0
void DiplomaticState::UpdateScore(const GameCore::AI::Diplomatic * ownerDiplomacy) {
    /* XP2 assembly
    0x20964f0: push   rbp
    0x20964f1: push   r15
    0x20964f3: push   r14
    0x20964f5: push   r13
    0x20964f7: push   r12
    0x20964f9: push   rbx
    0x20964fa: sub    rsp,0x18
    0x20964fe: mov    r14,rsi
    0x2096501: mov    r15,rdi
    0x2096504: cmp    BYTE PTR [r15+0x18],0x0
    0x2096509: je     209657c
    0x209650b: mov    esi,DWORD PTR [r15]
    0x209650e: cmp    esi,0xffffffff
    0x2096511: je     209657c
    0x2096513: mov    rax,QWORD PTR [r14]
    0x2096516: mov    rdi,r14
    0x2096519: call   QWORD PTR [rax+0x58]
    0x209651c: lea    rdi,[rsp+0x8]
    0x2096521: mov    esi,eax
    0x2096523: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2096528: mov    rbp,r15
    0x209652b: sub    rbp,0xffffffffffffff80
    0x209652f: mov    rdi,rbp
    0x2096532: call   1e78cb0 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::begin()@plt>
    0x2096537: mov    rbx,rax
    0x209653a: mov    rdi,rbp
    0x209653d: call   1fb2130 <eastl::vector<GameCore::AI::DiplomaticTransition, eastl::allocator>::end()@plt>
    0x2096542: mov    r12,rax
    0x2096545: cmp    rbx,r12
    0x2096548: je     209657c
    0x209654a: lea    r13,[rsp+0x10]
    0x209654f: nop
    0x2096550: mov    ebp,DWORD PTR [r15]
    0x2096553: mov    rdi,r13
    0x2096556: lea    rsi,[rsp+0x8]
    0x209655b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2096560: mov    rdi,rbx
    0x2096563: mov    rsi,r14
    0x2096566: mov    edx,ebp
    0x2096568: mov    rcx,r13
    0x209656b: call   1e31cc0 <GameCore::AI::DiplomaticTransition::Setup(GameCore::AI::Diplomatic const*, GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x2096570: add    rbx,0xc8
    0x2096577: cmp    r12,rbx
    0x209657a: jne    2096550
    0x209657c: add    rsp,0x18
    0x2096580: pop    rbx
    0x2096581: pop    r12
    0x2096583: pop    r13
    0x2096585: pop    r14
    0x2096587: pop    r15
    0x2096589: pop    rbp
    0x209658a: ret
    */
    xp2::unimplemented(0x20964f0);
}

// XP2 pending 0x2096590
void DiplomaticState::ImmediateUpdate(GameCore::PlayerTypes opponent) {
    /* XP2 assembly
    0x2096590: push   rbx
    0x2096591: mov    rbx,rdi
    0x2096594: cmp    DWORD PTR [rbx],esi
    0x2096596: jne    20965cc
    0x2096598: mov    edi,DWORD PTR [rbx+0xc0]
    0x209659e: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x20965a3: mov    rdi,rax
    0x20965a6: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x20965ab: mov    rdi,rbx
    0x20965ae: mov    rsi,rax
    0x20965b1: call   1e8cd20 <GameCore::AI::DiplomaticState::UpdateScore(GameCore::AI::Diplomatic const*)@plt>
    0x20965b6: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20965bb: mov    rdi,rax
    0x20965be: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x20965c3: mov    rdi,rax
    0x20965c6: pop    rbx
    0x20965c7: jmp    1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x20965cc: pop    rbx
    0x20965cd: ret
    */
    xp2::unimplemented(0x2096590);
}

// Linux XP2 RVA 0x20965d0
void DiplomaticState::Trigger(GameCore::AI::DiplomaticTriggers trigger) {
    for (const auto& entry : m_triggers) {
        if (entry.Trigger() != trigger) continue;
        const int next = entry.Next();
        if (next < 0) return;
        if (next != m_stateIndex) ChangeState(next, false);
        m_hasChangedState = true;
        return;
    }
}

} // namespace GameCore::AI
