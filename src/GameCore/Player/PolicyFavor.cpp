#include "GameCore/Player/PolicyFavor.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a81880
PolicyFavor::PolicyFavor()
    : m_ePolicy(PolicyTypes(-1)), m_iFavorPerTurn(0) {}

} // namespace GameCore::Player
