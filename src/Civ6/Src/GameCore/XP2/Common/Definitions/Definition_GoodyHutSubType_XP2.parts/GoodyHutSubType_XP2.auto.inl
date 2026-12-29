#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType_XP2.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::GoodyHutSubType_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GoodyHutSubType_XP2::SetIsCityState(bool cityState) {
    this->m_CityState = cityState;
}
inline void GameCore::Definition::GoodyHutSubType_XP2::SetIsStrategicResources(bool strategicResources) {
    this->m_StrategicResources = strategicResources;
}
inline void GameCore::Definition::GoodyHutSubType_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GoodyHutSubType_XP2::GetTypeHash() const {
    return m_SubTypeGoodyHutHash;
}
inline bool GameCore::Definition::GoodyHutSubType_XP2::IsCityState() const {
    return m_CityState;
}
inline bool GameCore::Definition::GoodyHutSubType_XP2::IsStrategicResources() const {
    return m_StrategicResources;
}
namespace GameCore::Definition {
inline void GoodyHutSubType_XP2::SetSubTypeGoodyHut(const char * subTypeGoodyHut) {
    if (subTypeGoodyHut) {
        m_SubTypeGoodyHut = subTypeGoodyHut;
        m_SubTypeGoodyHutHash = GameCore::Utilities::MakeHash(subTypeGoodyHut);
    } else {
        m_SubTypeGoodyHut.Empty();
        m_SubTypeGoodyHutHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GoodyHutSubType_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
