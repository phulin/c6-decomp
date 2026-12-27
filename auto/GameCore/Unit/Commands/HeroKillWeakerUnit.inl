#pragma once
#include "GameCore/Unit/Commands/HeroKillWeakerUnit.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Localization/String.hpp"
#include "Types/Vector.inl"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroKillWeakerUnit::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline const HeroKillWeakerUnit::ClassParameters* HeroKillWeakerUnit::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline HeroKillWeakerUnit::HeroKillWeakerUnit() : m_iRange(1) {
    m_uiCommandTypeHash = Types::KILL_WEAKER_UNIT;
    m_bEndsTurn = false;
    m_bOneUsePerTurn = true;
    m_iMovesCost = 1;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iRange = static_cast<int>(command->GetProperty(0x9b2c6706u));
    }
    Initialize();
}
}
