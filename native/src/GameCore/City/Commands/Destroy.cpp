#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x2819b20
GameCore::City::Commands::Destroy * Destroy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.cpp",
        25, 51, 0) Destroy();
}

// Linux XP2 RVA 0x281a4a0
Destroy::ClassParameters::ClassParameters() : eDirective(0) {}

// Linux XP2 RVA 0x2819af0
void Destroy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2819b60
Destroy::Destroy() {
    m_uiCommandTypeHash = Types::DESTROY;
}

// Linux XP2 RVA 0x2819cc0
bool Destroy::CanStart(const GameCore::City::Instance* pkCity, const GameCore::District::Instance* pkDistrict, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return true;
}

// Linux XP2 RVA 0x281a160
SharedParameters::InstanceRef Destroy::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.cpp",
        200, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x281a570
bool Destroy::UpdatesEndTurnBlockingState() const {
    return true;
}

// Linux XP2 RVA 0x281a580
Destroy::ClassParameters* Destroy::EditParameters(SharedParameters::Instance* pkParameters) const {
    return static_cast<ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281a590
const Destroy::ClassParameters* Destroy::GetParameters(const SharedParameters::Instance* pkParameters) const {
    return static_cast<const ClassParameters*>(pkParameters);
}

// Linux XP2 RVA 0x281a1e0
void Destroy::SetParameters(Destroy::DirectiveTypes directive, SharedParameters::Instance* pkParameters) const {
    auto* parameters = EditParameters(pkParameters);
    parameters->eDirective = static_cast<uint>(directive);
}

// Linux XP2 RVA 0x281a200
bool Destroy::MakeRequest(Destroy::DirectiveTypes directive, Request* pkRequest) {
    const auto* handler = static_cast<const Destroy*>(Manager::Get().GetHandlerFromHash(Types::DESTROY));
    if (!handler) return false;
    pkRequest->eCommand = handler->GetType();
    pkRequest->pkParameters = handler->MakeParameters();
    handler->SetParameters(directive, pkRequest->pkParameters.get());
    return true;
}

} // namespace GameCore::City::Commands
