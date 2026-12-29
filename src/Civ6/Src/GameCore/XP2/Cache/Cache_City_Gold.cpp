#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "au/GameCore/Cache/City/Gold.cpp.h"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2719870
Gold::Gold(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27198c0
void Gold::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kGold.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kGold.m_kValues;
}

// Linux XP2 RVA 0x27198f0
int Gold::GetPurchaseCost(GameCore::YieldTypes eYield, uint uiTypeHash, GameCore::MilitaryFormationTypes eFormation) const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID()))
        return pkCity->GetGold().GetPurchaseCostByHash(eYield, GameCore::HashID(uiTypeHash), eFormation);
    return -1;
}

// Linux XP2 RVA 0x2719960
int Gold::GetPlotPurchaseCost(GameCore::PlotCoord kCoord) const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID()))
        return pkCity->GetGold().GetPlotPurchaseCost(kCoord, false);
    return -1;
}

// Linux XP2 RVA 0x27199c0
bool Gold::CanPlaceUnit(uint uiUnitHash) const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID()))
        return pkCity->GetGold().CanPlaceUnitByHash(GameCore::HashID(uiUnitHash));
    return false;
}

// Linux XP2 RVA 0x2719a20
bool Gold::IsBuildingFaithPurchaseEnabled(uint uiTypeHash) const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID()))
        return pkCity->GetGold().IsBuildingFaithPurchaseEnabled(GameCore::HashID(uiTypeHash));
    return false;
}

// Linux XP2 RVA 0x2719a80
bool Gold::IsUnitFaithPurchaseEnabled(uint uiTypeHash) const {
    if (const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(m_pkParent->GetComponentID()))
        return pkCity->GetGold().IsUnitFaithPurchaseEnabled(GameCore::HashID(uiTypeHash));
    return false;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

void Gold::Initialize(const GameCore::City::Gold *, bool) {}

} // namespace GameCore::Cache::City
