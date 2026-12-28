#pragma once
#include "GameCore/Unit/Operations/Sleep.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline Sleep::Sleep() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations {
inline GameCore::Unit::Operations::Sleep * Sleep::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Sleep.cpp",
        21, 51, 0) Sleep();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes Sleep::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
