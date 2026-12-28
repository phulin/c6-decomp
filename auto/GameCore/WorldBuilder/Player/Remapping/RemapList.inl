#pragma once
#include "GameCore/WorldBuilder/Player/Remapping/RemapList.hpp"
#include "GameCore/WorldBuilder/Player/Remapping/Entry.hpp"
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
