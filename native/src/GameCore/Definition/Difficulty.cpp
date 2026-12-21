#include "String/BasicT.inl"
#include "GameCore/Definition/Difficulty.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20e9360
uint32 GameCore::Definition::Difficulty::GetTypeHash() const {
    return m_DifficultyTypeHash;
}

// Linux XP2 RVA 0x20e9eb0
uint32 GameCore::Definition::Difficulty::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x222b840
void GameCore::Definition::Difficulty::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2282f50
int32 GameCore::Definition::Difficulty::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22bd380
void GameCore::Definition::Difficulty::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2280
void Difficulty::SetDifficultyType(const char * difficultyType) {
    if (difficultyType) {
        m_DifficultyType = difficultyType;
        m_DifficultyTypeHash = GameCore::Utilities::MakeHash(difficultyType);
    } else {
        m_DifficultyType.Empty();
        m_DifficultyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f22c0
void Difficulty::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x231b780
void Difficulty::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b7b0
const char * Difficulty::GetTypeName() const { return m_DifficultyType.c_str(); }

// Linux XP2 RVA 0x26db250
const char * Difficulty::GetDifficultyType() const {
    return m_DifficultyType.c_str();
}

// Linux XP2 RVA 0x295c0a0
const char * Difficulty::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x222b7e0
Difficulty::Difficulty() = default;

// Linux XP2 RVA 0x227a5e0
// Linux XP2 RVA 0x227a610
Difficulty::~Difficulty() = default;

} // namespace GameCore::Definition
