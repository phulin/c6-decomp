#include "GameCore/Definition/mutually_exclusive_district.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203620
void MutuallyExclusiveDistrict::SetDistrict(const char* district) {
    m_District = district ? district : "";
}

// Linux XP2 RVA 0x2203640
void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrict(const char* mutuallyExclusiveDistrict) {
    m_MutuallyExclusiveDistrict = mutuallyExclusiveDistrict ? mutuallyExclusiveDistrict : "";
}

// Linux XP2 RVA 0x223f760
MutuallyExclusiveDistrict::MutuallyExclusiveDistrict() = default;

// Linux XP2 RVA 0x227e1d0
// Linux XP2 RVA 0x227e200
MutuallyExclusiveDistrict::~MutuallyExclusiveDistrict() = default;

// Linux XP2 RVA 0x231d0e0
void MutuallyExclusiveDistrict::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
