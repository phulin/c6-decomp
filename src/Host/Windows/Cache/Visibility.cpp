#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.h"
#include "Reconstruction/inc/GameCore/Cache/Map/EventStream/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"

namespace GameCore::Cache::Map::EventStream {

PlayerTypes GetPlayerOrLocalObserver(const ::Data::TypedVariantMap* values) {
    const auto* player = values ? values->FindVariant(0xf06a2af2) : nullptr;
    return player ? static_cast<PlayerTypes>(static_cast<int>(*player)) : Context::GetLocalObserver();
}

PlotAppealEntryValue::PlotAppealEntryValue() : m_iAppeal(0) {}
void PlotAppealEntryValue::Set(int appeal) { m_iAppeal = appeal; }

} // namespace GameCore::Cache::Map::EventStream

namespace GameCore::Cache::Map::Player::Visibility {

RevealedState Instance::GetRevealedState(const PlotCoord& coord) const {
    return GetRevealedState(coord.y * m_uiGridWidth + coord.x);
}

RevealedState Instance::GetRevealedState(uint index) const {
    if (IsVisible(index)) return RevealedState::VISIBLE;
    return m_pbRevealed[index] ? RevealedState::REVEALED : RevealedState::HIDDEN;
}

bool Instance::IsLayerIndexVisible(uint index, uint layer) const {
    return layer < m_aLayers.size() && m_aLayers[layer].GetCount(index) > 0;
}

bool Instance::IsLayerIndexVisible(const PlotCoord& coord, uint layer) const {
    return IsLayerIndexVisible(coord.y * m_uiGridWidth + coord.x, layer);
}

// Linux XP2 RVA 0x27f4f60
bool Instance::IsVisible(const GameCore::Cache::Unit::Instance* unit) const {
    if (!unit || !unit->GetLocation().IsValid() || !IsVisible(unit->GetLocation())) return false;
    const auto& manager = Manager::GetInstance();
    if (unit->GetOwner() != m_eOwner && unit->HasHiddenVisibility()) {
        const uint layer = manager.GetHiddenVisibilityLayerIndex(HiddenVisibilityTypes::HIDDEN_VISIBILITY_1);
        if (!IsLayerIndexVisible(unit->GetLocation(), layer)) return false;
    }
    return !unit->GetDefinition()->IsTeamVisibility() || unit->GetOwner() == m_eOwner;
}

} // namespace GameCore::Cache::Map::Player::Visibility

#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"

namespace GameCore::Cache {

uint Map::Player::Visibility::Manager::GetHiddenVisibilityLayerIndex(HiddenVisibilityTypes type) const {
    return m_aHiddenTypeToLayerIndex[static_cast<int>(type)];
}

Definition::UnitReference Unit::Instance::GetDefinition() const {
    return Definitions::GetUnitDefinitions().At(static_cast<uint>(m_kConstants.m_eTypeIndex));
}

} // namespace GameCore::Cache
