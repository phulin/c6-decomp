#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.inl"
#include <cstring>
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27eeda0
Trade::Trade(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27eef20
void Trade::Update(const GameCore::Cache::PlayerTrade::EventStream::Entry & kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
}

// Linux XP2 RVA 0x27eef50
int Trade::CalcFavorPerTurnFromTradePartners() const {
    return m_Variants.m_iFavorPerTurnFromTradingPartners;
}

// Linux XP2 RVA 0x27eef60
int Trade::GetLandRangeRefuel() const {
    return m_Variants.m_iLandRangeRefuel;
}

// Linux XP2 RVA 0x27eef70
int Trade::GetWaterRangeRefuel() const {
    return m_Variants.m_iWaterRangeRefuel;
}

Trade::~Trade() = default;

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Trade::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27eedc0
void Trade::Initialize(const GameCore::Player::Trade* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27eedd0
void Trade::Update(const GameCore::Player::Trade* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::PlayerTrade::Reflection::Variants1 kVariants;
        std::memset(static_cast<void*>(&kVariants), 0, sizeof(kVariants));
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_Variants);
}

// Linux XP2 RVA 0x27eee60
void Trade::Fill(const GameCore::Player::Trade* pkTrade, GameCore::PlayerTrade::Reflection::Variants1* pkBuffer) {
    pkBuffer->m_iNumOutgoingRoutes = pkTrade->CountOutgoingRoutes();
    pkBuffer->m_iOutgoingRouteCapacity = pkTrade->GetOutgoingRouteCapacity();
    pkBuffer->m_iFavorPerTurnFromTradingPartners = pkTrade->CalcFavorPerTurnFromTradePartners();
    pkBuffer->m_iLandRangeRefuel = pkTrade->GetLandRangeRefuel();
    pkBuffer->m_iWaterRangeRefuel = pkTrade->GetWaterRangeRefuel();
    const uint uiYields = Definitions::GetYieldDefinitions().GetCount();
    pkBuffer->m_axInternationalYieldMultipliers.resize(uiYields);
    for (uint i = 0; i < uiYields; ++i)
        pkBuffer->m_axInternationalYieldMultipliers[i] = pkTrade->GetInternationalYieldModifier(static_cast<YieldTypes>(i));
}

// Linux XP2 RVA 0x27eef80
GameCore::FixedPoint Trade::GetInternationalYieldModifier(GameCore::YieldTypes eYield) const {
    const auto index = static_cast<unsigned int>(eYield);
    const auto& modifiers = m_Variants.m_axInternationalYieldMultipliers;
    return index < modifiers.size() ? modifiers[index] : FixedPointT<8>{1};
}

} // namespace GameCore::Cache::Player
