#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Moment.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223eee0
void GameCore::Definition::Moment::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x223ef00
void GameCore::Definition::Moment::SetInterestLevel(int32 interestLevel) {
    this->m_InterestLevel = interestLevel;
}

// Linux XP2 RVA 0x2299d30
int32 GameCore::Definition::Moment::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e6490
void GameCore::Definition::Moment::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e69c0
uint32 GameCore::Definition::Moment::GetTypeHash() const {
    return m_MomentTypeHash;
}

// Linux XP2 RVA 0x2792100
int32 GameCore::Definition::Moment::GetInterestLevel() const {
    return m_InterestLevel;
}

// Linux XP2 RVA 0x295be90
uint32 GameCore::Definition::Moment::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202860
void Moment::SetBackgroundTexture(const char * backgroundTexture) {
    if (backgroundTexture) m_BackgroundTexture = backgroundTexture;
    else m_BackgroundTexture.Clear();
}

// Linux XP2 RVA 0x22028c0
void Moment::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) m_CommemorationType = commemorationType;
    else m_CommemorationType.Clear();
}

// Linux XP2 RVA 0x2202920
void Moment::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2202940
void Moment::SetIconTexture(const char * iconTexture) {
    if (iconTexture) m_IconTexture = iconTexture;
    else m_IconTexture.Clear();
}

// Linux XP2 RVA 0x22029a0
void Moment::SetInstanceDescription(const char * instanceDescription) {
    if (instanceDescription) m_InstanceDescription = instanceDescription;
    else m_InstanceDescription.Clear();
}

// Linux XP2 RVA 0x2202a10
void Moment::SetMaximumGameEra(const char * maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.Clear();
}

// Linux XP2 RVA 0x2202a70
void Moment::SetMinimumGameEra(const char * minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.Clear();
}

// Linux XP2 RVA 0x2202ad0
void Moment::SetMomentIllustrationType(const char * momentIllustrationType) {
    if (momentIllustrationType) m_MomentIllustrationType = momentIllustrationType;
    else m_MomentIllustrationType.Clear();
}

// Linux XP2 RVA 0x2202b40
void Moment::SetMomentType(const char * momentType) {
    if (momentType) {
        m_MomentType = momentType;
        m_MomentTypeHash = GameCore::Utilities::MakeHash(momentType);
    } else {
        m_MomentType.Empty();
        m_MomentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2202b80
void Moment::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2202ba0
void Moment::SetObsoleteEra(const char * obsoleteEra) {
    if (obsoleteEra) m_ObsoleteEra = obsoleteEra;
    else m_ObsoleteEra.Clear();
}

// Linux XP2 RVA 0x2299d50
void Moment::SetCommemorationReference(const GameCore::Definition::CommemorationType * commemorationReference) { m_CommemorationReference = commemorationReference; }

// Linux XP2 RVA 0x2299d80
void Moment::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }

// Linux XP2 RVA 0x2299db0
void Moment::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }

// Linux XP2 RVA 0x2299de0
void Moment::SetObsoleteEraReference(const GameCore::Definition::Era * obsoleteEraReference) { m_ObsoleteEraReference = obsoleteEraReference; }

// Linux XP2 RVA 0x231cf40
void Moment::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cf70
const char * Moment::GetTypeName() const {
    return m_MomentType.c_str();
}

// Linux XP2 RVA 0x242fb40
const char * Moment::GetCommemorationType() const {
    return m_CommemorationType.IsValid() ? m_CommemorationType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2792530
const char * Moment::GetMomentType() const {
    return m_MomentType.c_str();
}

// Linux XP2 RVA 0x295bea0
const char * Moment::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x29db670
const GameCore::Definition::Era * Moment::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

// Linux XP2 RVA 0x29db680
const GameCore::Definition::Era * Moment::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }

// Linux XP2 RVA 0x29db690
const GameCore::Definition::Era * Moment::GetObsoleteEraReference() const { return m_ObsoleteEraReference; }

// Linux XP2 RVA 0x29e12c0
const char * Moment::GetInstanceDescription() const { return m_InstanceDescription.IsValid() ? m_InstanceDescription.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29e12f0
const char * Moment::GetDescription() const { return m_Description.c_str(); }

// Linux XP2 RVA 0x223ed30
Moment::Moment() = default;

// Linux XP2 RVA 0x227df80
// Linux XP2 RVA 0x227e010
Moment::~Moment() = default;

// Linux XP2 RVA 0x29db630
GameCore::Optional<int> Moment::GetEraScore() const {
    return m_EraScore;
}

// Linux XP2 RVA 0x223eef0
void Moment::SetEraScore(const GameCore::Optional<int> & eraScore) {
    m_EraScore = eraScore;
}

// Linux XP2 RVA 0x29db6a0
GameCore::Optional<int> Moment::GetRepeatTurnCooldown() const {
    return m_RepeatTurnCooldown;
}

// Linux XP2 RVA 0x223ef10
void Moment::SetRepeatTurnCooldown(const GameCore::Optional<int> & repeatTurnCooldown) {
    m_RepeatTurnCooldown = repeatTurnCooldown;
}

} // namespace GameCore::Definition
