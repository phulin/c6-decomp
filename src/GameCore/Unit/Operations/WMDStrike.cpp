#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Message/Signal.inl"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/WMDStrike.cpp.h"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2db93b0
void WMDStrike::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db93e0
WMDStrike * WMDStrike::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WMDStrike.cpp",
        34, 51, 0) WMDStrike();
}

// Linux XP2 RVA 0x2db95c0
WMDStrike::WMDStrike() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db9bc0
SharedParameters::InstanceRef WMDStrike::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WMDStrike.cpp",
        284, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2db9f90
WMDStrike::ClassParameters * WMDStrike::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2db9fa0
const WMDStrike::ClassParameters * WMDStrike::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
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
                const auto text = Localization::Lookup("LOC_ACTION_PANEL_UNIT_CANNOT_ATTACK_DUE_TO_DAMAGE");
                Reporting::AddString(*pkResults, 0x87150719, text);
            }
            return false;
        }

        const Map::Instance * pkMap = Context::Globals::GetMap();
        const PlotCoord kSource = pkUnit->GetLocation();
        const Definition::WMD * pkWeapon = Definitions::GetWMDDefinitions().At(static_cast<uint>(eWMD));
        const int iBlastRadius = pkWeapon->GetBlastRadius();
        const int iRange = static_cast<int>(pkUnit->GetDomain()) == 1
            ? pkUnit->GetRange()
            : pkWeapon->GetICBMStrikeRange();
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

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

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

} // namespace GameCore::Unit::Operations
