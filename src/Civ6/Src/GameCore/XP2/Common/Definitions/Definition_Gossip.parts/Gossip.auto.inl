#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.parts/Gossip.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Gossip::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Gossip::SetErasUntilObsolete(int32 erasUntilObsolete) {
    this->m_ErasUntilObsolete = erasUntilObsolete;
}
inline void GameCore::Definition::Gossip::SetIsFilter(bool filter) {
    this->m_Filter = filter;
}
inline void GameCore::Definition::Gossip::SetLevelRequired(int32 levelRequired) {
    this->m_LevelRequired = levelRequired;
}
inline void GameCore::Definition::Gossip::SetVisibilityLevel(int32 visibilityLevel) {
    this->m_VisibilityLevel = visibilityLevel;
}
inline void GameCore::Definition::Gossip::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Gossip::GetTypeHash() const {
    return m_GossipTypeHash;
}
inline uint32 GameCore::Definition::Gossip::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline bool GameCore::Definition::Gossip::IsFilter() const {
    return m_Filter;
}
inline uint32 GameCore::Definition::Gossip::GetGossipTypeHash() const {
    return m_GossipTypeHash;
}
inline int32 GameCore::Definition::Gossip::GetErasUntilObsolete() const {
    return m_ErasUntilObsolete;
}
inline int32 GameCore::Definition::Gossip::GetLevelRequired() const {
    return m_LevelRequired;
}
namespace GameCore::Definition {
inline void Gossip::SetGossipType(const char * gossipType) {
    if (gossipType) {
        m_GossipType = gossipType;
        m_GossipTypeHash = GameCore::Utilities::MakeHash(gossipType);
    } else {
        m_GossipType.Empty();
        m_GossipTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Gossip::SetMessage(const char * message) {
    if (message) {
        m_Message = message;
    } else {
        m_Message.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Gossip::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Gossip::GetTypeName() const {
    return m_GossipType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Gossip::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}
