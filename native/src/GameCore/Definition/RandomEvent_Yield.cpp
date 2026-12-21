#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2246220
void GameCore::Definition::RandomEvent_Yield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2246230
void GameCore::Definition::RandomEvent_Yield::SetAmount(int32 amount) {
    this->m_Amount = amount;
}

// Linux XP2 RVA 0x2246240
void GameCore::Definition::RandomEvent_Yield::SetPercentage(int32 percentage) {
    this->m_Percentage = percentage;
}

// Linux XP2 RVA 0x2246250
void GameCore::Definition::RandomEvent_Yield::SetIsReplaceFeature(bool replaceFeature) {
    this->m_ReplaceFeature = replaceFeature;
}

// Linux XP2 RVA 0x229d6c0
int32 GameCore::Definition::RandomEvent_Yield::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22fae40
void GameCore::Definition::RandomEvent_Yield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2974b00
int32 GameCore::Definition::RandomEvent_Yield::GetPercentage() const {
    return m_Percentage;
}

// Linux XP2 RVA 0x2974b10
uint32 GameCore::Definition::RandomEvent_Yield::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

// Linux XP2 RVA 0x2974b20
int32 GameCore::Definition::RandomEvent_Yield::GetAmount() const {
    return m_Amount;
}

// Linux XP2 RVA 0x2974df0
bool GameCore::Definition::RandomEvent_Yield::IsReplaceFeature() const {
    return m_ReplaceFeature;
}

// Linux XP2 RVA 0x2974e00
uint32 GameCore::Definition::RandomEvent_Yield::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209c80
void RandomEvent_Yield::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209cc0
void RandomEvent_Yield::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209d00
void RandomEvent_Yield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231dc00
void RandomEvent_Yield::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2246190
RandomEvent_Yield::RandomEvent_Yield() = default;

// Linux XP2 RVA 0x227f8c0
// Linux XP2 RVA 0x227f900
RandomEvent_Yield::~RandomEvent_Yield() = default;

// Linux XP2 RVA 0x2974dd0
GameCore::Optional<int> RandomEvent_Yield::GetTurn() const {
    return m_Turn;
}

// Linux XP2 RVA 0x2246260
void RandomEvent_Yield::SetTurn(const GameCore::Optional<int> & turn) {
    m_Turn = turn;
}

} // namespace GameCore::Definition
