#include "GameCore/Definition/Unit_RockbandResult_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e730
void Unit_RockbandResult_XP2::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221e750
void Unit_RockbandResult_XP2::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221e770
void Unit_RockbandResult_XP2::SetResultType(const char* resultType) {
    m_ResultType = resultType ? resultType : "";
    m_ResultTypeHash = resultType ? GameCore::Utilities::MakeHash(resultType) : 0;
}

// Linux XP2 RVA 0x2277320
Unit_RockbandResult_XP2::Unit_RockbandResult_XP2() = default;

// Linux XP2 RVA 0x2281b80
// Linux XP2 RVA 0x2281bc0
Unit_RockbandResult_XP2::~Unit_RockbandResult_XP2() = default;

// Linux XP2 RVA 0x231edb0
void Unit_RockbandResult_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ede0
const char* Unit_RockbandResult_XP2::GetTypeName() const {
    return m_ResultType.c_str();
}

// Linux XP2 RVA 0x295e350
const char* Unit_RockbandResult_XP2::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
