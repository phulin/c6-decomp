#include "Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d90f60
void SpreadDissent::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord& location = pkUnit->GetLocation();
    if (!location.IsValid()) return;

    auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    const auto* map = GameCore::Context::Globals::GetMap();
    const auto* plot = map->GetPlot(location);
    const auto cityID = plot->GetCityAttributes().GetOwningCity();
    if (!cityID.IsValid()) return;

    auto* city = GameCore::City::CManager::EditCity(cityID);
    if (!city) return;

    const int damage = pkUnit->GetCombatModifiers().GetDirectLoyaltyDamage();
    if (!damage) return;

    auto& identity = city->EditCulturalIdentity();
    const int loyaltyChange = -damage;
    identity.ChangeLoyalty(GameCore::FixedPoint(loyaltyChange));

    Localization::String message;
    {
        const auto& localizedMessage = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
        message = localizedMessage;
    }
    message << loyaltyChange;
    GameCore::Reporting::Event::Send(
        0x45b517d6u, pkUnit->GetComponentID(),
        city->GetLocation(), message);
    GameCore::Reporting::Event::Send(
        0xe23b112du, pkUnit->GetComponentID(), 0x3f4e561a);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);

    pkUnit->ChangeActionCharges(-1);
    if (pkUnit->GetActionCharges() > 0) {
        GameCore::Unit::Placement::CompleteMovement(pkUnit->EditFormation());
        pkUnit->EditFormation()->FinishMoves();
    } else {
        GameCore::Reporting::Event::Send(
            0xc1300ee7u, pkUnit->GetComponentID(), 0);
        const auto relic = pkUnit->GetReligion().IsRelicUponDeath();
        if (relic != static_cast<GameCore::RelicSource>(-1)) {
            player.EditReligion().CreateRelic(GameCore::PlotCoord(pkUnit->GetLocation()), relic);
        }
        player.EditUnits().DelayedDestroy(pkUnit);
    }
    BaseHandler::Start(pkUnit, kCommand);
}

bool SpreadDissent::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

void SpreadDissent::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d90d30
SpreadDissent* SpreadDissent::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP1_UNIT_COMMANDS("Unit_Commands_SpreadDissent.cpp"),
        39, 51, 0) SpreadDissent();
}

// Linux XP2 RVA 0x2d90d70
GameCore::UnitCommandTypes SpreadDissent::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
}

// Linux XP2 RVA 0x2d90d90
SpreadDissent::SpreadDissent() {
    m_uiCommandTypeHash = Types::SPREAD_DISSENT;
}

// Linux XP2 RVA 0x2d90db0
bool SpreadDissent::CanStart(const GameCore::Unit::Instance* pkUnit, const Command&,
                             bool bIsExclusionTest, ResultsType* pkResults) {
    bool canStart = false;
    GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    GameCore::Context::Globals::GetMap();
    const auto* command = GameCore::Definitions::GetUnitCommandDefinitions().Find(GetHash());
    if (!pkUnit || !command) return canStart;

    const auto ability = static_cast<GameCore::UnitAbilityTypes>(
        GameCore::Definitions::GetUnitAbilityDefinitions().FindIndex("ABILITY_SPREAD_DISSENT"));
    if (!pkUnit->HasAbility(ability)) return canStart;
    if (pkUnit->GetActionCharges() <= 0) return canStart;
    canStart = pkUnit->CanMove();
    if (!canStart) return canStart;
    if (bIsExclusionTest) return canStart;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) {
        canStart = false;
        return canStart;
    }

    const auto* map = GameCore::Context::Globals::GetMap();
    bool found = false;
    // Linux XP2 RVA 0x2d91460
    const auto inspectPlot = [pkUnit, &found](const GameCore::Map::Plot::Instance* plot) {
        const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
        if (district && district->IsCityCenter() && district->GetOwner() != pkUnit->GetOwner())
            found = true;
    };
    map->IterateNeighbors(location, 1, inspectPlot);

    canStart = true;
    if (!found) {
        if (pkResults) {
            Localization::String failure(
                "LOC_UNITCOMMAND_SPREAD_DISSENT_FAILURE_REQUIRES_ENEMY_CITY");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, failure);
        }
        canStart = false;
    }
    return canStart;
}

// Linux XP2 RVA 0x2d91300
SharedParameters::InstanceRef SpreadDissent::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP1_UNIT_COMMANDS("Unit_Commands_SpreadDissent.cpp"),
        203, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Commands
