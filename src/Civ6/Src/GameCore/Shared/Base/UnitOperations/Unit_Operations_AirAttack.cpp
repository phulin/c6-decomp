#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AirAttack.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Shared\Base\UnitOperations\Unit_Operations_AirAttack.cpp)", "Shared/Base/UnitOperations/Unit_Operations_AirAttack.cpp");

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d94cc0
void AirAttack::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d94d90
bool AirAttack::Update(Unit::Instance * pkUnit, const Node & kNode,
    ProcessingData & kCallerData) {
    if (Combat::Manager::TestAirAttackInto(pkUnit,
            GetParameters(kNode.pkParameters.get())->AsLocation())) {
        Combat::Manager::AirAttackInto(pkUnit,
            GetParameters(kNode.pkParameters.get())->AsLocation());
    }

    kCallerData.bDone = true;
    if (!pkUnit->IsDelayedDeath() &&
        kNode.kPreOperationState.eActivity == UnitActivityTypes::ACTIVITY_INTERCEPT) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_INTERCEPT);
    }
    return false;
}

// Linux XP2 RVA 0x2d94e50
bool AirAttack::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
    const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType * pkResults) const {
    if (!pkUnit->IsCombat()) return false;
    if (pkUnit->GetDomain() == DomainTypes::DOMAIN_AIR) {
        if (bIsExclusionTest) return true;

        const Map::Instance * pkMap = Context::Globals::GetMap();
        const PlotCoord origin = pkUnit->GetLocation();
        const auto owner = pkUnit->GetOwner();
        const int range = pkUnit->GetRange();
        const auto & visibility = Context::Globals::GetPlayerVisibility(owner);
        PlotCoord destination;
        if (kRequest.pkParameters) {
            destination = GetParameters(kRequest.pkParameters.get())->AsLocation();
        }

        if (!destination.IsValid()) {
            if (pkResults) {
                Context::Globals::GetPlayer(pkUnit->GetOwner());
                ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> plotIndices;
                ::Types::Vector<unsigned int,
                    ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> attackTypes;
                bool any = false;
                // Linux XP2 RVA 0x2d953f0
                auto canStrikeFcn = [pkUnit, &plotIndices, &attackTypes, pkMap, range, &origin, &visibility, &any]
                    (const Map::Plot::Instance * pkPlot) {
                    if (!visibility.IsVisible(pkPlot->GetLocation())) return;
                    if (pkMap->GetPlotDistance(origin, pkPlot->GetLocation()) > range) return;

                    const District::Instance * pkDistrict =
                        City::CManager::GetDistrictAt(pkPlot->GetLocation());
                    bool candidate = pkDistrict && Rules::Combat::Get().CanAttackTarget(
                        pkUnit, pkDistrict, CombatTypes::COMBAT_AIR);
                    if (!candidate) {
                        const auto & units = pkMap->GetUnits().GetUnits(
                            pkPlot->GetLocation(), uint(0));
                        for (auto unit = units.begin(); unit != units.end(); ++unit) {
                            const auto * pkDefender = Unit::CManager::GetUnit(*unit);
                            if (Rules::Combat::Get().CanAttackTarget(
                                    pkUnit, pkDefender, CombatTypes::COMBAT_AIR)) {
                                candidate = true;
                            }
                        }
                        if (!candidate && units.size() == 0) {
                            if (Rules::Combat::Get().CanAttackPlot(pkUnit, pkPlot)) {
                                candidate = true;
                            }
                        }
                    }
                    if (!candidate) return;

                    plotIndices.push_back(static_cast<unsigned int>(pkPlot->GetIndex()));
                    attackTypes.push_back(Combat::Manager::TestAirAttackInto(
                        pkUnit, pkPlot->GetLocation())
                        ? 0x34fec04du : 0u);
                    any |= attackTypes.back() != 0;
                };
                pkMap->IterateNeighbors(origin, range, canStrikeFcn);

                if (plotIndices.size() != 0) {
                    pkResults->SetVariant(0x7341ab55u, &plotIndices.front(), plotIndices.size());
                    pkResults->SetVariant(0x257d8b5fu, &attackTypes.front(), attackTypes.size());
                    return any;
                }
                return false;
            }
        } else if (pkMap->GetPlotDistance(origin, destination) <= range) {
            if (visibility.IsVisible(destination)) return Combat::Manager::TestAirAttackInto(pkUnit, destination);
        }
    }
    return false;
}

// Linux XP2 RVA 0x2d951b0
SharedParameters::InstanceRef AirAttack::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        kSourceFile,
        170, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d95240
bool AirAttack::MakeRequest(const PlotCoord & kWhere, Request * pkRequest) {
    const auto *handler = static_cast<const AirAttack *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation(kWhere);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d94cf0
AirAttack * AirAttack::Create() {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        27, 51, 0) AirAttack();
}

// Linux XP2 RVA 0x2d94d30
UnitOperationTypes AirAttack::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d94d60
AirAttack::AirAttack() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
