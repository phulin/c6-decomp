#include "FAutoVariableAccess.inl"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b13940
const GameCore::Player::Instance & GreatPeoplePoints::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b145d0
GameCore::Player::Instance & GreatPeoplePoints::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/GreatPersonEarnedBoost.hpp"

#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x29d3be0
int GreatPeoplePoints::GetFreeGreatPersonPoints() const {
    return m_iFreeGreatPersonPoints.get();
}

// Linux XP2 RVA 0x2b12830
int GreatPeoplePoints::GetPointsRefundPercent() const {
    return m_iPointsRefundPercent.get();
}

// Linux XP2 RVA 0x20a10a0
GameCore::FixedPoint GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes eClass) const {
    return m_axPointsEarnedThisTurn.get().at(static_cast<size_t>(eClass));
}

// Linux XP2 RVA 0x2b13690
void GreatPeoplePoints::AddGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass, bool bTechBoost, bool bOtherPlayers) {
    const GreatPersonEarnedBoost entry{eGPClass, bTechBoost, bOtherPlayers};
    m_aGreatPersonBoostList.edit().push_back(entry);
}

// Linux XP2 RVA 0x2b11c10
bool GreatPeoplePoints::CanEarnPoints() const {
    if (!(m_pPlayer != nullptr)) return false;
    if (!GetPlayer().IsAlive()) return false;
    const auto* level = Definitions::GetCivilizationLevelDefinitions().Find(
        static_cast<uint>(GetPlayer().GetLevel()));
    return level && level->IsCanEarnGreatPeople();
}

// Linux XP2 RVA 0x2b127d0
void GreatPeoplePoints::ChangeFreeGreatPersonPoints(int iChange) {
    m_iFreeGreatPersonPoints = m_iFreeGreatPersonPoints.get() + iChange;
    Reporting::Event::Type event(0x884c48ceu);
    const int playerId = static_cast<int>(GetPlayer().GetID());
    Reporting::Event::Send(event, playerId);
}

// Linux XP2 RVA 0x2b12840
void GreatPeoplePoints::ChangePointsRefundPercent(int iChange) {
    m_iPointsRefundPercent = m_iPointsRefundPercent.get() + iChange;
    if (m_iPointsRefundPercent.get() > 100) m_iPointsRefundPercent = 100;
    if (m_iPointsRefundPercent.get() < 0) m_iPointsRefundPercent = 0;
}

// Linux XP2 RVA 0x2b11a80
void GreatPeoplePoints::Uninitialize() {
    m_axPointsTotal.edit().clear();
    m_axPointsEarnedThisTurn.edit().clear();
    m_axBonusPointsPerTurn.edit().clear();
    m_aiBonusPointsPerTurnPercent.edit().clear();
    m_aiPatronageDiscountPercent.edit().clear();
    m_axYieldModifierPerEarnedGreatPerson.edit().clear();
    m_aYieldChangePerEarnedGreatPersonClass.edit().clear();
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2b11850
void GreatPeoplePoints::Reset() {
    m_iFreeGreatPersonPoints = 0;
    m_iPointsRefundPercent = 0;
    m_bNoPatronageFaith = false;
    m_bNoPatronageGold = false;
    m_axPointsTotal.edit().clear();
    m_axBonusPointsPerTurn.edit().clear();
    m_aiBonusPointsPerTurnPercent.edit().clear();
    m_aiPatronageDiscountPercent.edit().clear();
    m_axYieldModifierPerEarnedGreatPerson.edit().clear();

    const auto classes = Definitions::GetGreatPersonClassDefinitions().GetCount();
    m_axPointsTotal.edit().resize(classes, FixedPoint(0));
    m_axPointsEarnedThisTurn.edit().assign(classes, FixedPoint(0));
    m_axBonusPointsPerTurn.edit().resize(classes, FixedPoint(0));
    m_aiBonusPointsPerTurnPercent.edit().resize(classes, 0);
    const auto yields = Definitions::GetYieldDefinitions().GetCount();
    m_aiPatronageDiscountPercent.edit().resize(yields, 0);
    m_axYieldModifierPerEarnedGreatPerson.edit().resize(yields, FixedPoint(0));
    m_aYieldChangePerEarnedGreatPersonClass.edit().clear();
    m_aGreatPersonBoostList.edit().clear();
    m_aGreatPersonClassNoPoints.edit().clear();
}

// Linux XP2 RVA 0x2b11b20
void GreatPeoplePoints::DoTurn() {
    if (!CanEarnPoints()) return;
    for (const auto* row : Definitions::GetGreatPersonClassDefinitions()) {
        const auto type = GreatPersonClassTypes(row->GetCollectionIndex());
        const auto points = CalculatePointsPerTurn(type);
        m_axPointsEarnedThisTurn.edit()[static_cast<size_t>(type)] = points;
        if (points != FixedPoint(0)) ChangePointsTotal(type, points);
    }
}

} // namespace GameCore::Player
