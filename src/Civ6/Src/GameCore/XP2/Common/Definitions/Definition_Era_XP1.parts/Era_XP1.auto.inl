#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Era_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Era_XP1::SetLiberatedEnvoys(int32 liberatedEnvoys) {
    this->m_LiberatedEnvoys = liberatedEnvoys;
}
inline void GameCore::Definition::Era_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Era_XP1::GetTypeHash() const {
    return m_EraTypeHash;
}
inline int32 GameCore::Definition::Era_XP1::GetLiberatedEnvoys() const {
    return m_LiberatedEnvoys;
}
namespace GameCore::Definition {
inline void Era_XP1::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Era_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Era_XP1::GetGameEraMaximumTurns() const {
    return m_GameEraMaximumTurns;
}
}
namespace GameCore::Definition {
inline void Era_XP1::SetGameEraMaximumTurns(const GameCore::Optional<int> & gameEraMaximumTurns) {
    m_GameEraMaximumTurns = gameEraMaximumTurns;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Era_XP1::GetGameEraMinimumTurns() const {
    return m_GameEraMinimumTurns;
}
}
namespace GameCore::Definition {
inline void Era_XP1::SetGameEraMinimumTurns(const GameCore::Optional<int> & gameEraMinimumTurns) {
    m_GameEraMinimumTurns = gameEraMinimumTurns;
}
}
