#include "GameCore/Definition/MomentDataType.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203030
void MomentDataType::SetMomentDataType(const char* momentDataType) {
    m_MomentDataType = momentDataType ? momentDataType : "";
    m_MomentDataTypeHash = momentDataType ? c6::initialization::MakeHash(momentDataType) : 0;
}

// Linux XP2 RVA 0x223f320
MomentDataType::MomentDataType() = default;

// Linux XP2 RVA 0x227e030
// Linux XP2 RVA 0x227e060
MomentDataType::~MomentDataType() = default;

// Linux XP2 RVA 0x231cfa0
void MomentDataType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cfd0
const char* MomentDataType::GetTypeName() const {
    return m_MomentDataType.c_str();
}

} // namespace GameCore::Definition
