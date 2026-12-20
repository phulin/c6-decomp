#include "GameCore/Random.hpp"
#include "AutoVariableString.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d48cc0
void GameCore::Random::Uninitialize() {
}

// Linux XP2 RVA 0x2d48d50
void GameCore::Random::RecordCallStack() {
}

// Linux XP2 RVA 0x2d48e80
uint32 GameCore::Random::GetCallCount() const {
    return m_ulCallCount;
}

// Linux XP2 RVA 0x2d48e90
uint32 GameCore::Random::GetResetCount() const {
    return m_ulResetCount;
}

// Linux XP2 RVA 0x2d48f30
bool GameCore::Random::GetCallStackDebuggingEnabled() const {
    return false;
}

// Linux XP2 RVA 0x2d48f40
void GameCore::Random::SetCallStackDebuggingEnabled(bool enabled) {
}

// Linux XP2 RVA 0x2d48f50
void GameCore::Random::ClearCallstacks() {
}

namespace GameCore {

// Linux XP2 RVA 0x2d48ca0
bool Random::operator!=(const GameCore::Random & other) const { return !(*this == other); }

} // namespace GameCore

// Linux XP2 RVA 0x2662080
void GameCore::Random::SetSynchronous(bool value) { this->m_bSynchronous = value; }
