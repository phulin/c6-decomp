#include "GameCore/AI/ActionEvalVector.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x206d490
GameCore::AI::ActionEvalVector::iterator ActionEvalVector::begin() {
    return m_actions.begin();
}

// Linux XP2 RVA 0x206d4a0
GameCore::AI::ActionEvalVector::iterator ActionEvalVector::end() {
    return m_actions.end();
}

// Linux XP2 RVA 0x206d4d0
void ActionEvalVector::Uninitialize() {
    m_actions.clear();
    m_isUpdated = false;
}

// Linux XP2 RVA 0x206d980
const GameCore::AI::DiplomaticActionHandler & ActionEvalVector::operator[](int i) const {
    return m_actions[i];
}

// Linux XP2 RVA 0x206da00
GameCore::AI::DiplomaticActionHandler & ActionEvalVector::operator[](int i) {
    return m_actions[i];
}

// Linux XP2 RVA 0x206da20
bool ActionEvalVector::IsReady() const {
    return m_isUpdated;
}

// Linux XP2 RVA 0x20756c0
// Linux XP2 RVA 0x208ec90
ActionEvalVector::~ActionEvalVector() = default;

// Linux XP2 RVA 0x20757a0
GameCore::AI::ActionEvalVector & ActionEvalVector::operator=(GameCore::AI::ActionEvalVector && rhs) {
    Platform::Job::operator=(rhs);
    if (this != &rhs) {
        // Distinct inline allocators cannot transfer the block. Move each
        // element into empty storage and retain the source slot count.
        m_actions.clear();
        m_actions.resize(rhs.m_actions.size());
        std::move(rhs.m_actions.begin(), rhs.m_actions.end(), m_actions.begin());
    }
    m_isUpdated = rhs.m_isUpdated;
    return *this;
}

// Linux XP2 RVA 0x20825a0
void ActionEvalVector::ResetTurn() {
    m_isUpdated = false;
}

// XP2 pending 0x2084460
AutoVariableString ActionEvalVector::toString() const {
    /* XP2 assembly
    0x2084460: push   r14
    0x2084462: push   rbx
    0x2084463: push   rax
    0x2084464: mov    r14,rsi
    0x2084467: mov    rbx,rdi
    0x208446a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x208446f: mov    esi,0x80
    0x2084474: mov    rdi,rbx
    0x2084477: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x208447c: movzx  edx,BYTE PTR [r14+0x2250]
    0x2084484: lea    rsi,[rip+0xd81f40]        # 2e063cb <typeinfo name for GameCore::Message::Slot<GameCore::AI::Diplomatic, void, GameCore::PlayerTypes, int, int>(GameCore::AI::Diplomatic*, void (GameCore::AI::Diplomatic::*)(GameCore::PlayerTypes, int, int))::{lambda(GameCore::PlayerTypes, int, int)#1}+0xdb>
    0x208448b: xor    eax,eax
    0x208448d: mov    rdi,rbx
    0x2084490: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2084495: add    r14,0x28
    0x2084499: mov    rdi,rbx
    0x208449c: mov    rsi,r14
    0x208449f: call   1e19cd0 <AutoVariableString& operator<< <GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::DiplomaticActionHandler, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64u, 1u, 0u> > const&)@plt>
    0x20844a4: mov    rax,rbx
    0x20844a7: add    rsp,0x8
    0x20844ab: pop    rbx
    0x20844ac: pop    r14
    0x20844ae: ret
    0x20844af: mov    r14,rax
    0x20844b2: mov    rdi,rbx
    0x20844b5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20844ba: mov    rdi,r14
    0x20844bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2084460);
}

// Linux XP2 RVA 0x2086380
ActionEvalVector::ActionEvalVector() = default;

// Linux XP2 RVA 0x20863d0
void ActionEvalVector::Initialize(int numPlayers) {
    m_actions.resize(numPlayers);
}

// Linux XP2 RVA 0x20863e0
void ActionEvalVector::Execute(const uint32_t nThreadID) {
    for (auto& handler : m_actions)
        if (handler.IsInitialized()) handler.Execute(nThreadID);
    m_isUpdated = true;
}

} // namespace GameCore::AI
