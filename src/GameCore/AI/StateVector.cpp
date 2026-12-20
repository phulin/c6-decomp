#include "GameCore/AI/StateVector.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x206c510
GameCore::AI::StateVector::iterator StateVector::begin() {
    return m_states.begin();
}

// Linux XP2 RVA 0x206c520
GameCore::AI::StateVector::iterator StateVector::end() {
    return m_states.end();
}

// Linux XP2 RVA 0x206d450
GameCore::AI::DiplomaticState & StateVector::operator[](int i) {
    return m_states[i];
}

// Linux XP2 RVA 0x206d4b0
void StateVector::Uninitialize() {
    m_states.clear();
    m_isUpdated = false;
}

// Linux XP2 RVA 0x206d930
const GameCore::AI::DiplomaticState & StateVector::operator[](int i) const {
    return m_states[i];
}

// Linux XP2 RVA 0x2076640
// Linux XP2 RVA 0x20974c0
StateVector::~StateVector() = default;

// Linux XP2 RVA 0x2076720
GameCore::AI::StateVector & StateVector::operator=(GameCore::AI::StateVector && rhs) {
    Platform::Job::operator=(rhs);
    if (this != &rhs) {
        // Distinct inline allocators cannot transfer the block. Move each
        // element into empty storage and retain the source slot count.
        m_states.clear();
        m_states.resize(rhs.m_states.size());
        std::move(rhs.m_states.begin(), rhs.m_states.end(), m_states.begin());
    }
    m_isUpdated = rhs.m_isUpdated;
    return *this;
}

// Linux XP2 RVA 0x2082590
void StateVector::ResetTurn() {
    m_isUpdated = false;
}

// XP2 pending 0x20953b0
AutoVariableString StateVector::toString() const {
    /* XP2 assembly
    0x20953b0: push   r14
    0x20953b2: push   rbx
    0x20953b3: push   rax
    0x20953b4: mov    r14,rsi
    0x20953b7: mov    rbx,rdi
    0x20953ba: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x20953bf: mov    esi,0x80
    0x20953c4: mov    rdi,rbx
    0x20953c7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x20953cc: add    r14,0x28
    0x20953d0: mov    rdi,rbx
    0x20953d3: mov    rsi,r14
    0x20953d6: call   1e61ee0 <AutoVariableString& operator<< <GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::DiplomaticState, Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64u, 1u, 0u> > const&)@plt>
    0x20953db: mov    rax,rbx
    0x20953de: add    rsp,0x8
    0x20953e2: pop    rbx
    0x20953e3: pop    r14
    0x20953e5: ret
    0x20953e6: mov    r14,rax
    0x20953e9: mov    rdi,rbx
    0x20953ec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x20953f1: mov    rdi,r14
    0x20953f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20953b0);
}

// Linux XP2 RVA 0x2096650
StateVector::StateVector() = default;

// Linux XP2 RVA 0x20966a0
void StateVector::Initialize(int numPlayers) {
    m_states.resize(numPlayers);
}

// Linux XP2 RVA 0x20966b0
void StateVector::Execute(const uint32_t nThreadID) {
    for (auto& state : m_states) {
        if (!state.IsValid() || state.m_opponent == PlayerTypes{-1}) continue;
        for (auto& transition : state.m_transitions) transition.EvaluateTransition();
    }
    m_isUpdated = true;
}

unsigned StateVector::size() const { return m_states.size(); }

} // namespace GameCore::AI
