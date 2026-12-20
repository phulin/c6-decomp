#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Eras.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2036940
GameCore::EraTypes Eras::GetGameEra() const {
    return m_eGameEra.get();
}

// Linux XP2 RVA 0x24235f0
GameCore::EraTypes Eras::GetEra() const {
    return m_eEra.get();
}

// Linux XP2 RVA 0x2aee750
void Eras::Reset() {
    m_eEra = EraTypes::NO_ERA;
}

} // namespace GameCore::Player
