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

class NamedDesert final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedDesertTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedDesertType;
    GameCore::Definition::CivilizationReferenceCollection m_DesertCivilizations;
public:
    // XP2 declaration 0x223f9d0
    NamedDesert() = default;
    // XP2 declaration 0x227e220
    // XP2 declaration 0x227e260
    NamedDesert(const GameCore::Definition::NamedDesert &);
    NamedDesert(GameCore::Definition::NamedDesert &&);
    GameCore::Definition::NamedDesert & operator=(const GameCore::Definition::NamedDesert &);
    GameCore::Definition::NamedDesert & operator=(GameCore::Definition::NamedDesert &&);
    // XP2 declaration 0x2299f20
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223fa40
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295d8f0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e8e50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e9380
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d120
    const char * GetTypeName() const;
    // XP2 declaration 0x295da60
    const char * GetName() const;
    // XP2 declaration 0x2203740
    void SetName(const char * name);
    const char * GetNamedDesertType() const;
    uint32 GetNamedDesertTypeHash() const;
    // XP2 declaration 0x2203760
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x2df2b00
    const GameCore::Definition::CivilizationReferenceCollection & GetDesertCivilizations() const;
    // XP2 declaration 0x2299f40
    void SetDesertCivilizations(GameCore::Definition::CivilizationReferenceCollection && desertCivilizations);
    // XP2 declaration 0x231d0f0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedDesert; }

namespace GameCore::Definition {

class NamedDesertCollectionBuilder {
public:
    // XP2 declaration 0x22037a0
    static GameCore::Definition::NamedDesert * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203850
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203860
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedDesert::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedDesert::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedDesert::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedDesert::GetTypeHash() const {
    return m_NamedDesertTypeHash;
}
namespace GameCore::Definition {
inline void NamedDesert::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedDesert::SetNamedDesertType(const char * namedDesertType) {
    if (namedDesertType) {
        m_NamedDesertType = namedDesertType;
        m_NamedDesertTypeHash = GameCore::Utilities::MakeHash(namedDesertType);
    } else {
        m_NamedDesertType.Empty();
        m_NamedDesertTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedDesert::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedDesert::GetTypeName() const {
    return m_NamedDesertType.c_str();
}
}
namespace GameCore::Definition {
inline const char * NamedDesert::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void NamedDesert::SetDesertCivilizations(CivilizationReferenceCollection && desertCivilizations) {
    m_DesertCivilizations = std::move(desertCivilizations);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x295d8f0
inline uint32 NamedDesert::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2df2b00
inline const CivilizationReferenceCollection & NamedDesert::GetDesertCivilizations() const {
    return m_DesertCivilizations;
}

} // namespace GameCore::Definition
