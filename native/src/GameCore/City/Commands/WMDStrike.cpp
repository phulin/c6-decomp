#include "GameCore/City/Commands/WMDStrike.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Localization/Functions.hpp"
#include "Serialization/Enum.inl"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& location);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& location);
}

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x281f1b0
GameCore::City::Commands::WMDStrike * WMDStrike::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_WMDStrike.cpp",
        35, 51, 0) WMDStrike();
}

// Linux XP2 RVA 0x281fce0
WMDStrike::ClassParameters::ClassParameters() : eWMDType(WMDTypes::NO_WMD) {}

// Linux XP2 RVA 0x281f210
bool WMDStrike::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    Serialization::EnumToStream(saveTo, eWMDType);
    Serialization::operator<<(saveTo, kLocation0);
    Serialization::operator<<(saveTo, kLocation1);
    return true;
}

// Linux XP2 RVA 0x281f270
bool WMDStrike::ClassParameters::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    Serialization::EnumFromStream(loadFrom, eWMDType);
    Serialization::operator>>(loadFrom, kLocation0);
    Serialization::operator>>(loadFrom, kLocation1);
    return true;
}

// Linux XP2 RVA 0x281f3d0
bool WMDStrike::CanStart(const GameCore::City::Instance* pkCity,
                         const GameCore::District::Instance*, const Command& kRequest,
                         bool bIsExclusionTest, ResultsType* pkResults) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    bool bCanStart = false;
    if (parameters && pkCity) {
        const auto eOwner = pkCity->GetOwner();
        if (eOwner != PlayerTypes(-1)) {
            const auto kLocation0 = parameters->AsLocation0();
            const auto kLocation1 = parameters->AsLocation1();
            const auto eWMDType = parameters->eWMDType;
            const auto* pkMap = Context::Globals::GetMap();
            const auto& kVisibility = Context::Globals::GetPlayerVisibility(eOwner);
            const auto* pkPlot = pkMap->GetPlot(kLocation0);
            if (pkPlot) {
                const auto eImprovement = pkPlot->GetImprovementType();
                if (eImprovement != ImprovementTypes(-1) && !pkPlot->IsImprovementPillaged()) {
                    const auto* pkImprovement = Definitions::GetImprovementDefinitions().At(
                        static_cast<unsigned>(eImprovement));
                    if (!pkImprovement || pkImprovement->GetWeaponSlots()) {
                        if (bIsExclusionTest) {
                            bCanStart = true;
                        } else if (eWMDType != WMDTypes(-1)) {
                            const auto& kPlayer = Context::Globals::GetPlayer(eOwner);
                            if (kPlayer.GetWMDs().GetWeaponCount(eWMDType) <= 0) {
                                if (pkResults) {
                                    const auto text = Localization::Lookup(
                                        "LOC_ACTION_PANEL_NO_AVAILABLE_WARHEADS");
                                    Reporting::AddString(*pkResults, 0x87150719u, text);
                                }
                            } else {
                                const auto* pkWMD = Definitions::GetWMDDefinitions().At(
                                    static_cast<unsigned>(eWMDType));
                                const int iRange = pkWMD->GetICBMStrikeRange();
                                const int iBlastRadius = pkWMD->GetBlastRadius();
                                if (kLocation1.IsValid()) {
                                    const int iDistance = pkMap->GetPlotDistance(kLocation0, kLocation1);
                                    if (iDistance <= iRange && iDistance > iBlastRadius &&
                                        kVisibility.IsRevealed(kLocation1)) {
                                        bCanStart = Rules::Combat::Get().CanWMDStrikePlot(
                                            kVisibility.GetPlayerID(), eWMDType,
                                            pkMap->GetPlot(kLocation1));
                                    }
                                } else if (pkResults) {
                                    const int iMinimumDistance = iBlastRadius + 1;
                                    ::Types::Vector<unsigned,
                                        ::Types::LinearAlloc::DefaultInline<unsigned, 64u, 51u, 0u>> plots;
                                    // Linux XP2 RVA 0x281fb00
                                    const auto visit = [&plots, pkMap, iRange, iMinimumDistance,
                                                        &kLocation0, &kVisibility, eWMDType](
                                                           const GameCore::Map::Plot::Instance* plot) {
                                        const auto location = plot->GetLocation();
                                        if (!kVisibility.IsRevealed(location)) return;
                                        const int distance = pkMap->GetPlotDistance(kLocation0, location);
                                        if (distance > iRange || distance < iMinimumDistance) return;
                                        if (Rules::Combat::Get().CanWMDStrikePlot(
                                                kVisibility.GetPlayerID(), eWMDType, plot))
                                            plots.push_back(plot->GetIndex());
                                    };
                                    pkMap->IterateNeighbors(kLocation0,
                                        static_cast<unsigned>(iRange), visit);
                                    if (plots.size() > 0)
                                        pkResults->SetVariant(0x7341ab55u, &plots.front(), plots.size());
                                    bCanStart = plots.size() > 0;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bCanStart;
}

// Linux XP2 RVA 0x281f7b0
void WMDStrike::Start(GameCore::City::Instance* pkCity, GameCore::District::Instance* pkDistrict,
                      const Command& kRequest) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    if (parameters && pkCity) {
        auto* pkLaunchDistrict = &pkCity->EditDistrict();
        const auto kLocation1 = parameters->AsLocation1();
        const auto eWMDType = parameters->eWMDType;
        if (parameters->AsLocation0().IsValid() && kLocation1.IsValid() &&
            eWMDType != WMDTypes(-1)) {
            const auto kLocation0 = parameters->AsLocation0();
            GameCore::Combat::Manager::WMDStrikeInto(
                pkLaunchDistrict, kLocation0, kLocation1, eWMDType);
            BaseHandler::Start(pkCity, pkLaunchDistrict, kRequest);
            auto* pkGame = Context::Globals::GetGame();
            auto& kSignals = pkGame->GetSignals();
            const auto* pkMap = Context::Globals::GetMap();
            kSignals.OnCityWMDStrike.Dispatch(pkCity, pkMap->GetPlot(kLocation1), eWMDType);
        }
    }
}

// Linux XP2 RVA 0x281f180
void WMDStrike::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281f1f0
WMDStrike::WMDStrike() {
    m_uiCommandTypeHash = Types::WMD_STRIKE;
}

// Linux XP2 RVA 0x281f8c0
SharedParameters::InstanceRef WMDStrike::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_WMDStrike.cpp",
        256, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281fdd0
bool WMDStrike::UpdatesEndTurnBlockingState() const {
    return false;
}

// Linux XP2 RVA 0x281fde0
WMDStrike::ClassParameters* WMDStrike::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281fdf0
const WMDStrike::ClassParameters* WMDStrike::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281f940
void WMDStrike::SetParameters(const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->SetAsLocation(kLocation);
}

// Linux XP2 RVA 0x281f2d0
bool WMDStrike::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    const bool first = SharedParameters::SingleLocation::Read(parameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
    const bool second = SharedParameters::SingleLocation::Read(parameters, 0x24704b93u, 0x3d6b7ad2u, &kLocation1);
    const bool success = first && second;
    if (const auto* type = parameters.FindVariant(0xa7c79e07u))
        eWMDType = static_cast<WMDTypes>(type->GetValue().m_iValue);
    return success;
}

} // namespace GameCore::City::Commands
