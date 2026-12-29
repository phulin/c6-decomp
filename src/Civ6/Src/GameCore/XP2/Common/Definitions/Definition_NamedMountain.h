#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class NamedMountain final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedMountainTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedMountainType;
    GameCore::Definition::CivilizationReferenceCollection m_MountainCivilizations;
public:
    // XP2 declaration 0x2240010
    NamedMountain() = default;
    // XP2 declaration 0x227e380
    // XP2 declaration 0x227e3c0
    NamedMountain(const GameCore::Definition::NamedMountain &);
    NamedMountain(GameCore::Definition::NamedMountain &&);
    GameCore::Definition::NamedMountain & operator=(const GameCore::Definition::NamedMountain &);
    GameCore::Definition::NamedMountain & operator=(GameCore::Definition::NamedMountain &&);
    // XP2 declaration 0x229a140
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240080
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295db10
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ea4b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ea9e0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d1c0
    const char * GetTypeName() const;
    // XP2 declaration 0x295dc80
    const char * GetName() const;
    // XP2 declaration 0x2203be0
    void SetName(const char * name);
    const char * GetNamedMountainType() const;
    uint32 GetNamedMountainTypeHash() const;
    // XP2 declaration 0x2203c00
    void SetNamedMountainType(const char * namedMountainType);
    // XP2 declaration 0x2df2c30
    const GameCore::Definition::CivilizationReferenceCollection & GetMountainCivilizations() const;
    // XP2 declaration 0x229a160
    void SetMountainCivilizations(GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations);
    // XP2 declaration 0x231d190
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedMountain; }

namespace GameCore::Definition {

class NamedMountainCollectionBuilder {
public:
    // XP2 declaration 0x2203c40
    static GameCore::Definition::NamedMountain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203cf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203d00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedMountain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedMountain::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedMountain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedMountain::GetTypeHash() const {
    return m_NamedMountainTypeHash;
}
namespace GameCore::Definition {
inline void NamedMountain::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedMountain::SetNamedMountainType(const char * namedMountainType) {
    if (namedMountainType) {
        m_NamedMountainType = namedMountainType;
        m_NamedMountainTypeHash = GameCore::Utilities::MakeHash(namedMountainType);
    } else {
        m_NamedMountainType.Empty();
        m_NamedMountainTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedMountain::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedMountain::GetTypeName() const {
    return m_NamedMountainType.c_str();
}
}
namespace GameCore::Definition {
inline const char * NamedMountain::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void NamedMountain::SetMountainCivilizations(CivilizationReferenceCollection && mountainCivilizations) {
    m_MountainCivilizations = std::move(mountainCivilizations);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x295db10
inline uint32 NamedMountain::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2df2c30
inline const CivilizationReferenceCollection & NamedMountain::GetMountainCivilizations() const {
    return m_MountainCivilizations;
}

} // namespace GameCore::Definition
