#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Project_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ProjectTypeHash;
    float m_IdentityPerCitizenChange;
    ::String::Basic m_ProjectType;
    bool m_UnlocksFromEffect : 1;
public:
    // XP2 declaration 0x2243810
    Project_XP1() = default;
    // XP2 declaration 0x227ee00
    // XP2 declaration 0x227ee30
    Project_XP1(const GameCore::Definition::Project_XP1 &);
    Project_XP1(GameCore::Definition::Project_XP1 &&);
    GameCore::Definition::Project_XP1 & operator=(const GameCore::Definition::Project_XP1 &);
    GameCore::Definition::Project_XP1 & operator=(GameCore::Definition::Project_XP1 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2243850
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f2a90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d72d0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d670
    const char * GetTypeName() const;
    // XP2 declaration 0x21d6180
    float GetIdentityPerCitizenChange() const;
    // XP2 declaration 0x2243860
    void SetIdentityPerCitizenChange(float identityPerCitizenChange);
    const char * GetProjectType() const;
    uint32 GetProjectTypeHash() const;
    // XP2 declaration 0x2206f00
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x285fd30
    bool IsUnlocksFromEffect() const;
    // XP2 declaration 0x2243870
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    // XP2 declaration 0x231d640
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_XP1; }

namespace GameCore::Definition {

class Project_XP1CollectionBuilder {
public:
    // XP2 declaration 0x2206f40
    static GameCore::Definition::Project_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207000
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207010
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline float GameCore::Definition::Project_XP1::GetIdentityPerCitizenChange() const {
    return m_IdentityPerCitizenChange;
}
inline uint32 GameCore::Definition::Project_XP1::GetTypeHash() const {
    return m_ProjectTypeHash;
}
inline void GameCore::Definition::Project_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_XP1::SetIdentityPerCitizenChange(float identityPerCitizenChange) {
    this->m_IdentityPerCitizenChange = identityPerCitizenChange;
}
inline void GameCore::Definition::Project_XP1::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}
inline void GameCore::Definition::Project_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::Project_XP1::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}

namespace GameCore::Definition {
inline void Project_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d670
inline const char * Project_XP1::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition
