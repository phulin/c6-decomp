#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Combat.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "au/GameCore/District/Combat.cpp.h"

namespace GameCore::District {

// Linux XP2 RVA 0x291cb30
void Combat::Initialize(GameCore::District::Instance * pkDistrict) {
    m_pkDistrict = pkDistrict;
}

// Linux XP2 RVA 0x291cb60
void Combat::Restore() {
    if (m_pkDistrict->CanAttack()) {
        const GameCore::City::Instance * pCity = m_pkDistrict->GetCity();
        if (pCity) {
            m_pkDistrict->m_iRemainingAttacks = pCity->GetAttacksPerTurn();
        }
    }
}

} // namespace GameCore::District
