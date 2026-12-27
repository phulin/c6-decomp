#include "FixedPointT.inl"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Unit/Sight/PlotArray.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/City/Commands/RangeAttack.cpp.h"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& readFrom);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& writeTo);
}

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x281ddd0
GameCore::City::Commands::RangeAttack * RangeAttack::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.cpp",
        25, 51, 0) RangeAttack();
}

// Linux XP2 RVA 0x281e720
RangeAttack::ClassParameters::ClassParameters() {}

// Linux XP2 RVA 0x281dda0
void RangeAttack::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281de10
RangeAttack::RangeAttack() noexcept {
    m_uiCommandTypeHash = Types::RANGE_ATTACK;
}

// Linux XP2 RVA 0x281e470
SharedParameters::InstanceRef RangeAttack::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.cpp",
        197, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281e800
bool RangeAttack::UpdatesEndTurnBlockingState() const {
    return true;
}

// Linux XP2 RVA 0x281e810
RangeAttack::ClassParameters* RangeAttack::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281e820
const RangeAttack::ClassParameters* RangeAttack::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281e4f0
void RangeAttack::SetParameters(const GameCore::PlotCoord& kLocation, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->SetAsLocation(kLocation);
}

// Linux XP2 RVA 0x281e510
bool RangeAttack::MakeRequest(const GameCore::PlotCoord& kLocation, Request* pkRequest) {
    const auto* handler = static_cast<const RangeAttack*>(Manager::Get().GetHandlerFromHash(Types::RANGE_ATTACK));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    pkRequest->iFlags = 0;
    handler->SetParameters(kLocation, pkRequest->pkParameters.get());
    return true;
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

} // namespace GameCore::City::Commands
