#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2280
void Difficulty::SetDifficultyType(const char* difficultyType) {
    m_DifficultyType = difficultyType ? difficultyType : "";
    m_DifficultyTypeHash = difficultyType ? GameCore::Utilities::MakeHash(difficultyType) : 0;
}

// Linux XP2 RVA 0x21f22c0
void Difficulty::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x222b7e0
Difficulty::Difficulty() = default;

// Linux XP2 RVA 0x227a5e0
// Linux XP2 RVA 0x227a610
Difficulty::~Difficulty() = default;

// Linux XP2 RVA 0x231b780
void Difficulty::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x26db250
const char* Difficulty::GetDifficultyType() const {
    return m_DifficultyType.c_str();
}

// Linux XP2 RVA 0x295c0a0
const char* Difficulty::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
