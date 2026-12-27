#include "String/BasicT.inl"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Feature_UnitMovement.cpp.h"













namespace GameCore::Definition {





// Linux XP2 RVA 0x231c000
const char * Feature_UnitMovement::GetTypeName() const {
    return m_FeatureType.c_str();
}







} // namespace GameCore::Definition
