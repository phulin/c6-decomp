#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class ExcludedGreatPersonClass final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_GreatPersonClassType;
    ::String::Basic m_TraitType;
    const GameCore::Definition::Trait * m_TraitReference;
public:
    // XP2 declaration 0x2233290
    ExcludedGreatPersonClass() = default;
    // XP2 declaration 0x227bba0
    // XP2 declaration 0x227bbd0
    ExcludedGreatPersonClass(const GameCore::Definition::ExcludedGreatPersonClass &);
    ExcludedGreatPersonClass(GameCore::Definition::ExcludedGreatPersonClass &&);
    GameCore::Definition::ExcludedGreatPersonClass & operator=(const GameCore::Definition::ExcludedGreatPersonClass &);
    GameCore::Definition::ExcludedGreatPersonClass & operator=(GameCore::Definition::ExcludedGreatPersonClass &&);
    // XP2 declaration 0x22928d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22332f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ca2e0
    void SetCollectionIndex(uint32 index);
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21f8510
    void SetGreatPersonClassType(const char * greatPersonClassType);
    const char * GetTraitType() const;
    // XP2 declaration 0x21f8530
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x29d3cf0
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x22928f0
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231beb0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ExcludedGreatPersonClass; }

namespace GameCore::Definition {

class ExcludedGreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x21f8550
    static GameCore::Definition::ExcludedGreatPersonClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f85f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8600
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ExcludedGreatPersonClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::ExcludedGreatPersonClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::ExcludedGreatPersonClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void ExcludedGreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ExcludedGreatPersonClass::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ExcludedGreatPersonClass::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }
}
namespace GameCore::Definition {
inline void ExcludedGreatPersonClass::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Trait * ExcludedGreatPersonClass::GetTraitReference() const { return m_TraitReference; }
}
namespace GameCore::Definition {
}
