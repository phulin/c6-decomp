#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Happiness final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_HappinessTypeHash;
    int32 m_RebellionPoints;
    GameCore::Optional<int> m_MaximumAmenityScore;
    GameCore::Optional<int> m_MinimumAmenityScore;
    GameCore::Optional<float> m_GrowthModifier;
    GameCore::Optional<float> m_NonFoodYieldModifier;
    ::String::Basic m_HappinessType;
    ::String::Basic m_Name;
public:
    // XP2 declaration 0x22397c0
    Happiness() = default;
    // XP2 declaration 0x227d0f0
    // XP2 declaration 0x227d120
    Happiness(const GameCore::Definition::Happiness &);
    Happiness(GameCore::Definition::Happiness &&);
    GameCore::Definition::Happiness & operator=(const GameCore::Definition::Happiness &);
    GameCore::Definition::Happiness & operator=(GameCore::Definition::Happiness &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239840
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2473d90
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dba10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22dbf40
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c970
    const char * GetTypeName() const;
    // XP2 declaration 0x2be58b0
    GameCore::Optional<float> GetGrowthModifier() const;
    // XP2 declaration 0x2239850
    void SetGrowthModifier(const GameCore::Optional<float> & growthModifier);
    // XP2 declaration 0x2907630
    const char * GetHappinessType() const;
    uint32 GetHappinessTypeHash() const;
    // XP2 declaration 0x21fe3b0
    void SetHappinessType(const char * happinessType);
    // XP2 declaration 0x284bf80
    GameCore::Optional<int> GetMaximumAmenityScore() const;
    // XP2 declaration 0x2239880
    void SetMaximumAmenityScore(const GameCore::Optional<int> & maximumAmenityScore);
    // XP2 declaration 0x2be5890
    GameCore::Optional<int> GetMinimumAmenityScore() const;
    // XP2 declaration 0x2239890
    void SetMinimumAmenityScore(const GameCore::Optional<int> & minimumAmenityScore);
    // XP2 declaration 0x295d400
    const char * GetName() const;
    // XP2 declaration 0x21fe3f0
    void SetName(const char * name);
    // XP2 declaration 0x242d330
    GameCore::Optional<float> GetNonFoodYieldModifier() const;
    // XP2 declaration 0x22398a0
    void SetNonFoodYieldModifier(const GameCore::Optional<float> & nonFoodYieldModifier);
    int32 GetRebellionPoints() const;
    // XP2 declaration 0x22398b0
    void SetRebellionPoints(int32 rebellionPoints);
    // XP2 declaration 0x231c940
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Happiness; }

namespace GameCore::Definition {

class HappinessCollectionBuilder {
public:
    // XP2 declaration 0x21fe410
    static GameCore::Definition::Happiness * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe660
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe670
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Happiness::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Happiness::SetRebellionPoints(int32 rebellionPoints) {
    this->m_RebellionPoints = rebellionPoints;
}
inline void GameCore::Definition::Happiness::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Happiness::GetTypeHash() const {
    return m_HappinessTypeHash;
}
inline uint32 GameCore::Definition::Happiness::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {
inline void Happiness::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Happiness::GetTypeName() const { return m_HappinessType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Happiness::GetHappinessType() const {
    return m_HappinessType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Happiness::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline GameCore::Optional<float> Happiness::GetGrowthModifier() const {
    return m_GrowthModifier;
}
}
namespace GameCore::Definition {
inline void Happiness::SetGrowthModifier(const GameCore::Optional<float> & growthModifier) {
    m_GrowthModifier = growthModifier;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Happiness::GetMaximumAmenityScore() const {
    return m_MaximumAmenityScore;
}
}
namespace GameCore::Definition {
inline void Happiness::SetMaximumAmenityScore(const GameCore::Optional<int> & maximumAmenityScore) {
    m_MaximumAmenityScore = maximumAmenityScore;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Happiness::GetMinimumAmenityScore() const {
    return m_MinimumAmenityScore;
}
}
namespace GameCore::Definition {
inline void Happiness::SetMinimumAmenityScore(const GameCore::Optional<int> & minimumAmenityScore) {
    m_MinimumAmenityScore = minimumAmenityScore;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<float> Happiness::GetNonFoodYieldModifier() const {
    return m_NonFoodYieldModifier;
}
}
namespace GameCore::Definition {
inline void Happiness::SetNonFoodYieldModifier(const GameCore::Optional<float> & nonFoodYieldModifier) {
    m_NonFoodYieldModifier = nonFoodYieldModifier;
}
}
