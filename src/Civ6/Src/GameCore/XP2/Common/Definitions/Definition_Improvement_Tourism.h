#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Improvement_Tourism final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ImprovementTypeHash;
    uint32 m_TourismSourceHash;
    int32 m_ScalingFactor;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_TourismSource;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
public:
    // XP2 declaration 0x223c0c0
    Improvement_Tourism() = default;
    // XP2 declaration 0x227d770
    // XP2 declaration 0x227d7b0
    Improvement_Tourism(const GameCore::Definition::Improvement_Tourism &);
    Improvement_Tourism(GameCore::Definition::Improvement_Tourism &&);
    GameCore::Definition::Improvement_Tourism & operator=(const GameCore::Definition::Improvement_Tourism &);
    GameCore::Definition::Improvement_Tourism & operator=(GameCore::Definition::Improvement_Tourism &&);
    // XP2 declaration 0x2288860
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223c150
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22df1e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22df710
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cb20
    const char * GetTypeName() const;
    const char * GetImprovementType() const;
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2200270
    void SetImprovementType(const char * improvementType);
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x22002b0
    void SetPrereqCivic(const char * prereqCivic);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2200310
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x21d5e70
    int32 GetScalingFactor() const;
    // XP2 declaration 0x223c160
    void SetScalingFactor(int32 scalingFactor);
    const char * GetTourismSource() const;
    // XP2 declaration 0x21d5e60
    uint32 GetTourismSourceHash() const;
    // XP2 declaration 0x2200370
    void SetTourismSource(const char * tourismSource);
    // XP2 declaration 0x21d6290
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298bd0
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x28831d0
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2298c00
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x28831e0
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2298c30
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x231caf0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_Tourism; }

namespace GameCore::Definition {

class Improvement_TourismCollectionBuilder {
public:
    // XP2 declaration 0x22003b0
    static GameCore::Definition::Improvement_Tourism * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22004f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200500
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
