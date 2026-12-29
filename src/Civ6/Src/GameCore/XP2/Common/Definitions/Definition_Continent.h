#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Continent final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ContinentTypeHash;
    ::String::Basic m_ContinentType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
public:
    // XP2 declaration 0x222b430
    Continent() = default;
    // XP2 declaration 0x227a3d0
    // XP2 declaration 0x227a400
    Continent(const GameCore::Definition::Continent &);
    Continent(GameCore::Definition::Continent &&);
    GameCore::Definition::Continent & operator=(const GameCore::Definition::Continent &);
    GameCore::Definition::Continent & operator=(GameCore::Definition::Continent &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b490
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295bd10
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ba790
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22bacc0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b5a0
    const char * GetTypeName() const;
    // XP2 declaration 0x2907580
    const char * GetContinentType() const;
    uint32 GetContinentTypeHash() const;
    // XP2 declaration 0x21f0ef0
    void SetContinentType(const char * continentType);
    // XP2 declaration 0x295bd20
    const char * GetDescription() const;
    // XP2 declaration 0x21f0f30
    void SetDescription(const char * description);
    // XP2 declaration 0x231b570
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Continent; }

namespace GameCore::Definition {

class ContinentCollectionBuilder {
public:
    // XP2 declaration 0x21f0f90
    static GameCore::Definition::Continent * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1060
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Continent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Continent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Continent::GetTypeHash() const {
    return m_ContinentTypeHash;
}

namespace GameCore::Definition {
inline void Continent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Continent::GetTypeName() const {
    return m_ContinentType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Continent::GetContinentType() const { return m_ContinentType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Continent::GetDescription() const { return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr; }
}

// Linux XP2 RVA 0x295bd10
inline uint32 GameCore::Definition::Continent::GetCollectionIndex() const {
    return m_CollectionIndex;
}
