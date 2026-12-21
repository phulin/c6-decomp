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
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::City::Commands {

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

} // namespace GameCore::City::Commands
