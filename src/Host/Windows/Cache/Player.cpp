#include "Reconstruction/inc/AutoVariableBodies.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::Cache::Player {

Instance* Manager::EditValidPlayer(PlayerTypes player) {
    return IsValid(player) ? m_aIDToPlayer[static_cast<unsigned>(player)] : nullptr;
}

int Resources::GetResourceImportPerTurn(ResourceTypes resource) const {
    return m_kValues.m_aImportedResourcePerTurn[static_cast<size_t>(GameCore::Types::GetIndex(resource))];
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Governor {

GameCore::Player::GovernorID Instance::GetComponentID() const {
    return GameCore::Player::GovernorID(m_kVariants.m_eOwningPlayer, m_kVariants.m_iGovernorID);
}

} // namespace GameCore::Cache::Governor

const GameCore::PlayerTypes* GameCore::Cache::Player::Manager::GetPlayerToID() const {
    return m_aIDToID.data();
}
