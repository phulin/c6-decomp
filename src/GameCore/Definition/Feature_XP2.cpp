#include "String/BasicT.inl"
#include "GameCore/Definition/Feature_XP2.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Feature_XP2.cpp.h"























namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9690
void Feature_XP2::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231c060
const char * Feature_XP2::GetTypeName() const {
    return m_FeatureType.c_str();
}



} // namespace GameCore::Definition
