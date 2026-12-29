#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class CivilizationTrait final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivilizationTypeHash;
    uint32 m_TraitTypeHash;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_TraitType;
public:
    // XP2 declaration 0x222a7f0
    CivilizationTrait() = default;
    // XP2 declaration 0x227a0f0
    // XP2 declaration 0x227a120
    CivilizationTrait(const GameCore::Definition::CivilizationTrait &);
    CivilizationTrait(GameCore::Definition::CivilizationTrait &&);
    GameCore::Definition::CivilizationTrait & operator=(const GameCore::Definition::CivilizationTrait &);
    GameCore::Definition::CivilizationTrait & operator=(GameCore::Definition::CivilizationTrait &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222a850
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b8b20
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x263d600
    const char * GetCivilizationType() const;
    // XP2 declaration 0x263d6a0
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x21f0130
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x263d5b0
    const char * GetTraitType() const;
    // XP2 declaration 0x263d680
    uint32 GetTraitTypeHash() const;
    // XP2 declaration 0x21f0170
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231b430
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CivilizationTrait; }

namespace GameCore::Definition {

class CivilizationTraitCollectionBuilder {
public:
    // XP2 declaration 0x21f01b0
    static GameCore::Definition::CivilizationTrait * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0250
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0260
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::CivilizationTrait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CivilizationTrait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::CivilizationTrait::GetTraitTypeHash() const {
    return m_TraitTypeHash;
}
inline uint32 GameCore::Definition::CivilizationTrait::GetCivilizationTypeHash() const {
    return m_CivilizationTypeHash;
}

namespace GameCore::Definition {
inline void CivilizationTrait::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * CivilizationTrait::GetTraitType() const {
    return m_TraitType.c_str();
}
}
namespace GameCore::Definition {
inline const char * CivilizationTrait::GetCivilizationType() const {
    return m_CivilizationType.c_str();
}
}
