#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203300
void MomentIllustrationType::SetMomentIllustrationType(const char* momentIllustrationType) {
    m_MomentIllustrationType = momentIllustrationType ? momentIllustrationType : "";
    m_MomentIllustrationTypeHash = momentIllustrationType ? c6::initialization::MakeHash(momentIllustrationType) : 0;
}

// Linux XP2 RVA 0x223f430
MomentIllustrationType::MomentIllustrationType() = default;

// Linux XP2 RVA 0x227e0e0
// Linux XP2 RVA 0x227e110
MomentIllustrationType::~MomentIllustrationType() = default;

// Linux XP2 RVA 0x231d030
void MomentIllustrationType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d060
const char* MomentIllustrationType::GetTypeName() const {
    return m_MomentIllustrationType.c_str();
}

} // namespace GameCore::Definition
