#pragma once
#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Localization/String.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroTransformUnit::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline const HeroTransformUnit::ClassParameters* HeroTransformUnit::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline HeroTransformUnit::HeroTransformUnit() : m_iTargetUnitLifespan(10) {
    m_uiCommandTypeHash = Types::TRANSFORM_UNIT;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    m_iMovesCost = 1;
    m_uiTargetUnitTypeHash = Utilities::MakeHash("UNIT_QUESTING_KNIGHT");
    if (const GameCore::Definition::Unit* const pkTargetUnitInfo =
            Definitions::GetUnitDefinitions().Find(m_uiTargetUnitTypeHash)) {
        const GameCore::UnitTypes eTargetUnitType =
            static_cast<GameCore::UnitTypes>(pkTargetUnitInfo->GetCollectionIndex());
        m_iTargetUnitLifespan = Rules::Units::Shared::Instance::GetUnitBaseLifespan(eTargetUnitType);
    }
    Initialize();
}
}
