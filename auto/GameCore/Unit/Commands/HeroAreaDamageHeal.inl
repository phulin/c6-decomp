#pragma once
#include "GameCore/Unit/Commands/HeroAreaDamageHeal.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Localization/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Commands {
inline void HeroAreaDamageHeal::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroAreaDamageHeal::HeroAreaDamageHeal() {
    m_uiCommandTypeHash = Types::AREA_DAMAGE_HEAL;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iStrength = static_cast<int>(command->GetProperty(0xef75826bu));
    }
    Initialize();
}
}
