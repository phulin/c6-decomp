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

class NamedOcean final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedOceanTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedOceanType;
    GameCore::Definition::CivilizationReferenceCollection m_OceanCivilizations;
public:
    // XP2 declaration 0x2240330
    NamedOcean() = default;
    // XP2 declaration 0x227e430
    // XP2 declaration 0x227e470
    NamedOcean(const GameCore::Definition::NamedOcean &);
    NamedOcean(GameCore::Definition::NamedOcean &&);
    GameCore::Definition::NamedOcean & operator=(const GameCore::Definition::NamedOcean &);
    GameCore::Definition::NamedOcean & operator=(GameCore::Definition::NamedOcean &&);
    // XP2 declaration 0x229a250
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22403a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2df2e30
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eafe0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22eb510
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d210
    const char * GetTypeName() const;
    // XP2 declaration 0x2df2a30
    const char * GetName() const;
    // XP2 declaration 0x2203e30
    void SetName(const char * name);
    const char * GetNamedOceanType() const;
    uint32 GetNamedOceanTypeHash() const;
    // XP2 declaration 0x2203e50
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x2df2eb0
    const GameCore::Definition::CivilizationReferenceCollection & GetOceanCivilizations() const;
    // XP2 declaration 0x229a270
    void SetOceanCivilizations(GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
    // XP2 declaration 0x231d1e0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedOcean; }

namespace GameCore::Definition {

class NamedOceanCollectionBuilder {
public:
    // XP2 declaration 0x2203e90
    static GameCore::Definition::NamedOcean * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203f40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203f50
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedOcean::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedOcean::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedOcean::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedOcean::GetTypeHash() const {
    return m_NamedOceanTypeHash;
}
namespace GameCore::Definition {
inline void NamedOcean::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedOcean::SetNamedOceanType(const char * namedOceanType) {
    if (namedOceanType) {
        m_NamedOceanType = namedOceanType;
        m_NamedOceanTypeHash = GameCore::Utilities::MakeHash(namedOceanType);
    } else {
        m_NamedOceanType.Empty();
        m_NamedOceanTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedOcean::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedOcean::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void NamedOcean::SetOceanCivilizations(CivilizationReferenceCollection && oceanCivilizations) {
    m_OceanCivilizations = std::move(oceanCivilizations);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2e30
inline uint32 NamedOcean::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2df2eb0
inline const CivilizationReferenceCollection & NamedOcean::GetOceanCivilizations() const {
    return m_OceanCivilizations;
}

} // namespace GameCore::Definition
