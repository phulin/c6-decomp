#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Victory.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x206df20
uint32 GameCore::Definition::Victory::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x206df30
int32 GameCore::Definition::Victory::GetCriticalPercentage() const {
    return m_CriticalPercentage;
}

// Linux XP2 RVA 0x20a0f60
uint32 GameCore::Definition::Victory::GetVictoryTypeHash() const {
    return m_VictoryTypeHash;
}

// Linux XP2 RVA 0x2277700
void GameCore::Definition::Victory::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2277710
void GameCore::Definition::Victory::SetCriticalPercentage(int32 criticalPercentage) {
    this->m_CriticalPercentage = criticalPercentage;
}

// Linux XP2 RVA 0x2277720
void GameCore::Definition::Victory::SetIsEnabledByDefault(bool enabledByDefault) {
    this->m_EnabledByDefault = enabledByDefault;
}

// Linux XP2 RVA 0x2277740
void GameCore::Definition::Victory::SetIsRequiresMultipleTeams(bool requiresMultipleTeams) {
    this->m_RequiresMultipleTeams = requiresMultipleTeams;
}

// Linux XP2 RVA 0x2317080
void GameCore::Definition::Victory::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x23175b0
uint32 GameCore::Definition::Victory::GetTypeHash() const {
    return m_VictoryTypeHash;
}

// Linux XP2 RVA 0x2321aa0
int32 GameCore::Definition::Victory::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2a349f0
bool GameCore::Definition::Victory::IsEnabledByDefault() const {
    return m_EnabledByDefault;
}

// Linux XP2 RVA 0x2a34ad0
bool GameCore::Definition::Victory::IsRequiresMultipleTeams() const {
    return m_RequiresMultipleTeams;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ec10
void Victory::SetBlurb(const char * blurb) {
    if (blurb) m_Blurb = blurb;
    else m_Blurb.Empty();
}

// Linux XP2 RVA 0x221ec30
void Victory::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221ec90
void Victory::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Clear();
}

// Linux XP2 RVA 0x221ecf0
void Victory::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x221ed10
void Victory::SetRequirementSetId(const char * requirementSetId) {
    if (requirementSetId) m_RequirementSetId = requirementSetId;
    else m_RequirementSetId.Empty();
}

// Linux XP2 RVA 0x221ed30
void Victory::SetVictoryType(const char * victoryType) {
    if (victoryType) {
        m_VictoryType = victoryType;
        m_VictoryTypeHash = GameCore::Utilities::MakeHash(victoryType);
    } else {
        m_VictoryType.Empty();
        m_VictoryTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231f260
void Victory::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f290
const char * Victory::GetTypeName() const { return m_VictoryType.c_str(); }

// Linux XP2 RVA 0x2907470
const char * Victory::GetVictoryType() const {
    return m_VictoryType.c_str();
}

// Linux XP2 RVA 0x295c900
const char * Victory::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2a34a80
const char * Victory::GetRequirementSetId() const { return m_RequirementSetId.c_str(); }

// Linux XP2 RVA 0x2277620
Victory::Victory() = default;

// Linux XP2 RVA 0x2281c30
// Linux XP2 RVA 0x2281c90
Victory::~Victory() = default;

// Linux XP2 RVA 0x2277730
void Victory::SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn) {
    m_OneMoreTurn = oneMoreTurn;
}

} // namespace GameCore::Definition
