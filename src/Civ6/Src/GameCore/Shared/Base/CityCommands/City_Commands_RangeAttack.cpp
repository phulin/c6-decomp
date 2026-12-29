#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityCommands.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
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
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& readFrom);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& writeTo);
}

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x281dda0
void RangeAttack::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281e470
SharedParameters::InstanceRef RangeAttack::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_CITY_COMMANDS("City_Commands_RangeAttack.cpp"),
        197, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281e800
bool RangeAttack::UpdatesEndTurnBlockingState() const {
    return true;
}

// Linux XP2 RVA 0x281e4f0
void RangeAttack::SetParameters(const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->SetAsLocation(kLocation);
}

// Linux XP2 RVA 0x281e510
bool RangeAttack::MakeRequest(const GameCore::PlotCoord& kLocation, Request* pkRequest) {
    const auto* handler = static_cast<const RangeAttack*>(Manager::Get().GetHandlerFromHash(Types::RANGE_ATTACK));
    if (handler) {
        pkRequest->eCommand = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        pkRequest->iFlags = 0;
        handler->SetParameters(kLocation, pkRequest->pkParameters.get());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x281deb0
bool RangeAttack::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    SharedParameters::SingleLocation::Read(parameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
    return true;
}

// Linux XP2 RVA 0x281de30
bool RangeAttack::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << kLocation0;
    return true;
}

// Linux XP2 RVA 0x281de70
bool RangeAttack::ClassParameters::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> kLocation0;
    return true;
}

// Linux XP2 RVA 0x281df30
bool RangeAttack::CanStart(const GameCore::City::Instance* city,
                           const GameCore::District::Instance* district,
                           const Command& request, bool,
                           ResultsType* results) {
    const auto* parameters = GetParameters(request.pkParameters.get());
    if (city && parameters) {
        if (!district) district = &city->GetDistrict();
        const bool hasRemainingAttacks = district->HasRemainingAttacks();
        if (district->GetAttackStrength(false) > GameCore::FixedPoint(0) &&
            hasRemainingAttacks && !district->IsPillaged() && district->IsComplete()) {
            const auto* map = Context::Globals::GetMap();
            const GameCore::PlotCoord origin = district->GetLocation();
            const auto owner = district->GetOwner();
            const int range = district->GetAttackRange();
            Context::Globals::GetPlayerVisibility(owner);
            const GameCore::PlotCoord destination = parameters->AsLocation();
            if (!destination.IsValid()) {
                GameCore::Unit::Sight::PlotArray plots;
                plots.reserve(64);
                GameCore::Unit::Sight::Manager::GetSightPlots(owner, range, origin.x, origin.y,
                                                              false, false, plots);
                if (plots.size() > 0) {
                    if (results) {
                        bool any = false;
                        ::Types::Vector<unsigned int,
                            ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> plotIndices;
                        ::Types::Vector<unsigned int,
                            ::Types::LinearAlloc::DefaultInline<unsigned int, 64, 51, 0>> attackTypes;
                        plotIndices.reserve(plots.size());
                        attackTypes.reserve(plots.size());
                        for (GameCore::Unit::Sight::PlotArray::const_iterator entry = plots.begin(); entry != plots.end(); ++entry) {
                            const auto* plot = map->GetPlot(entry->m_uiIndex);
                            if (map->GetPlotDistance(origin, plot->GetLocation()) <= range) {
                                plotIndices.push_back(static_cast<unsigned int>(plot->GetIndex()));
                                unsigned modifier = 0;
                                if (GameCore::Combat::Manager::TestRangedAttackInto(district, plot->GetLocation())) {
                                    modifier = 0x34fec04du;
                                    any = true;
                                }
                                attackTypes.push_back(static_cast<unsigned>(modifier));
                            }
                        }

                        if (plotIndices.size() > 0) {
                            results->SetVariant(0x7341ab55u, &plotIndices.front(), plotIndices.size());
                            results->SetVariant(0x257d8b5fu, &attackTypes.front(), attackTypes.size());
                            return any;
                        }
                    } else {
                        for (GameCore::Unit::Sight::PlotArray::const_iterator entry = plots.begin(); entry != plots.end(); ++entry) {
                            const auto* plot = map->GetPlot(entry->m_uiIndex);
                            if (map->GetPlotDistance(origin, plot->GetLocation()) <= range) {
                                if (GameCore::Combat::Manager::TestRangedAttackInto(district, plot->GetLocation()))
                                    return true;
                            }
                        }
                    }
                }
            } else {
                if (map->GetPlotDistance(origin, destination) <= range) {
                    if (GameCore::Unit::Sight::Manager::CanSeePlot(nullptr, owner, range, origin, destination)) {
                        if (GameCore::Combat::Manager::TestRangedAttackInto(district, destination))
                            return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x281e3d0
void RangeAttack::Start(GameCore::City::Instance* city,
                        GameCore::District::Instance* district,
                        const Command& request) {
    const auto* parameters = GetParameters(request.pkParameters.get());
    if (!city || !parameters) return;

    if (!district) district = &city->EditDistrict();
    if (parameters->AsLocation().IsValid())
        GameCore::Combat::Manager::RangedAttackInto(district, parameters->AsLocation());
    BaseHandler::Start(city, district, request);
}

// Linux XP2 RVA 0x281ded0
AutoVariableString RangeAttack::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u, x: %d, y: %d",
        uiModifiers, kLocation0.x, kLocation0.y);
    return result;
}

// Linux XP2 RVA 0x281ddd0
GameCore::City::Commands::RangeAttack * RangeAttack::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_CITY_COMMANDS("City_Commands_RangeAttack.cpp"),
        25, 51, 0) RangeAttack();
}

// Linux XP2 RVA 0x281de10
RangeAttack::RangeAttack() noexcept {
    m_uiCommandTypeHash = Types::RANGE_ATTACK;
}

} // namespace GameCore::City::Commands
