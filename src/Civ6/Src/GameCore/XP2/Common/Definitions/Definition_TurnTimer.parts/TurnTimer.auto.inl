#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnTimer.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::TurnTimer::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TurnTimer::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::TurnTimer::GetTypeHash() const {
    return m_TurnTimerTypeHash;
}
namespace GameCore::Definition {
inline void TurnTimer::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void TurnTimer::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void TurnTimer::SetTurnTimerType(const char * turnTimerType) {
    if (turnTimerType) {
        m_TurnTimerType = turnTimerType;
        m_TurnTimerTypeHash = GameCore::Utilities::MakeHash(turnTimerType);
    } else {
        m_TurnTimerType.Empty();
        m_TurnTimerTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void TurnTimer::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * TurnTimer::GetTypeName() const {
    return m_TurnTimerType.c_str();
}
}
namespace GameCore::Definition {
inline const char * TurnTimer::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
}
