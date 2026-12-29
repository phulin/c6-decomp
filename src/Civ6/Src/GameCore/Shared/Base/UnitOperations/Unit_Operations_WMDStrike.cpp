#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WMDStrike.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Reconstruction/auto/Serialization/Functions.inl"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2db93b0
void WMDStrike::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db9bc0
SharedParameters::InstanceRef WMDStrike::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_WMDStrike.cpp"),
        284, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2db9450
bool WMDStrike::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eWMDType;
    saveTo << kLocation0;
    return true;
}

// Linux XP2 RVA 0x2db94a0
bool WMDStrike::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> eWMDType;
    loadFrom >> kLocation0;
    return true;
}

// Linux XP2 RVA 0x2db94f0
bool WMDStrike::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    const Data::TypedVariant * pkWMD = kParameters.FindVariant(0xdc096efa);
    if (pkWMD) {
        eWMDType = GameCore::Types::GetIndex(static_cast<WMDTypes>(pkWMD->GetValue().m_iValue));
    } else {
        eWMDType = static_cast<WMDTypes>(-1);
    }
    SharedParameters::SingleLocation::Read(kParameters, 0x53777b05, 0x4a6c4a44, &kLocation0);
    return true;
}

// Linux XP2 RVA 0x2db95f0
bool WMDStrike::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    const ClassParameters * pkParameters = GetParameters(kNode.pkParameters.get());
    const WMDTypes eWMD = pkParameters->eWMDType;
    pkParameters = GetParameters(kNode.pkParameters.get());
    const PlotCoord kLocation = pkParameters->AsLocation();
    Combat::Manager::WMDStrikeInto(pkUnit, kLocation, eWMD);
    kCallerData.bDone = true;
    Game::Signals & kSignals = Context::Globals::GetGame()->GetSignals();
    const Map::Instance * pkMap = Context::Globals::GetMap();
    auto * pkSignal = &kSignals.OnUnitWMDStrike;
    const Map::Plot::Instance * pkPlot = pkMap->GetPlot(kLocation);
    pkSignal->Dispatch(pkUnit, pkPlot, eWMD);
    return false;
}

// Linux XP2 RVA 0x2db96a0
bool WMDStrike::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest,
    const Map::Plot::Instance *, bool bIsExclusionTest, ResultsType * pkResults) const {
    Context::Globals::GetGame()->GetSignals();
    if (!pkUnit) return false;
    if (!pkUnit->IsCombat()) return false;
    if (!Rules::Combat::Get().CanUseWMD(pkUnit, nullptr)) return false;
    if (!bIsExclusionTest) {
        const WMDTypes eWMD = kRequest.pkParameters
            ? GetParameters(kRequest.pkParameters.get())->eWMDType : static_cast<WMDTypes>(-1);
        if (eWMD == static_cast<WMDTypes>(-1)) return false;

        const PlayerTypes eOwner = pkUnit->GetOwner();
        if (eOwner == static_cast<PlayerTypes>(-1)) return false;
        const int iWeaponCount = Context::Globals::GetPlayer(eOwner).GetWMDs().GetWeaponCount(
            eWMD);
        if (iWeaponCount <= 0) {
            if (pkResults) {
                const auto text = Localization::Lookup("LOC_ACTION_PANEL_NO_AVAILABLE_WARHEADS");
                Reporting::AddString(*pkResults, 0x87150719, text);
            }
            return false;
        }
        if (!Rules::Combat::Get().CanDeployWMD(pkUnit, 0, nullptr)) {
            if (pkResults) {
                Reporting::AddString(*pkResults, 0x87150719, Localization::Lookup("LOC_ACTION_PANEL_UNIT_CANNOT_ATTACK_DUE_TO_DAMAGE"));
            }
            return false;
        }

        const Map::Instance * pkMap = Context::Globals::GetMap();
        const PlotCoord kSource = pkUnit->GetLocation();
        const Definition::WMD * pkWeapon = Definitions::GetWMDDefinitions().At(static_cast<uint>(eWMD));
        const int iBlastRadius = pkWeapon->GetBlastRadius();
        int iRange;
        if (static_cast<int>(pkUnit->GetDomain()) == 1) iRange = pkUnit->GetRange()
           ;
        else iRange = pkWeapon->GetICBMStrikeRange();
        const Map::Player::Visibility::Instance & kPlayerVis =
            Context::Globals::GetPlayerVisibility(eOwner);
        const PlotCoord & kTarget = GetParameters(kRequest.pkParameters.get())->AsLocation();
        kRequest.pkParameters->GetModifiers();

        if (!kTarget.IsValid()) {
            if (pkResults) {
                const int iMinDistance = iBlastRadius + 1;
                ::Types::Vector<uint, ::Types::LinearAlloc::DefaultInline<uint, 64, 51, 0>> aPlots;
                const auto canStrikeFcn = [&aPlots, pkMap, iRange, iMinDistance, &kSource, &kPlayerVis, eWMD](
                        const Map::Plot::Instance * pkPlot) {
                        if (!kPlayerVis.IsRevealed(pkPlot->GetLocation())) return;
                        const int iDistance = pkMap->GetPlotDistance(kSource, pkPlot->GetLocation());
                        if (iDistance > iRange || iDistance < iMinDistance) return;
                        if (!Rules::Combat::Get().CanWMDStrikePlot(kPlayerVis.GetPlayerID(),
                                eWMD, pkPlot)) return;
                        aPlots.push_back(pkPlot->GetIndex());
                    };
                pkMap->IterateNeighbors(kSource, iRange, canStrikeFcn);
                if (aPlots.size()) {
                    pkResults->SetVariant(0x7341ab55, &aPlots.front(), aPlots.size());
                    return true;
                }
                return false;
            } else {
                return true;
            }
        } else {
            const int iDistance = pkMap->GetPlotDistance(kSource, kTarget);
            if (iDistance <= iRange && iDistance > iBlastRadius) {
                if (kPlayerVis.IsRevealed(kTarget)) {
                    if (Rules::Combat::Get().CanWMDStrikePlot(kPlayerVis.GetPlayerID(), eWMD,
                            pkMap->GetPlot(kTarget))) return true;
                }
            }
        }
    } else {
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2db9550
AutoVariableString WMDStrike::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("WMD type: %d (%s), loc: %d, %d, uiModifiers: %u", static_cast<int>(eWMDType),
                   GameCore::Types::GetName(eWMDType), kLocation0.x, kLocation0.y, uiModifiers);
    return result;
}

// Linux XP2 RVA 0x2db9ad0
bool WMDStrike::MakeRequest(GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kTargetLocation, Request * pkRequest) {
    const auto * pkHandler = static_cast<const WMDStrike *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (pkHandler) {
        pkRequest->eOperation = pkHandler->GetType();
        pkRequest->pkParameters = pkHandler->MakeParameters();
        pkHandler->EditParameters(pkRequest->pkParameters.get())->SetAsLocation0(kTargetLocation);
        pkHandler->EditParameters(pkRequest->pkParameters.get())->eWMDType = eWMD;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2db93e0
WMDStrike * WMDStrike::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_WMDStrike.cpp"),
        34, 51, 0) WMDStrike();
}

// Linux XP2 RVA 0x2db95c0
WMDStrike::WMDStrike() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
