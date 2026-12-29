#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedVolcano::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedVolcano::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedVolcano::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedVolcano::GetTypeHash() const {
    return m_NamedVolcanoTypeHash;
}
namespace GameCore::Definition {
inline void NamedVolcano::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedVolcano::SetNamedVolcanoType(const char * namedVolcanoType) {
    if (namedVolcanoType) {
        m_NamedVolcanoType = namedVolcanoType;
        m_NamedVolcanoTypeHash = GameCore::Utilities::MakeHash(namedVolcanoType);
    } else {
        m_NamedVolcanoType.Empty();
        m_NamedVolcanoTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedVolcano::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedVolcano::GetTypeName() const {
    return m_NamedVolcanoType.c_str();
}
}
namespace GameCore::Definition {
inline const char * NamedVolcano::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void NamedVolcano::SetVolcanoCivilizations(CivilizationReferenceCollection && volcanoCivilizations) {
    m_VolcanoCivilizations = std::move(volcanoCivilizations);
}
}
