#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class GreatPersonIndividual; }
namespace GameCore::Definition { class GreatWorkObjectType; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class GreatWork final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkObjectTypeHash;
    uint32 m_GreatWorkTypeHash;
    int32 m_Tourism;
    ::String::Basic m_GreatWorkObjectType;
    ::String::Basic m_GreatWorkType;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Audio;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EraType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GreatPersonIndividualType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Image;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Quote;
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollection;
    const GameCore::Definition::Era * m_EraReference;
    const GameCore::Definition::GreatPersonIndividual * m_GreatPersonReference;
    const GameCore::Definition::GreatWorkObjectType * m_GreatWorkObjectReference;
    GameCore::Definition::GreatWork_YieldChangeReferenceCollection m_YieldChanges;
public:
    // XP2 declaration 0x2238860
    GreatWork() = default;
    // XP2 declaration 0x227cdb0
    // XP2 declaration 0x227ce30
    GreatWork(const GameCore::Definition::GreatWork &);
    GreatWork(GameCore::Definition::GreatWork &&);
    GameCore::Definition::GreatWork & operator=(const GameCore::Definition::GreatWork &);
    GameCore::Definition::GreatWork & operator=(GameCore::Definition::GreatWork &&);
    // XP2 declaration 0x2296140
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22389a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x264cd10
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d8840
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d8d70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c770
    const char * GetTypeName() const;
    const char * GetAudio() const;
    // XP2 declaration 0x21fd440
    void SetAudio(const char * audio);
    const char * GetEraType() const;
    // XP2 declaration 0x21fd4a0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2869c90
    const char * GetGreatPersonIndividualType() const;
    // XP2 declaration 0x21fd500
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    // XP2 declaration 0x2869ba0
    const char * GetGreatWorkObjectType() const;
    // XP2 declaration 0x264cd00
    uint32 GetGreatWorkObjectTypeHash() const;
    // XP2 declaration 0x21fd560
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x242fb70
    const char * GetGreatWorkType() const;
    // XP2 declaration 0x297aa30
    uint32 GetGreatWorkTypeHash() const;
    // XP2 declaration 0x21fd5a0
    void SetGreatWorkType(const char * greatWorkType);
    const char * GetImage() const;
    // XP2 declaration 0x21fd5e0
    void SetImage(const char * image);
    // XP2 declaration 0x264ce80
    const char * GetName() const;
    // XP2 declaration 0x21fd640
    void SetName(const char * name);
    const char * GetQuote() const;
    // XP2 declaration 0x21fd660
    void SetQuote(const char * quote);
    // XP2 declaration 0x2059310
    int32 GetTourism() const;
    // XP2 declaration 0x22389b0
    void SetTourism(int32 tourism);
    // XP2 declaration 0x26d7520
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollection() const;
    // XP2 declaration 0x2296460
    void SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection);
    // XP2 declaration 0x2059230
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2296490
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x20591c0
    const GameCore::Definition::GreatPersonIndividual * GetGreatPersonReference() const;
    // XP2 declaration 0x22964c0
    void SetGreatPersonReference(const GameCore::Definition::GreatPersonIndividual * greatPersonReference);
    // XP2 declaration 0x203b8f0
    const GameCore::Definition::GreatWorkObjectType * GetGreatWorkObjectReference() const;
    // XP2 declaration 0x22964f0
    void SetGreatWorkObjectReference(const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference);
    // XP2 declaration 0x20592c0
    const GameCore::Definition::GreatWork_YieldChangeReferenceCollection & GetYieldChanges() const;
    // XP2 declaration 0x22967e0
    void SetYieldChanges(GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x231c740
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWork; }

namespace GameCore::Definition {

class GreatWorkCollectionBuilder {
public:
    // XP2 declaration 0x21fd6c0
    static GameCore::Definition::GreatWork * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fd8f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fd900
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x22d8d70
inline uint32 GreatWork::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}

// Linux XP2 RVA 0x26d7520
inline const BuildingReferenceCollection & GreatWork::GetBuildingCollection() const {
    return m_BuildingCollection;
}

// Linux XP2 RVA 0x203b8f0
inline const GreatWorkObjectType * GreatWork::GetGreatWorkObjectReference() const { return m_GreatWorkObjectReference; }

// Linux XP2 RVA 0x20591c0
inline const GreatPersonIndividual * GreatWork::GetGreatPersonReference() const { return m_GreatPersonReference; }

// Linux XP2 RVA 0x2059230
inline const Era * GreatWork::GetEraReference() const { return m_EraReference; }

// Linux XP2 RVA 0x20592c0
inline const GreatWork_YieldChangeReferenceCollection & GreatWork::GetYieldChanges() const {
    return m_YieldChanges;
}

// Linux XP2 RVA 0x2059310
inline int32 GreatWork::GetTourism() const {
    return m_Tourism;
}

// Linux XP2 RVA 0x264cd00
inline uint32 GreatWork::GetGreatWorkObjectTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}

// Linux XP2 RVA 0x264cd10
inline uint32 GreatWork::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x297aa30
inline uint32 GreatWork::GetGreatWorkTypeHash() const {
    return m_GreatWorkTypeHash;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::GreatWork::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWork::SetTourism(int32 tourism) {
    this->m_Tourism = tourism;
}
inline int32 GameCore::Definition::GreatWork::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatWork::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void GreatWork::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline void GreatWork::SetGreatPersonReference(const GameCore::Definition::GreatPersonIndividual * greatPersonReference) { m_GreatPersonReference = greatPersonReference; }
}
namespace GameCore::Definition {
inline void GreatWork::SetGreatWorkObjectReference(const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference) { m_GreatWorkObjectReference = greatWorkObjectReference; }
}
namespace GameCore::Definition {
inline void GreatWork::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GreatWork::GetTypeName() const { return m_GreatWorkType.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatWork::GetGreatWorkType() const {
    return m_GreatWorkType.c_str();
}
}
namespace GameCore::Definition {
inline const char * GreatWork::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatWork::GetGreatWorkObjectType() const { return m_GreatWorkObjectType.c_str(); }
}
namespace GameCore::Definition {
inline void GreatWork::SetBuildingCollection(BuildingReferenceCollection && buildingCollection) {
    m_BuildingCollection = std::move(buildingCollection);
}
}
namespace GameCore::Definition {
inline void GreatWork::SetYieldChanges(GreatWork_YieldChangeReferenceCollection && yieldChanges) {
    m_YieldChanges = std::move(yieldChanges);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2869c90
inline const char * GreatWork::GetGreatPersonIndividualType() const { return m_GreatPersonIndividualType.IsValid() ? m_GreatPersonIndividualType.Get().c_str() : nullptr; }

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21fd910
void ResolveReferences_GreatWorkBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & greatWork, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21fd920
void ResolveReferences_GreatWorkEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & greatWork, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x21fd930
void ResolveReferences_GreatWorkGreatPersonReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & greatWork, const GameCore::Definition::GreatPersonIndividualCollection & greatPersonIndividualDefinitions);
// XP2 declaration 0x21fd940
void ResolveReferences_GreatWorkGreatWorkObjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & greatWork, const GameCore::Definition::GreatWorkObjectTypeCollection & greatWorkObjectTypeDefinitions);
// XP2 declaration 0x21fd950
void ResolveReferences_GreatWorkYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkCollection & greatWork, const GameCore::Definition::GreatWork_YieldChangeCollection & greatWork_YieldChangeDefinitions);

} // namespace GameCore::Definition
