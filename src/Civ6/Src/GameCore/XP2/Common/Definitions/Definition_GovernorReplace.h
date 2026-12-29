#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Governor; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class GovernorReplace final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ReplacesGovernorType;
    ::String::Basic m_UniqueGovernorType;
    const GameCore::Definition::Governor * m_BaseGovernorReference;
    const GameCore::Definition::Governor * m_ReplacementGovernorReference;
public:
    // XP2 declaration 0x22373d0
    GovernorReplace() = default;
    // XP2 declaration 0x227cae0
    // XP2 declaration 0x227cb10
    GovernorReplace(const GameCore::Definition::GovernorReplace &);
    GovernorReplace(GameCore::Definition::GovernorReplace &&);
    GameCore::Definition::GovernorReplace & operator=(const GameCore::Definition::GovernorReplace &);
    GameCore::Definition::GovernorReplace & operator=(GameCore::Definition::GovernorReplace &&);
    // XP2 declaration 0x2295ae0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2237430
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2b0d5c0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d74f0
    void SetCollectionIndex(uint32 index);
    const char * GetReplacesGovernorType() const;
    // XP2 declaration 0x21fbfe0
    void SetReplacesGovernorType(const char * replacesGovernorType);
    const char * GetUniqueGovernorType() const;
    // XP2 declaration 0x21fc000
    void SetUniqueGovernorType(const char * uniqueGovernorType);
    // XP2 declaration 0x2b0d5b0
    const GameCore::Definition::Governor * GetBaseGovernorReference() const;
    // XP2 declaration 0x2295b00
    void SetBaseGovernorReference(const GameCore::Definition::Governor * baseGovernorReference);
    const GameCore::Definition::Governor * GetReplacementGovernorReference() const;
    // XP2 declaration 0x2295b30
    void SetReplacementGovernorReference(const GameCore::Definition::Governor * replacementGovernorReference);
    // XP2 declaration 0x231c6c0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorReplace; }

namespace GameCore::Definition {

class GovernorReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21fc020
    static GameCore::Definition::GovernorReplace * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fc0c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fc0d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::GovernorReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::GovernorReplace::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GovernorReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GovernorReplace::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {
inline void GovernorReplace::SetBaseGovernorReference(const GameCore::Definition::Governor * baseGovernorReference) { m_BaseGovernorReference = baseGovernorReference; }
}
namespace GameCore::Definition {
inline void GovernorReplace::SetReplacementGovernorReference(const GameCore::Definition::Governor * replacementGovernorReference) { m_ReplacementGovernorReference = replacementGovernorReference; }
}
namespace GameCore::Definition {
inline void GovernorReplace::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Governor * GovernorReplace::GetBaseGovernorReference() const { return m_BaseGovernorReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21fc0e0
void ResolveReferences_GovernorReplaceBaseGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorReplaceCollection & governorReplace, const GameCore::Definition::GovernorCollection & governorDefinitions);
// XP2 declaration 0x21fc0f0
void ResolveReferences_GovernorReplaceReplacementGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorReplaceCollection & governorReplace, const GameCore::Definition::GovernorCollection & governorDefinitions);

} // namespace GameCore::Definition
