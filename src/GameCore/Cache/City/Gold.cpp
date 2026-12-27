#include "GameCore/HashID.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Cache/City/Gold.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Cache/City/Gold.cpp.h"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2719870
Gold::Gold(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2719880
void Gold::Initialize(const GameCore::City::Gold *, bool) {}

// Linux XP2 RVA 0x2719890
void Gold::Fill(const GameCore::City::Gold *, GameCore::Cache::City::Gold::Values &) {}

// Linux XP2 RVA 0x27198a0
void Gold::Update(const GameCore::City::Gold *, bool, bool) {}

// Linux XP2 RVA 0x27198b0
void Gold::Check(const GameCore::City::Gold *, const GameCore::Cache::City::Gold::Values &) {}

// Linux XP2 RVA 0x27198c0
void Gold::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kGold.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kGold.m_kValues;
}

// Linux XP2 RVA 0x27198e0
GameCore::Cache::City::Instance * Gold::GetCity() const {
    return m_pkParent;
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
