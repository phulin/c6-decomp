#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Improvement_ValidFeature final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_FeatureType;
    ::String::Basic m_ImprovementType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    const GameCore::Definition::Feature * m_FeatureReference;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
public:
    // XP2 declaration 0x223cae0
    Improvement_ValidFeature() = default;
    // XP2 declaration 0x227d8c0
    // XP2 declaration 0x227d900
    Improvement_ValidFeature(const GameCore::Definition::Improvement_ValidFeature &);
    Improvement_ValidFeature(GameCore::Definition::Improvement_ValidFeature &&);
    GameCore::Definition::Improvement_ValidFeature & operator=(const GameCore::Definition::Improvement_ValidFeature &);
    GameCore::Definition::Improvement_ValidFeature & operator=(GameCore::Definition::Improvement_ValidFeature &&);
    // XP2 declaration 0x2298dc0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223cb70
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2a3e4f0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e02f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a3e500
    const char * GetFeatureType() const;
    // XP2 declaration 0x22008d0
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2a3e510
    const char * GetImprovementType() const;
    // XP2 declaration 0x22008f0
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2a3e540
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x2200910
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2a3e570
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2200970
    void SetPrereqTech(const char * prereqTech);
    const GameCore::Definition::Feature * GetFeatureReference() const;
    // XP2 declaration 0x2298de0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x2a3e520
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2298e10
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2a3e530
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2298e40
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x231cb60
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidFeature; }

namespace GameCore::Definition {

class Improvement_ValidFeatureCollectionBuilder {
public:
    // XP2 declaration 0x22009d0
    static GameCore::Definition::Improvement_ValidFeature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200af0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200b00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
