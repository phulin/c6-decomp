#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Manager.h"

namespace GameCore::WorldBuilder::Player {

// Linux XP2 RVA 0x2d6cb50
void CommandInitializeBase::Close() {
    CopyState(static_cast<GameCore::WorldBuilder::Player::CommandInitializeBase::States>(1));
}

} // namespace GameCore::WorldBuilder::Player
