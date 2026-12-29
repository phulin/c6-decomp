#pragma once
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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
