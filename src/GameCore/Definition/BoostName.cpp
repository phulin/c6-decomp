#include "String/BasicT.inl"
#include "GameCore/Definition/BoostName.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BoostName.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec570
void BoostName::SetBoostType(const char * boostType) {
    if (boostType) {
        m_BoostType = boostType;
        m_BoostTypeHash = GameCore::Utilities::MakeHash(boostType);
    } else {
        m_BoostType.Empty();
        m_BoostTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231af90
const char * BoostName::GetTypeName() const {
    return m_BoostType.c_str();
}



} // namespace GameCore::Definition
