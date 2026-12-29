#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2809b80
Trade::Trade(GameCore::Cache::Unit::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2809b90
void Trade::Initialize(const GameCore::Unit::Trade * pkUnitTrade, bool) {
    Update(pkUnitTrade, false, false);
}

// Linux XP2 RVA 0x2809ba0
void Trade::Update(const GameCore::Unit::Trade * pkUnitTrade, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        decltype(m_Variants) check;
        Fill(pkUnitTrade, &check);
    }
    Fill(pkUnitTrade, &m_Variants);
}

// Linux XP2 RVA 0x2809c40
void Trade::Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEntry, bool) {
    m_Variants = kEntry.m_kVariants;
}

// Linux XP2 RVA 0x2809c50
GameCore::Player::CityID Trade::GetLastOriginTradeCityComponentID() const {
    return m_Variants.m_kOriginTradeCity;
}

// Linux XP2 RVA 0x2809c70
GameCore::Player::CityID Trade::GetLastDestinationTradeCityComponentID() const {
    return m_Variants.m_kDestinationTradeCity;
}

// Linux XP2 RVA 0x2809bf0
void Trade::Fill(const GameCore::Unit::Trade * pkUnitTrade, GameCore::UnitTrade::Reflection::Variants1 * pkBuffer) {
    pkBuffer->m_kOriginTradeCity = pkUnitTrade->GetLastOriginTradeCity();
    pkBuffer->m_kDestinationTradeCity = pkUnitTrade->GetLastDestinationTradeCity();
}

} // namespace GameCore::Cache::Unit
