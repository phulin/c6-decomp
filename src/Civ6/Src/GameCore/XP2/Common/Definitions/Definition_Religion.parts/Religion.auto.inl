#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Religion::GetTypeHash() const {
    return m_ReligionTypeHash;
}
inline void GameCore::Definition::Religion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Religion::SetIsPantheon(bool pantheon) {
    this->m_Pantheon = pantheon;
}
inline void GameCore::Definition::Religion::SetIsRequiresCustomName(bool requiresCustomName) {
    this->m_RequiresCustomName = requiresCustomName;
}
inline int32 GameCore::Definition::Religion::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Religion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Religion::GetReligionTypeHash() const {
    return m_ReligionTypeHash;
}
namespace GameCore::Definition {
inline void Religion::SetColor(const char * color) {
    if (color) m_Color = color;
    else m_Color.Empty();
}
}
namespace GameCore::Definition {
inline void Religion::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}
}
namespace GameCore::Definition {
inline void Religion::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Religion::SetReligionType(const char * religionType) {
    if (religionType) {
        m_ReligionType = religionType;
        m_ReligionTypeHash = GameCore::Utilities::MakeHash(religionType);
    } else {
        m_ReligionType.Empty();
        m_ReligionTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Religion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Religion::GetTypeName() const { return m_ReligionType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Religion::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * Religion::GetReligionType() const { return m_ReligionType.c_str(); }
}
namespace GameCore::Definition {
}
