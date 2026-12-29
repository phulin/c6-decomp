#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::CoastalLowland::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CoastalLowland::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::CoastalLowland::GetTypeHash() const {
    return m_CoastalLowlandTypeHash;
}
inline uint32 GameCore::Definition::CoastalLowland::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::CoastalLowland::GetFloodedEventHash() const {
    return m_FloodedEventHash;
}
inline uint32 GameCore::Definition::CoastalLowland::GetSubmergedEventHash() const {
    return m_SubmergedEventHash;
}
namespace GameCore::Definition {
inline void CoastalLowland::SetCoastalLowlandType(const char * coastalLowlandType) {
    if (coastalLowlandType) {
        m_CoastalLowlandType = coastalLowlandType;
        m_CoastalLowlandTypeHash = GameCore::Utilities::MakeHash(coastalLowlandType);
    } else {
        m_CoastalLowlandType.Empty();
        m_CoastalLowlandTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void CoastalLowland::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}
}
namespace GameCore::Definition {
inline void CoastalLowland::SetFloodedEvent(const char * floodedEvent) {
    if (floodedEvent) {
        m_FloodedEvent = floodedEvent;
        m_FloodedEventHash = GameCore::Utilities::MakeHash(floodedEvent);
    } else {
        m_FloodedEvent.Empty();
        m_FloodedEventHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void CoastalLowland::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void CoastalLowland::SetSubmergedEvent(const char * submergedEvent) {
    if (submergedEvent) {
        m_SubmergedEvent = submergedEvent;
        m_SubmergedEventHash = GameCore::Utilities::MakeHash(submergedEvent);
    } else {
        m_SubmergedEvent.Empty();
        m_SubmergedEventHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void CoastalLowland::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * CoastalLowland::GetTypeName() const {
    return m_CoastalLowlandType.c_str();
}
}
namespace GameCore::Definition {
inline const char * CoastalLowland::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
}
