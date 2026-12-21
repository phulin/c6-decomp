#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Happiness.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2239840
void GameCore::Definition::Happiness::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22398b0
void GameCore::Definition::Happiness::SetRebellionPoints(int32 rebellionPoints) {
    this->m_RebellionPoints = rebellionPoints;
}

// Linux XP2 RVA 0x22dba10
void GameCore::Definition::Happiness::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22dbf40
uint32 GameCore::Definition::Happiness::GetTypeHash() const {
    return m_HappinessTypeHash;
}

// Linux XP2 RVA 0x2473d90
uint32 GameCore::Definition::Happiness::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe3b0
void Happiness::SetHappinessType(const char * happinessType) {
    if (happinessType) {
        m_HappinessType = happinessType;
        m_HappinessTypeHash = GameCore::Utilities::MakeHash(happinessType);
    } else {
        m_HappinessType.Empty();
        m_HappinessTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe3f0
void Happiness::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231c940
void Happiness::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c970
const char * Happiness::GetTypeName() const { return m_HappinessType.c_str(); }

// Linux XP2 RVA 0x2907630
const char * Happiness::GetHappinessType() const {
    return m_HappinessType.c_str();
}

// Linux XP2 RVA 0x295d400
const char * Happiness::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x22397c0
Happiness::Happiness() = default;

// Linux XP2 RVA 0x227d0f0
// Linux XP2 RVA 0x227d120
Happiness::~Happiness() = default;

// Linux XP2 RVA 0x2be58b0
GameCore::Optional<float> Happiness::GetGrowthModifier() const {
    return m_GrowthModifier;
}

// Linux XP2 RVA 0x2239850
void Happiness::SetGrowthModifier(const GameCore::Optional<float> & growthModifier) {
    m_GrowthModifier = growthModifier;
}

// Linux XP2 RVA 0x284bf80
GameCore::Optional<int> Happiness::GetMaximumAmenityScore() const {
    return m_MaximumAmenityScore;
}

// Linux XP2 RVA 0x2239880
void Happiness::SetMaximumAmenityScore(const GameCore::Optional<int> & maximumAmenityScore) {
    m_MaximumAmenityScore = maximumAmenityScore;
}

// Linux XP2 RVA 0x2be5890
GameCore::Optional<int> Happiness::GetMinimumAmenityScore() const {
    return m_MinimumAmenityScore;
}

// Linux XP2 RVA 0x2239890
void Happiness::SetMinimumAmenityScore(const GameCore::Optional<int> & minimumAmenityScore) {
    m_MinimumAmenityScore = minimumAmenityScore;
}

// Linux XP2 RVA 0x242d330
GameCore::Optional<float> Happiness::GetNonFoodYieldModifier() const {
    return m_NonFoodYieldModifier;
}

// Linux XP2 RVA 0x22398a0
void Happiness::SetNonFoodYieldModifier(const GameCore::Optional<float> & nonFoodYieldModifier) {
    m_NonFoodYieldModifier = nonFoodYieldModifier;
}

} // namespace GameCore::Definition
