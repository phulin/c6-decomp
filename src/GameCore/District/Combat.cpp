#include "GameCore/ParentPtr.inl"
#include "GameCore/District/Combat.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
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
