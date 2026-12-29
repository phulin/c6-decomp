#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Cache/Map/EventStream/PlotAppealEntryValue.hpp"
#include "GameCore/Cache/Map/EventStream/Functions.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/HiddenVisibilityTypes.hpp"
#include "GameCore/RevealedState.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Definition/Unit.hpp"
#include "Data/VariantValue.inl"
#include "Data/TypedVariantMap.hpp"
#include "Types/Vector.inl"
#include "auto/GameCore/Cache/Map/Player/Visibility/Instance.inl"
#include "auto/GameCore/Cache/Unit/Instance.inl"
#include "auto/GameCore/Definition/Unit.inl"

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

#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"

namespace GameCore::Cache {

uint Map::Player::Visibility::Manager::GetHiddenVisibilityLayerIndex(HiddenVisibilityTypes type) const {
    return m_aHiddenTypeToLayerIndex[static_cast<int>(type)];
}

Definition::UnitReference Unit::Instance::GetDefinition() const {
    return Definitions::GetUnitDefinitions().At(static_cast<uint>(m_kConstants.m_eTypeIndex));
}

} // namespace GameCore::Cache
