#pragma once
#include "GameCore/Unit/Commands/HeroResourceInspire.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroResourceInspire::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroResourceInspire::HeroResourceInspire() {
    m_uiCommandTypeHash = Types::RESOURCE_INSPIRE;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iRewardScience = static_cast<int>(command->GetProperty(0xb831a0ccu));
        m_iRewardCulture = static_cast<int>(command->GetProperty(0x698f0d8fu));
    }
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline HeroResourceInspire* HeroResourceInspire::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ResourceInspire.cpp",
        34, 51, 0) HeroResourceInspire();
}
}
namespace GameCore::Unit::Commands {
inline bool HeroResourceInspire::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                                   bool bIsExclusionTest, ResultsType* pkResults) {
    if (!HeroBaseHandler::CanStart(pkUnit, kRequest, bIsExclusionTest, pkResults)) return false;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;

    const auto* plot = map->GetPlot(location);
    if (!plot) return false;

    return PlotHasValidTarget(pkUnit, *plot, pkResults) || bIsExclusionTest;
}
}
namespace GameCore::Unit::Commands {
inline Localization::String HeroResourceInspire::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    const int iScience = GetCurrentScaledValue(ePlayer, m_iRewardScience, true);
    const int iCulture = GetCurrentScaledValue(ePlayer, m_iRewardCulture, true);
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << iScience;
    text << iCulture;
    return text;
}
}
