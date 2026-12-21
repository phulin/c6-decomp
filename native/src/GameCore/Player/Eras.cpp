#include "GameCore/Context/Globals.hpp"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Instance.hpp"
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

// Linux XP2 RVA 0x2aee980
bool Eras::HasGoldenAge() const {
    if (!Context::Globals::GetGame()) return false;
    if (!(m_pkPlayer != nullptr)) return false;
    return Game::Eras::Get().HasGoldenAge(m_pkPlayer->GetID());
}

// Linux XP2 RVA 0x2aeea00
bool Eras::HasDarkAge() const {
    if (!Context::Globals::GetGame()) return false;
    if (!(m_pkPlayer != nullptr)) return false;
    return Game::Eras::Get().HasDarkAge(m_pkPlayer->GetID());
}

// Linux XP2 RVA 0x2aeea80
void Eras::DoTurnActivate() {
    SetEra(CalculateEra());
    m_eGameEra = Game::Eras::Get().GetCurrentEra();
}

} // namespace GameCore::Player
