#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Era_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2232ed0
void GameCore::Definition::Era_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2232f00
void GameCore::Definition::Era_XP1::SetLiberatedEnvoys(int32 liberatedEnvoys) {
    this->m_LiberatedEnvoys = liberatedEnvoys;
}

// Linux XP2 RVA 0x22c8ca0
void GameCore::Definition::Era_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22c91d0
uint32 GameCore::Definition::Era_XP1::GetTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x2b25ae0
int32 GameCore::Definition::Era_XP1::GetLiberatedEnvoys() const {
    return m_LiberatedEnvoys;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7f40
void Era_XP1::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231bdf0
void Era_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231be20
const char * Era_XP1::GetTypeName() const {
    return m_EraType.c_str();
}

// Linux XP2 RVA 0x2232e80
Era_XP1::Era_XP1() = default;

// Linux XP2 RVA 0x227ba60
// Linux XP2 RVA 0x227ba90
Era_XP1::~Era_XP1() = default;

// Linux XP2 RVA 0x299de10
GameCore::Optional<int> Era_XP1::GetGameEraMaximumTurns() const {
    return m_GameEraMaximumTurns;
}

// Linux XP2 RVA 0x2232ee0
void Era_XP1::SetGameEraMaximumTurns(const GameCore::Optional<int> & gameEraMaximumTurns) {
    m_GameEraMaximumTurns = gameEraMaximumTurns;
}

// Linux XP2 RVA 0x299ddf0
GameCore::Optional<int> Era_XP1::GetGameEraMinimumTurns() const {
    return m_GameEraMinimumTurns;
}

// Linux XP2 RVA 0x2232ef0
void Era_XP1::SetGameEraMinimumTurns(const GameCore::Optional<int> & gameEraMinimumTurns) {
    m_GameEraMinimumTurns = gameEraMinimumTurns;
}

} // namespace GameCore::Definition
