#include "GameCore/Cache/City/Gold.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/PlotCoord.hpp"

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

} // namespace GameCore::Cache::City
