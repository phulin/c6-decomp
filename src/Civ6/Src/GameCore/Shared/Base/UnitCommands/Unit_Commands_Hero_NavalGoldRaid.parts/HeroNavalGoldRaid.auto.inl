#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_NavalGoldRaid.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_NavalGoldRaid.cpp"),
        38, 51, 0) HeroNavalGoldRaid();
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
