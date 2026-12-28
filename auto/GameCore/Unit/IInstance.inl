#pragma once
#include "GameCore/Unit/IInstance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Unit/IInstanceID.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariableString.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Unit/IInstanceComponentID.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/UnitContainer.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
namespace GameCore::Unit {
inline UnitAITypes IInstance::GetAIType() const {
    return m_eAIType.get();
}
}
namespace GameCore::Unit {
inline bool IInstance::HasProcessedTurn() const {
    return m_bProcessedTurn.get();
}
}
namespace GameCore::Unit {
inline const ::Data::TypedVariantMap& IInstance::GetDynamicProperties() const {
    return m_kProperties.get();
}
}
namespace GameCore::Unit {
inline LayeredPlotCoord IInstance::GetLayeredLocation() const {
    return LayeredPlotCoord(m_kLocation.get(), GetLocationLayer());
}
}
namespace GameCore::Unit {
inline void IInstance::InitializeDefinition(UnitTypes eUnitType) {
    const auto definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(eUnitType));
    uint collectionIndex;
    if (definition) {
        m_kDefinitionRef = definition;
        collectionIndex = definition->GetCollectionIndex();
    } else {
        m_kDefinitionRef = nullptr;
        collectionIndex = uint(-1);
    }
    m_eTypeIndex.edit() = static_cast<UnitTypes>(collectionIndex);
}
}
namespace GameCore::Unit {
inline bool IInstance::IsAI() const {
    return !Player::Manager::GetInstance().GetPlayer(m_eOwner.get()).IsHuman();
}
}
