#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Defeat.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x222b660
void GameCore::Definition::Defeat::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222b670
void GameCore::Definition::Defeat::SetIsEnabledByDefault(bool enabledByDefault) {
    this->m_EnabledByDefault = enabledByDefault;
}

// Linux XP2 RVA 0x222b680
void GameCore::Definition::Defeat::SetIsGlobal(bool global) {
    this->m_Global = global;
}

// Linux XP2 RVA 0x22bbaf0
void GameCore::Definition::Defeat::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22bc020
uint32 GameCore::Definition::Defeat::GetTypeHash() const {
    return m_DefeatTypeHash;
}

// Linux XP2 RVA 0x295c750
uint32 GameCore::Definition::Defeat::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2a349e0
bool GameCore::Definition::Defeat::IsEnabledByDefault() const {
    return m_EnabledByDefault;
}

// Linux XP2 RVA 0x2a34a00
bool GameCore::Definition::Defeat::IsGlobal() const {
    return m_Global;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1cd0
void Defeat::SetBlurb(const char * blurb) {
    if (blurb) m_Blurb = blurb;
    else m_Blurb.Empty();
}

// Linux XP2 RVA 0x21f1cf0
void Defeat::SetDefeatType(const char * defeatType) {
    uint32 defeatTypeHash = 0;
    if (defeatType) {
        m_DefeatType = defeatType;
        defeatTypeHash = GameCore::Utilities::MakeHash(defeatType);
    } else {
        m_DefeatType.Empty();
    }
    m_DefeatTypeHash = defeatTypeHash;
}

// Linux XP2 RVA 0x21f1d30
void Defeat::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21f1d50
void Defeat::SetRequirementSetId(const char * requirementSetId) {
    if (requirementSetId) m_RequirementSetId = requirementSetId;
    else m_RequirementSetId.Empty();
}

// Linux XP2 RVA 0x231b660
void Defeat::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b690
const char * Defeat::GetTypeName() const { return m_DefeatType.c_str(); }

// Linux XP2 RVA 0x295c8c0
const char * Defeat::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2a34a10
const char * Defeat::GetRequirementSetId() const { return m_RequirementSetId.c_str(); }

// Linux XP2 RVA 0x222b5c0
Defeat::Defeat() = default;

// Linux XP2 RVA 0x227a4d0
// Linux XP2 RVA 0x227a510
Defeat::~Defeat() = default;

// Linux XP2 RVA 0x222b690
void Defeat::SetIsOneMoreTurn(const GameCore::Optional<bool> & oneMoreTurn) {
    m_OneMoreTurn = oneMoreTurn;
}

} // namespace GameCore::Definition
