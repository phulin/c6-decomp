#include "GameCore/Definition/district_citizen_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f57d0
void District_CitizenYieldChange::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21f57f0
void District_CitizenYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? c6::initialization::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2230690
District_CitizenYieldChange::District_CitizenYieldChange() = default;

// Linux XP2 RVA 0x227b1e0
// Linux XP2 RVA 0x227b210
District_CitizenYieldChange::~District_CitizenYieldChange() = default;

// Linux XP2 RVA 0x231bab0
void District_CitizenYieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
