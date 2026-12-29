#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Trait; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class ExcludedDistrict final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_DistrictType;
    ::String::Basic m_TraitType;
    const GameCore::Definition::Trait * m_TraitReference;
public:
    // XP2 declaration 0x2233120
    ExcludedDistrict() = default;
    // XP2 declaration 0x227bb50
    // XP2 declaration 0x227bb80
    ExcludedDistrict(const GameCore::Definition::ExcludedDistrict &);
    ExcludedDistrict(GameCore::Definition::ExcludedDistrict &&);
    GameCore::Definition::ExcludedDistrict & operator=(const GameCore::Definition::ExcludedDistrict &);
    GameCore::Definition::ExcludedDistrict & operator=(GameCore::Definition::ExcludedDistrict &&);
    // XP2 declaration 0x228e440
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2233180
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c9fe0
    void SetCollectionIndex(uint32 index);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f8400
    void SetDistrictType(const char * districtType);
    const char * GetTraitType() const;
    // XP2 declaration 0x21f8420
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2ae4820
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x2292890
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231bea0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ExcludedDistrict; }

namespace GameCore::Definition {

class ExcludedDistrictCollectionBuilder {
public:
    // XP2 declaration 0x21f8440
    static GameCore::Definition::ExcludedDistrict * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f84e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f84f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ExcludedDistrict::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::ExcludedDistrict::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::ExcludedDistrict::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void ExcludedDistrict::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ExcludedDistrict::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ExcludedDistrict::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }
}
namespace GameCore::Definition {
inline void ExcludedDistrict::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Trait * ExcludedDistrict::GetTraitReference() const { return m_TraitReference; }
}
namespace GameCore::Definition {
}
