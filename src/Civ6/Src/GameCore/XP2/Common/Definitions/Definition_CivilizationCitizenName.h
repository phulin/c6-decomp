#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class CivilizationCitizenName final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CitizenName;
    ::String::Basic m_CivilizationType;
    bool m_Female : 1;
    bool m_Modern : 1;
public:
    // XP2 declaration 0x222a420
    CivilizationCitizenName() = default;
    // XP2 declaration 0x2279fb0
    // XP2 declaration 0x2279fe0
    CivilizationCitizenName(const GameCore::Definition::CivilizationCitizenName &);
    CivilizationCitizenName(GameCore::Definition::CivilizationCitizenName &&);
    GameCore::Definition::CivilizationCitizenName & operator=(const GameCore::Definition::CivilizationCitizenName &);
    GameCore::Definition::CivilizationCitizenName & operator=(GameCore::Definition::CivilizationCitizenName &&);
    // XP2 declaration 0x22897a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222a480
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b7d00
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x29b3710
    const char * GetCitizenName() const;
    // XP2 declaration 0x21efc90
    void SetCitizenName(const char * citizenName);
    const char * GetCivilizationType() const;
    // XP2 declaration 0x21efcb0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2b557c0
    bool IsFemale() const;
    // XP2 declaration 0x222a490
    void SetIsFemale(bool female);
    // XP2 declaration 0x2b557d0
    bool IsModern() const;
    // XP2 declaration 0x222a4a0
    void SetIsModern(bool modern);
    // XP2 declaration 0x231b390
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationCitizenName; }

namespace GameCore::Definition {

class CivilizationCitizenNameCollectionBuilder {
public:
    // XP2 declaration 0x21efcd0
    static GameCore::Definition::CivilizationCitizenName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21efdb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21efdc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::CivilizationCitizenName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CivilizationCitizenName::SetIsFemale(bool female) {
    this->m_Female = female;
}
inline void GameCore::Definition::CivilizationCitizenName::SetIsModern(bool modern) {
    this->m_Modern = modern;
}
inline int32 GameCore::Definition::CivilizationCitizenName::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CivilizationCitizenName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void CivilizationCitizenName::SetCitizenName(const char * citizenName) {
    if (citizenName) {
        m_CitizenName = citizenName;
    } else {
        m_CitizenName.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CivilizationCitizenName::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CivilizationCitizenName::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * CivilizationCitizenName::GetCitizenName() const { return m_CitizenName.c_str(); }
}
namespace GameCore::Definition {
}
