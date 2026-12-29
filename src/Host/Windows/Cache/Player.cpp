#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/GovernorID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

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

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e3b10
Instance* Manager::AllocateInstance(PlayerTypes player) {
    const int id = static_cast<int>(player);
    if (m_aIDToPlayer[id]) return m_aIDToPlayer[id];

    PlayerPtr instance(new (Platform::GetMemBlockType(), "Cache_Player_Manager.cpp", 85, 51, 0) Instance(player));
    Instance* result = instance.get();
    size_t index = 0;
    while (index < m_aAllocatedPlayers.size() && m_aAllocatedPlayers[index]) ++index;
    if (index == m_aAllocatedPlayers.size()) m_aAllocatedPlayers.push_back(std::move(instance));
    else m_aAllocatedPlayers[index] = std::move(instance);

    m_aIndexToPlayer[index] = result;
    m_aIDToPlayer[id] = result;
    m_aIDToIndex[id] = static_cast<int>(index);
    m_aIDToID[id] = player;
    return result;
}

} // namespace GameCore::Cache::Player

const GameCore::PlayerTypes* GameCore::Cache::Player::Manager::GetPlayerToID() const {
    return m_aIDToID.data();
}
