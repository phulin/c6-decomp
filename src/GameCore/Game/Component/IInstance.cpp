#include "GameCore/Game/Component/IInstance.hpp"

namespace GameCore::Game::Component {

// Linux XP2 RVA 0x2976d30
IInstance::IInstance() = default;

// Linux XP2 RVA 0x2976d50
// Linux XP2 RVA 0x2976d60
IInstance::~IInstance() = default;

// XP2 pending 0x2976d90
bool IInstance::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2976d90: mov    al,0x1
    0x2976d92: ret
    */
    xp2::unimplemented(0x2976d90);
}

// XP2 pending 0x2976da0
bool IInstance::InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    /* XP2 assembly
    0x2976da0: mov    al,0x1
    0x2976da2: ret
    */
    xp2::unimplemented(0x2976da0);
}

} // namespace GameCore::Game::Component
