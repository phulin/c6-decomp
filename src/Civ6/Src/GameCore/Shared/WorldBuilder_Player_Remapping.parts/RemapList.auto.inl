#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Remapping.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Remapping.h"
namespace GameCore::WorldBuilder::Player::Remapping {
inline const Entry* RemapList::FindTarget(PlayerTypes ePlayer) const {
    for (const auto& entry : *this)
        if (entry.eTargetPlayer == ePlayer) return &entry;
    return nullptr;
}
}
namespace GameCore::WorldBuilder::Player::Remapping {
inline const Entry* RemapList::FindSource(uint uiWBPlayerID) const {
    for (const auto& entry : *this)
        if (entry.uiWorldBuilderPlayerID == uiWBPlayerID) return &entry;
    return nullptr;
}
}
