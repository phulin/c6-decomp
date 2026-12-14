#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9350
void Feature_Floodplain::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2234af0
Feature_Floodplain::Feature_Floodplain() = default;

// Linux XP2 RVA 0x227bf00
// Linux XP2 RVA 0x227bf30
Feature_Floodplain::~Feature_Floodplain() = default;

// Linux XP2 RVA 0x231bf60
void Feature_Floodplain::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bf90
const char* Feature_Floodplain::GetTypeName() const {
    return m_FeatureType.c_str();
}

} // namespace GameCore::Definition
