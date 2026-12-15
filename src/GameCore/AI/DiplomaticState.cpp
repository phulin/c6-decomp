#include "GameCore/AI/DiplomaticState.hpp"
#include "GameCore/City/Transfer.hpp"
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

    auto& game = Context::Globals::GetContext()->GetStream().game;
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
    const auto& game = context->GetStream().game;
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

// Linux XP2 RVA 0x20961d0
void DiplomaticState::UpdateState(GameCore::AI::Diplomatic * ownerDiplomacy) {
    if (!m_isActive || m_isUpdating || m_opponent == PlayerTypes{-1}) return;
    m_isUpdating = true;
    m_hasChangedState = false;
    m_desiredActions.clear();
    for (auto action : m_allowedActions)
        if (FixedPoint{} < ownerDiplomacy->DealValue(action, m_opponent)) m_desiredActions.push_back(action);

    for (auto& transition : m_transitions) {
        if (!transition.MustTransition()) continue;
        const bool change = transition.RunTransitionScript();
        if (!change && !m_hasChangedState) continue;
        if (!m_hasChangedState) ChangeState(transition.GetStateIndex(), false);
        m_isUpdating = false;
        return;
    }

    DiplomaticTransition* best = nullptr;
    for (auto& transition : m_transitions) {
        if (!transition.WantsTransition()) continue;
        const auto compatible = [&](DiplomaticActions action) {
            const auto& valid = Definitions::GetDiplomaticActionDefinitions().At(unsigned(action))->GetValidStates();
            // XP2 compares to the transition row index here, not its destination.
            return std::any_of(valid.begin(), valid.end(), [&](const auto* row) {
                return row && int(row->GetCollectionIndex()) == transition.GetTransitionIndex();
            });
        };
        if (!std::all_of(m_desiredActions.begin(), m_desiredActions.end(), compatible)) continue;
        if (!best || best->TransitionScore() < transition.TransitionScore()) best = &transition;
    }
    if (best && best->RunTransitionScript() && !m_hasChangedState)
        ChangeState(best->GetStateIndex(), false);
    m_isUpdating = false;
}

// Linux XP2 RVA 0x20964f0
void DiplomaticState::UpdateScore(const GameCore::AI::Diplomatic * ownerDiplomacy) {
    if (!m_isActive || m_opponent == PlayerTypes{-1}) return;
    const FixedPoint score{ownerDiplomacy->GetDiplomaticScore(m_opponent)};
    for (auto& transition : m_transitions) transition.Setup(ownerDiplomacy, m_opponent, score);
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
