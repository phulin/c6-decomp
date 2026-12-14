#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9690
void Feature_XP2::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2234e30
Feature_XP2::Feature_XP2() = default;

// Linux XP2 RVA 0x227bff0
// Linux XP2 RVA 0x227c020
Feature_XP2::~Feature_XP2() = default;

// Linux XP2 RVA 0x231c030
void Feature_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c060
const char* Feature_XP2::GetTypeName() const {
    return m_FeatureType.c_str();
}

} // namespace GameCore::Definition
