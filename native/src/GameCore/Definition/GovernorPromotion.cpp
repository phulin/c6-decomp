#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2119360
uint32 GameCore::Definition::GovernorPromotion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x21195c0
uint32 GameCore::Definition::GovernorPromotion::GetTypeHash() const {
    return m_GovernorPromotionTypeHash;
}

// Linux XP2 RVA 0x21d5d10
int32 GameCore::Definition::GovernorPromotion::GetLevel() const {
    return m_Level;
}

// Linux XP2 RVA 0x2236d60
void GameCore::Definition::GovernorPromotion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2236d70
void GameCore::Definition::GovernorPromotion::SetIsBaseAbility(bool baseAbility) {
    this->m_BaseAbility = baseAbility;
}

// Linux XP2 RVA 0x2236d80
void GameCore::Definition::GovernorPromotion::SetColumn(int32 column) {
    this->m_Column = column;
}

// Linux XP2 RVA 0x2236d90
void GameCore::Definition::GovernorPromotion::SetLevel(int32 level) {
    this->m_Level = level;
}

// Linux XP2 RVA 0x2294fd0
int32 GameCore::Definition::GovernorPromotion::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22d5bd0
void GameCore::Definition::GovernorPromotion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2b0d850
bool GameCore::Definition::GovernorPromotion::IsBaseAbility() const {
    return m_BaseAbility;
}

// Linux XP2 RVA 0x2dcec20
uint32 GameCore::Definition::GovernorPromotion::GetGovernorPromotionTypeHash() const {
    return m_GovernorPromotionTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2104380
const char * GovernorPromotion::GetGovernorPromotionType() const {
    return m_GovernorPromotionType.c_str();
}

// Linux XP2 RVA 0x21fb940
void GovernorPromotion::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21fb960
void GovernorPromotion::SetGovernorPromotionType(const char * governorPromotionType) {
    if (governorPromotionType) {
        m_GovernorPromotionType = governorPromotionType;
        m_GovernorPromotionTypeHash = GameCore::Utilities::MakeHash(governorPromotionType);
    } else {
        m_GovernorPromotionType.Empty();
        m_GovernorPromotionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fb9a0
void GovernorPromotion::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231c5d0
void GovernorPromotion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c600
const char * GovernorPromotion::GetTypeName() const { return m_GovernorPromotionType.c_str(); }

// Linux XP2 RVA 0x295d3e0
const char * GovernorPromotion::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2236cd0
GovernorPromotion::GovernorPromotion() = default;

// Linux XP2 RVA 0x227c900
// Linux XP2 RVA 0x227c950
GovernorPromotion::~GovernorPromotion() = default;

// Linux XP2 RVA 0x21d5cd0
const GovernorReferenceCollection & GovernorPromotion::GetGovernorCollection() const {
    return m_GovernorCollection;
}

// Linux XP2 RVA 0x2295920
void GovernorPromotion::SetGovernorCollection(GovernorReferenceCollection && governorCollection) {
    m_GovernorCollection = std::move(governorCollection);
}

// Linux XP2 RVA 0x2b0d910
const GovernorPromotionReferenceCollection & GovernorPromotion::GetPrereqGovernorPromotions() const {
    return m_PrereqGovernorPromotions;
}

// Linux XP2 RVA 0x22959e0
void GovernorPromotion::SetPrereqGovernorPromotions(GovernorPromotionReferenceCollection && prereqGovernorPromotions) {
    m_PrereqGovernorPromotions = std::move(prereqGovernorPromotions);
}

} // namespace GameCore::Definition
