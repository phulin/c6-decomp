#include "GameCore/ParentPtr.inl"
#include "GameCore/FreeCities/Manager.hpp"

namespace GameCore::FreeCities {

// Linux XP2 RVA 0x294e0b0
void Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x294e0c0
void Manager::Reset() {
    UninitializeSignals();
    m_player = nullptr;
}

// Linux XP2 RVA 0x294e100
void Manager::UninitializeSignals() {
    m_cityTransferredHandle.Unsubscribe();
    m_improvementPillagedHandle.Unsubscribe();
    m_buildingPillagedHandle.Unsubscribe();
    m_districtPillagedHandle.Unsubscribe();
    m_combatOccurredHandle.Unsubscribe();
    m_cityLocationHandle.Unsubscribe();
}

} // namespace GameCore::FreeCities
