#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class CommemorationType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CommemorationTypeHash;
    ::String::Basic m_CommemorationType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MaximumGameEra;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MinimumGameEra;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CategoryDescription;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_DarkAgeBonusDescription;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GoldenAgeBonusDescription;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_NormalAgeBonusDescription;
    GameCore::Definition::CommemorationModifiersReferenceCollection m_CommemorationCollection;
    GameCore::Definition::ComplimentModifiersReferenceCollection m_ComplimentCollection;
    const GameCore::Definition::Era * m_MaximumGameEraReference;
    const GameCore::Definition::Era * m_MinimumGameEraReference;
public:
    // XP2 declaration 0x222a990
    CommemorationType() = default;
    // XP2 declaration 0x227a220
    // XP2 declaration 0x227a2a0
    CommemorationType(const GameCore::Definition::CommemorationType &);
    CommemorationType(GameCore::Definition::CommemorationType &&);
    GameCore::Definition::CommemorationType & operator=(const GameCore::Definition::CommemorationType &);
    GameCore::Definition::CommemorationType & operator=(GameCore::Definition::CommemorationType &&);
    // XP2 declaration 0x2112860
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222aaa0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2112850
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b9970
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b9e90
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b500
    const char * GetTypeName() const;
    const char * GetCategoryDescription() const;
    // XP2 declaration 0x21f0590
    void SetCategoryDescription(const char * categoryDescription);
    // XP2 declaration 0x2104300
    const char * GetCommemorationType() const;
    uint32 GetCommemorationTypeHash() const;
    // XP2 declaration 0x21f05f0
    void SetCommemorationType(const char * commemorationType);
    const char * GetDarkAgeBonusDescription() const;
    // XP2 declaration 0x21f0630
    void SetDarkAgeBonusDescription(const char * darkAgeBonusDescription);
    const char * GetGoldenAgeBonusDescription() const;
    // XP2 declaration 0x21f0690
    void SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription);
    const char * GetMaximumGameEra() const;
    // XP2 declaration 0x21f06f0
    void SetMaximumGameEra(const char * maximumGameEra);
    const char * GetMinimumGameEra() const;
    // XP2 declaration 0x21f0750
    void SetMinimumGameEra(const char * minimumGameEra);
    const char * GetNormalAgeBonusDescription() const;
    // XP2 declaration 0x21f07b0
    void SetNormalAgeBonusDescription(const char * normalAgeBonusDescription);
    const GameCore::Definition::CommemorationModifiersReferenceCollection & GetCommemorationCollection() const;
    // XP2 declaration 0x228b660
    void SetCommemorationCollection(GameCore::Definition::CommemorationModifiersReferenceCollection && commemorationCollection);
    const GameCore::Definition::ComplimentModifiersReferenceCollection & GetComplimentCollection() const;
    // XP2 declaration 0x228b9e0
    void SetComplimentCollection(GameCore::Definition::ComplimentModifiersReferenceCollection && complimentCollection);
    // XP2 declaration 0x299de90
    const GameCore::Definition::Era * GetMaximumGameEraReference() const;
    // XP2 declaration 0x228baa0
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x299de80
    const GameCore::Definition::Era * GetMinimumGameEraReference() const;
    // XP2 declaration 0x228bad0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x231b4d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CommemorationType; }

namespace GameCore::Definition {

class CommemorationTypeCollectionBuilder {
public:
    // XP2 declaration 0x21f0810
    static GameCore::Definition::CommemorationType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0a30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0a40
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2112850
inline uint32 CommemorationType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x299de80
inline const GameCore::Definition::Era * CommemorationType::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

// Linux XP2 RVA 0x299de90
inline const GameCore::Definition::Era * CommemorationType::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::CommemorationType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CommemorationType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CommemorationType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::CommemorationType::GetTypeHash() const {
    return m_CommemorationTypeHash;
}
namespace GameCore::Definition {
inline const char * CommemorationType::GetCommemorationType() const { return m_CommemorationType.c_str(); }
}

namespace GameCore::Definition {
inline void CommemorationType::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }
}
namespace GameCore::Definition {
inline void CommemorationType::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }
}
namespace GameCore::Definition {
inline void CommemorationType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * CommemorationType::GetTypeName() const {
    return m_CommemorationType.c_str();
}
}
namespace GameCore::Definition {
inline void CommemorationType::SetCommemorationCollection(CommemorationModifiersReferenceCollection && commemorationCollection) {
    m_CommemorationCollection = std::move(commemorationCollection);
}
}
namespace GameCore::Definition {
inline void CommemorationType::SetComplimentCollection(ComplimentModifiersReferenceCollection && complimentCollection) {
    m_ComplimentCollection = std::move(complimentCollection);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f0a50
void ResolveReferences_CommemorationTypeCommemorationCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & commemorationType, const GameCore::Definition::CommemorationModifiersCollection & commemorationModifiersDefinitions);
// XP2 declaration 0x21f0a60
void ResolveReferences_CommemorationTypeComplimentCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & commemorationType, const GameCore::Definition::ComplimentModifiersCollection & complimentModifiersDefinitions);
// XP2 declaration 0x21f0a70
void ResolveReferences_CommemorationTypeMaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & commemorationType, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x21f0a80
void ResolveReferences_CommemorationTypeMinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CommemorationTypeCollection & commemorationType, const GameCore::Definition::EraCollection & eraDefinitions);

} // namespace GameCore::Definition
