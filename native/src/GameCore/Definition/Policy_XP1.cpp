#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20368a0
bool GameCore::Definition::Policy_XP1::IsRequiresDarkAge() const {
    return m_RequiresDarkAge;
}

// Linux XP2 RVA 0x20368b0
bool GameCore::Definition::Policy_XP1::IsRequiresGoldenAge() const {
    return m_RequiresGoldenAge;
}

// Linux XP2 RVA 0x203ec10
uint32 GameCore::Definition::Policy_XP1::GetTypeHash() const {
    return m_PolicyTypeHash;
}

// Linux XP2 RVA 0x2241d10
void GameCore::Definition::Policy_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2241d20
void GameCore::Definition::Policy_XP1::SetIsRequiresDarkAge(bool requiresDarkAge) {
    this->m_RequiresDarkAge = requiresDarkAge;
}

// Linux XP2 RVA 0x2241d30
void GameCore::Definition::Policy_XP1::SetIsRequiresGoldenAge(bool requiresGoldenAge) {
    this->m_RequiresGoldenAge = requiresGoldenAge;
}

// Linux XP2 RVA 0x229ab80
int32 GameCore::Definition::Policy_XP1::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f0330
void GameCore::Definition::Policy_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20368c0
const GameCore::Definition::Era * Policy_XP1::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

// Linux XP2 RVA 0x20368e0
const GameCore::Definition::Era * Policy_XP1::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }

// Linux XP2 RVA 0x22059f0
void Policy_XP1::SetMaximumGameEra(const char * maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.Clear();
}

// Linux XP2 RVA 0x2205a50
void Policy_XP1::SetMinimumGameEra(const char * minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.Clear();
}

// Linux XP2 RVA 0x2205ab0
void Policy_XP1::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
        m_PolicyTypeHash = GameCore::Utilities::MakeHash(policyType);
    } else {
        m_PolicyType.Empty();
        m_PolicyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x229aba0
void Policy_XP1::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }

// Linux XP2 RVA 0x229abd0
void Policy_XP1::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }

// Linux XP2 RVA 0x231d4c0
void Policy_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d4f0
const char * Policy_XP1::GetTypeName() const {
    return m_PolicyType.c_str();
}

// Linux XP2 RVA 0x2a80e80
const char * Policy_XP1::GetMinimumGameEra() const { return m_MinimumGameEra.IsValid() ? m_MinimumGameEra.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2a80eb0
const char * Policy_XP1::GetMaximumGameEra() const { return m_MaximumGameEra.IsValid() ? m_MaximumGameEra.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2241c90
Policy_XP1::Policy_XP1() = default;

// Linux XP2 RVA 0x227e9e0
// Linux XP2 RVA 0x227ea20
Policy_XP1::~Policy_XP1() = default;

} // namespace GameCore::Definition
