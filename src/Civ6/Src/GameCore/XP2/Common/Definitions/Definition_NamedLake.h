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

class NamedLake final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedLakeTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedLakeType;
    GameCore::Definition::CivilizationReferenceCollection m_LakeCivilizations;
public:
    // XP2 declaration 0x223fcf0
    NamedLake() = default;
    // XP2 declaration 0x227e2d0
    // XP2 declaration 0x227e310
    NamedLake(const GameCore::Definition::NamedLake &);
    NamedLake(GameCore::Definition::NamedLake &&);
    GameCore::Definition::NamedLake & operator=(const GameCore::Definition::NamedLake &);
    GameCore::Definition::NamedLake & operator=(GameCore::Definition::NamedLake &&);
    // XP2 declaration 0x229a030
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223fd60
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2df2cf0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e9980
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e9eb0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d170
    const char * GetTypeName() const;
    // XP2 declaration 0x2df2900
    const char * GetName() const;
    // XP2 declaration 0x2203990
    void SetName(const char * name);
    const char * GetNamedLakeType() const;
    uint32 GetNamedLakeTypeHash() const;
    // XP2 declaration 0x22039b0
    void SetNamedLakeType(const char * namedLakeType);
    // XP2 declaration 0x2df2d70
    const GameCore::Definition::CivilizationReferenceCollection & GetLakeCivilizations() const;
    // XP2 declaration 0x229a050
    void SetLakeCivilizations(GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations);
    // XP2 declaration 0x231d140
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedLake; }

namespace GameCore::Definition {

class NamedLakeCollectionBuilder {
public:
    // XP2 declaration 0x22039f0
    static GameCore::Definition::NamedLake * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203ab0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedLake::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedLake::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedLake::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedLake::GetTypeHash() const {
    return m_NamedLakeTypeHash;
}
namespace GameCore::Definition {
inline void NamedLake::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedLake::SetNamedLakeType(const char * namedLakeType) {
    if (namedLakeType) {
        m_NamedLakeType = namedLakeType;
        m_NamedLakeTypeHash = GameCore::Utilities::MakeHash(namedLakeType);
    } else {
        m_NamedLakeType.Empty();
        m_NamedLakeTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedLake::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedLake::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void NamedLake::SetLakeCivilizations(CivilizationReferenceCollection && lakeCivilizations) {
    m_LakeCivilizations = std::move(lakeCivilizations);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2cf0
inline uint32 NamedLake::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2df2d70
inline const CivilizationReferenceCollection & NamedLake::GetLakeCivilizations() const {
    return m_LakeCivilizations;
}

} // namespace GameCore::Definition
