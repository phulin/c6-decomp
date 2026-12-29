#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_WMDStrike.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/City/Commands/WMDStrike.cpp.h"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& location);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& location);
}

namespace GameCore::City::Commands {

static const int CurrentVersion_GameCore_City_Commands_WMDStrike = 1;

// Linux XP2 RVA 0x281fce0
WMDStrike::ClassParameters::ClassParameters() : eWMDType(WMDTypes::NO_WMD) {}

// Linux XP2 RVA 0x281f210
bool WMDStrike::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion_GameCore_City_Commands_WMDStrike;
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
    if (pkCity && parameters) {
        const auto eOwner = pkCity->GetOwner();
        if (eOwner == PlayerTypes(-1)) return false;

        const auto kLocation0 = parameters->AsLocation0();
        const auto kLocation1 = parameters->AsLocation1();
        const auto eWMDType = parameters->eWMDType;
        const auto* pkMap = Context::Globals::GetMap();
        const auto& kVisibility = Context::Globals::GetPlayerVisibility(eOwner);
        const auto* pkPlot = pkMap->GetPlot(kLocation0);
        if (!pkPlot) return false;
        const auto eImprovement = pkPlot->GetImprovementType();
        if (eImprovement == ImprovementTypes(-1)) return false;
        if (pkPlot->IsImprovementPillaged()) {
            return false;
        } else {
            const auto* const pkImprovement = Definitions::GetImprovementDefinitions().At(
                static_cast<unsigned>(eImprovement));
            if (pkImprovement) {
                if (pkImprovement->GetWeaponSlots() == 0) return false;
            }
        }
        if (bIsExclusionTest) return true;
        if (eWMDType == WMDTypes(-1)) return false;

        const auto& pkWMDs = Context::Globals::GetPlayer(eOwner).GetWMDs();
        if (pkWMDs.GetWeaponCount(eWMDType) <= 0) {
            if (pkResults) {
                const auto text = Localization::Lookup("LOC_ACTION_PANEL_NO_AVAILABLE_WARHEADS");
                Reporting::AddString(*pkResults, 0x87150719u, text);
            }
            return false;
        }

        const auto* pkWMD = Definitions::GetWMDDefinitions().At(
            static_cast<unsigned>(eWMDType));
        const int iRange = pkWMD->GetICBMStrikeRange();
        const int iBlastRadius = pkWMD->GetBlastRadius();
        if (!kLocation1.IsValid()) {
            if (pkResults) {
                const int iMinimumDistance = iBlastRadius + 1;
                ::Types::Vector<unsigned,
                    ::Types::LinearAlloc::DefaultInline<unsigned, 64u, 51u, 0u>> plots;
                // Linux XP2 RVA 0x281fb00
                const auto visit = [&plots, pkMap, iRange, iMinimumDistance,
                                    &kLocation0, &kVisibility, eWMDType](
                                       const GameCore::Map::Plot::Instance* plot) {
                    if (!kVisibility.IsRevealed(plot->GetLocation())) return;
                    const int distance = pkMap->GetPlotDistance(kLocation0, plot->GetLocation());
                    if (distance > iRange || distance < iMinimumDistance) return;
                    if (Rules::Combat::Get().CanWMDStrikePlot(
                            kVisibility.GetPlayerID(), eWMDType, plot))
                        plots.push_back(plot->GetIndex());
                };
                pkMap->IterateNeighbors(kLocation0,
                    static_cast<unsigned>(iRange), visit);
                if (plots.size() > 0) {
                    pkResults->SetVariant(0x7341ab55u, &plots.front(), plots.size());
                    return plots.size() > 0;
                }
                return false;
            }
        } else {
            const int iDistance = pkMap->GetPlotDistance(kLocation0, kLocation1);
            if (iDistance <= iRange && iDistance > iBlastRadius) {
                if (kVisibility.IsRevealed(kLocation1)) {
                    if (Rules::Combat::Get().CanWMDStrikePlot(kVisibility.GetPlayerID(), eWMDType,
                                                              pkMap->GetPlot(kLocation1)))
                        return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x281f7b0
void WMDStrike::Start(GameCore::City::Instance* pkCity, GameCore::District::Instance* pkDistrict,
                      const Command& kRequest) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    if (pkCity && parameters) {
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

// Linux XP2 RVA 0x281f8c0
SharedParameters::InstanceRef WMDStrike::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_CITY_COMMANDS("City_Commands_WMDStrike.cpp"),
        256, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281fdd0
bool WMDStrike::UpdatesEndTurnBlockingState() const {
    return false;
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
    if (const auto* type = parameters.FindVariant(0xa7c79e07u))
        eWMDType = static_cast<WMDTypes>(type->GetValue().m_iValue);
    return (first && second);
}

// Linux XP2 RVA 0x281f340
AutoVariableString WMDStrike::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u, eWMDType: %s (%d), srcX: %d, srcY: %d, destX: %d, destY: %d",
        uiModifiers, GameCore::Types::GetName(eWMDType), static_cast<int>(eWMDType),
        kLocation0.x, kLocation0.y, kLocation1.x, kLocation1.y);
    return result;
}

} // namespace GameCore::City::Commands
