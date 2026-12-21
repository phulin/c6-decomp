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
    if (!pkUnit || !pkUnit->IsCombat()) return false;
    const bool bCanUseWMD = Rules::Combat::Get().CanUseWMD(pkUnit, nullptr);
    if (bCanUseWMD && !bIsExclusionTest) {
        const ClassParameters * pkParameters = GetParameters(kRequest.pkParameters.get());
        if (!pkParameters) return false;
        const int iWMD = static_cast<int>(pkParameters->eWMDType);
        if (iWMD == -1) return false;

        const PlayerTypes eOwner = pkUnit->GetOwner();
        if (eOwner == static_cast<PlayerTypes>(-1)) return false;
        const int iWeaponCount = Context::Globals::GetPlayer(eOwner).GetWMDs().GetWeaponCount(
            static_cast<WMDTypes>(iWMD));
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
        const Definition::WMD * pkWeapon = Definitions::GetWMDDefinitions().At(static_cast<uint>(iWMD));
        const int iBlastRadius = pkWeapon->GetBlastRadius();
        const int iRange = static_cast<int>(pkUnit->GetDomain()) == 1
            ? pkUnit->GetRange()
            : pkWeapon->GetICBMStrikeRange();
        const Map::Player::Visibility::Instance * pkVisibility = &Context::Globals::GetPlayerVisibility(eOwner);
        pkParameters = GetParameters(kRequest.pkParameters.get());
        const PlotCoord kTarget = pkParameters->AsLocation();
        kRequest.pkParameters->GetModifiers();

        if (kTarget.IsValid()) {
            const int iDistance = pkMap->GetPlotDistance(kSource, kTarget);
            if (iDistance > iRange || iDistance <= iBlastRadius) return false;
            if (!pkVisibility->IsRevealed(kTarget)) return false;
            Rules::Combat::Instance & kCombatRules = Rules::Combat::Get();
            const PlayerTypes eAttacker = pkVisibility->GetPlayerID();
            const Map::Plot::Instance * pkPlot = pkMap->GetPlot(kTarget);
            if (!kCombatRules.CanWMDStrikePlot(eAttacker, static_cast<WMDTypes>(iWMD), pkPlot)) return false;
            return true;
        }
        if (!pkResults) return false;

        ::Types::Vector<uint, ::Types::LinearAlloc::DefaultInline<uint, 64, 51, 0>> aPlots;
        const int iMinDistance = iBlastRadius + 1;
        pkMap->IterateNeighbors(kSource, iRange,
            [&aPlots, pkMap, iRange, iMinDistance, &kSource, pkVisibility, iWMD](
                const Map::Plot::Instance * pkPlot) {
                const PlotCoord kLocation = pkPlot->GetLocation();
                if (!pkVisibility->IsRevealed(kLocation)) return;
                const PlotCoord kPlotLocation = pkPlot->GetLocation();
                const int iDistance = pkMap->GetPlotDistance(kSource, kPlotLocation);
                if (iDistance > iRange || iDistance < iMinDistance) return;
                if (!Rules::Combat::Get().CanWMDStrikePlot(pkVisibility->GetPlayerID(),
                        static_cast<WMDTypes>(iWMD), pkPlot)) return;
                aPlots.push_back(pkPlot->GetIndex());
            });
        if (aPlots.size()) {
            pkResults->SetVariant(0x7341ab55, &aPlots.front(), aPlots.size());
            return true;
        }
        return false;
    }
    return bCanUseWMD;
}

} // namespace GameCore::Unit::Operations
