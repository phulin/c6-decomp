#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Improvement; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Improvement_InvalidAdjacentFeature final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_FeatureType;
    ::String::Basic m_ImprovementType;
    const GameCore::Definition::Feature * m_FeatureReference;
    const GameCore::Definition::Improvement * m_ImprovementReference;
public:
    // XP2 declaration 0x223bde0
    Improvement_InvalidAdjacentFeature() = default;
    // XP2 declaration 0x227d6d0
    // XP2 declaration 0x227d700
    Improvement_InvalidAdjacentFeature(const GameCore::Definition::Improvement_InvalidAdjacentFeature &);
    Improvement_InvalidAdjacentFeature(GameCore::Definition::Improvement_InvalidAdjacentFeature &&);
    GameCore::Definition::Improvement_InvalidAdjacentFeature & operator=(const GameCore::Definition::Improvement_InvalidAdjacentFeature &);
    GameCore::Definition::Improvement_InvalidAdjacentFeature & operator=(GameCore::Definition::Improvement_InvalidAdjacentFeature &&);
    // XP2 declaration 0x2297430
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223be40
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22de690
    void SetCollectionIndex(uint32 index);
    const char * GetFeatureType() const;
    // XP2 declaration 0x2200030
    void SetFeatureType(const char * featureType);
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200050
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2a3e4a0
    const GameCore::Definition::Feature * GetFeatureReference() const;
    // XP2 declaration 0x2298b50
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298b80
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x231ca80
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_InvalidAdjacentFeature; }

namespace GameCore::Definition {

class Improvement_InvalidAdjacentFeatureCollectionBuilder {
public:
    // XP2 declaration 0x2200070
    static GameCore::Definition::Improvement_InvalidAdjacentFeature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200110
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200120
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
