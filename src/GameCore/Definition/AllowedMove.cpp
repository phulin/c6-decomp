#include "GameCore/Definition/AllowedMove.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9190
void AllowedMove::SetAllowedMoveType(const char* allowedMoveType) {
    m_AllowedMoveType = allowedMoveType ? allowedMoveType : "";
    m_AllowedMoveTypeHash = allowedMoveType ? c6::initialization::MakeHash(allowedMoveType) : 0;
}

// Linux XP2 RVA 0x2221ab0
AllowedMove::AllowedMove() = default;

// Linux XP2 RVA 0x2278650
// Linux XP2 RVA 0x2278680
AllowedMove::~AllowedMove() = default;

// Linux XP2 RVA 0x231ac50
void AllowedMove::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ac80
const char* AllowedMove::GetTypeName() const {
    return m_AllowedMoveType.c_str();
}

} // namespace GameCore::Definition
