#pragma once
#include "GameCore/Unit/Commands/HeroNavalGoldRaid.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Types/Functions.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Types/Vector.inl"
namespace GameCore::Unit::Commands {
inline void HeroNavalGoldRaid::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline const HeroNavalGoldRaid::ClassParameters* HeroNavalGoldRaid::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline HeroNavalGoldRaid::HeroNavalGoldRaid() {
    m_uiCommandTypeHash = Types::NAVAL_GOLD_RAID;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iBaseRaidGold = static_cast<int>(command->GetProperty(0xef58e16au));
    }
    Initialize();
}
}
namespace GameCore::Unit::Commands {
inline GameCore::Unit::Commands::HeroNavalGoldRaid::ClassParameters * HeroNavalGoldRaid::EditParameters(GameCore::SharedParameters::InstanceRef parameters) {
    return static_cast<ClassParameters*>(parameters.get());
}
}
namespace GameCore::Unit::Commands {
inline HeroNavalGoldRaid* HeroNavalGoldRaid::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_NavalGoldRaid.cpp",
        38, 51, 0) HeroNavalGoldRaid();
}
}
namespace GameCore::Unit::Commands {
inline SharedParameters::InstanceRef HeroNavalGoldRaid::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_NavalGoldRaid.cpp",
        210, 51, 0) ClassParameters());
}
}
namespace GameCore::Unit::Commands {
inline bool HeroNavalGoldRaid::PlotHasValidTarget(const GameCore::Unit::Instance* pkUnit,
                                            const GameCore::Map::Plot::Instance& kPlot) {
    const auto& kPlayer = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto& kPlayerVis = kPlayer.GetVisibility();
    if (!kPlayerVis.IsVisible(kPlot.GetLocation())) return false;

    const auto* pkMap = GameCore::Context::Globals::GetMap();
    if (!pkMap) return false;
    const auto& kMapUnits = pkMap->GetUnits();
    const auto uiLayerID = pkUnit->GetLocationLayer();
    const auto& kPlotUnits = kMapUnits.GetUnits(kPlot.GetLocation(), uiLayerID);
    for (const auto& kTargetUnitID : kPlotUnits) {
        const auto& kDiplomacy = kPlayer.GetDiplomacy();
        if (!kDiplomacy.IsAtWarWith(kTargetUnitID.GetOwner())) continue;

        const auto* pkTargetUnit = GameCore::Unit::CManager::GetUnit(kTargetUnitID);
        if (!pkTargetUnit) continue;
        if (!pkTargetUnit->IsCombat()) continue;
        if (pkTargetUnit->GetDomain() == static_cast<GameCore::DomainTypes>(0)) return true;
    }

    const auto ePlotImprovement = kPlot.GetImprovementType();
    if (ePlotImprovement != static_cast<GameCore::ImprovementTypes>(-1)) {
        const auto eBarbarianCampHash = static_cast<GameCore::ImprovementTypes>(
            GameCore::Utilities::MakeHash("IMPROVEMENT_BARBARIAN_CAMP"));
        const auto eBarbarianImprovementType = GameCore::Types::GetIndexT<GameCore::ImprovementTypes>(
            GameCore::HashID(static_cast<int>(eBarbarianCampHash)));
        if (ePlotImprovement == eBarbarianImprovementType) return true;
    }
    return false;
}
}
namespace GameCore::Unit::Commands {
inline Localization::String HeroNavalGoldRaid::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    const int iGold = GetCurrentScaledValue(ePlayer, m_iBaseRaidGold, true);
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << iGold;
    return text;
}
}
