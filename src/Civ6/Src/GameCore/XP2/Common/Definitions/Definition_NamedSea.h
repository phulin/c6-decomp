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

class NamedSea final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedSeaTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedSeaType;
    GameCore::Definition::CivilizationReferenceCollection m_SeaCivilizations;
public:
    // XP2 declaration 0x2240970
    NamedSea() = default;
    // XP2 declaration 0x227e590
    // XP2 declaration 0x227e5d0
    NamedSea(const GameCore::Definition::NamedSea &);
    NamedSea(GameCore::Definition::NamedSea &&);
    GameCore::Definition::NamedSea & operator=(const GameCore::Definition::NamedSea &);
    GameCore::Definition::NamedSea & operator=(GameCore::Definition::NamedSea &&);
    // XP2 declaration 0x229a470
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22409e0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2df2f70
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ec640
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ecb70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d2b0
    const char * GetTypeName() const;
    // XP2 declaration 0x2df29a0
    const char * GetName() const;
    // XP2 declaration 0x22042d0
    void SetName(const char * name);
    const char * GetNamedSeaType() const;
    uint32 GetNamedSeaTypeHash() const;
    // XP2 declaration 0x22042f0
    void SetNamedSeaType(const char * namedSeaType);
    // XP2 declaration 0x2df2ff0
    const GameCore::Definition::CivilizationReferenceCollection & GetSeaCivilizations() const;
    // XP2 declaration 0x229a490
    void SetSeaCivilizations(GameCore::Definition::CivilizationReferenceCollection && seaCivilizations);
    // XP2 declaration 0x231d280
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedSea; }

namespace GameCore::Definition {

class NamedSeaCollectionBuilder {
public:
    // XP2 declaration 0x2204330
    static GameCore::Definition::NamedSea * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22043e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22043f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::NamedSea::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedSea::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedSea::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedSea::GetTypeHash() const {
    return m_NamedSeaTypeHash;
}
namespace GameCore::Definition {
inline void NamedSea::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void NamedSea::SetNamedSeaType(const char * namedSeaType) {
    if (namedSeaType) {
        m_NamedSeaType = namedSeaType;
        m_NamedSeaTypeHash = GameCore::Utilities::MakeHash(namedSeaType);
    } else {
        m_NamedSeaType.Empty();
        m_NamedSeaTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void NamedSea::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedSea::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void NamedSea::SetSeaCivilizations(CivilizationReferenceCollection && seaCivilizations) {
    m_SeaCivilizations = std::move(seaCivilizations);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2df2f70
inline uint32 NamedSea::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2df2ff0
inline const CivilizationReferenceCollection & NamedSea::GetSeaCivilizations() const {
    return m_SeaCivilizations;
}

} // namespace GameCore::Definition
