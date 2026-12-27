#include "String/BasicT.inl"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Feature_Floodplain.cpp.h"







namespace GameCore::Definition {





// Linux XP2 RVA 0x231bf90
const char * Feature_Floodplain::GetTypeName() const {
    return m_FeatureType.c_str();
}



} // namespace GameCore::Definition
