#include "String/BasicT.inl"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Feature_UnitMovement.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9570
void Feature_UnitMovement::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231c000
const char * Feature_UnitMovement::GetTypeName() const {
    return m_FeatureType.c_str();
}







} // namespace GameCore::Definition
