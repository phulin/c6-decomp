#include "GameCore/Definition/PseudoYield.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/PseudoYield.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/PseudoYield.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x22078c0
void PseudoYield::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) {
        m_PseudoYieldType = pseudoYieldType;
        m_PseudoYieldTypeHash = GameCore::Utilities::MakeHash(pseudoYieldType);
    } else {
        m_PseudoYieldType.Empty();
        m_PseudoYieldTypeHash = 0;
    }
}







} // namespace GameCore::Definition
