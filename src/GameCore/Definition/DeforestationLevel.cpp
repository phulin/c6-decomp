#include "String/BasicT.inl"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DeforestationLevel.cpp.h"

















namespace GameCore::Definition {

// Linux XP2 RVA 0x21f20e0
void DeforestationLevel::SetDeforestationType(const char * deforestationType) {
    if (deforestationType) {
        m_DeforestationType = deforestationType;
        m_DeforestationTypeHash = GameCore::Utilities::MakeHash(deforestationType);
    } else {
        m_DeforestationType.Empty();
        m_DeforestationTypeHash = 0;
    }
}













} // namespace GameCore::Definition
