#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/Types/TypeHash.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/City/Commands/Destroy.cpp.h"

namespace GameCore::City::Commands {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2819b20
GameCore::City::Commands::Destroy * Destroy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.cpp",
        25, 51, 0) Destroy();
}

// Linux XP2 RVA 0x281a4a0
Destroy::ClassParameters::ClassParameters() : eDirective(0) {}

// Linux XP2 RVA 0x2819b80
bool Destroy::ClassParameters::Write(Serialization::OStream& saveTo) const {
    saveTo << CurrentVersion;
    saveTo << uiModifiers;
    saveTo << eDirective;
    return true;
}

// Linux XP2 RVA 0x2819bc0
bool Destroy::ClassParameters::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> eDirective;
    return true;
}

// Linux XP2 RVA 0x2819c00
bool Destroy::ClassParameters::Read(const ::Data::TypedVariantMap& parameters) {
    eDirective = 0;
    if (const auto* directive = parameters.FindVariant(0xc65a8ea6u)) {
        eDirective = static_cast<uint>(*directive);
    } else if (const auto* directive = parameters.FindVariant(0x7d835547u)) {
        eDirective = GameCore::Utilities::GetNumberOrHash(directive);
    }
    return true;
}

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

// Linux XP2 RVA 0x2819cd0
void Destroy::Start(GameCore::City::Instance* pkCity, GameCore::District::Instance* pkDistrict, const Command& kRequest) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    if (!parameters) return;

    pkCity->SetJustConqueredFrom(GameCore::PlayerTypes(-1));
    BaseHandler::Start(pkCity, pkDistrict, kRequest);
    auto& player = GameCore::Context::Globals::GetPlayer(pkCity->GetOwner());
    const uint directive = parameters->eDirective;

    switch (directive) {
    case 0:
    case 0x648b5609u: {
        auto* city = GameCore::City::Manager::Transfer(
            pkCity, pkCity->GetOriginalOwner(), GameCore::CityTransferTypes::BY_LIBERATION);
        if (GameCore::Context::Globals::GetPlayer(city->GetOriginalOwner()).IsMajor()) {
            player.EditDiplomacy().ExpelFromTerritory(
                city->GetOriginalOwner(), GameCore::Player::Diplomacy::ExpelReason::LIBERATION, nullptr);
        } else {
            const GameCore::PlotCoord location(city->GetLocation());
            player.EditDiplomacy().ExpelFromTile(
                GameCore::Player::Diplomacy::ExpelReason::LIBERATION, location, nullptr);
        }
        city->SetOwnerBeforeOccupation(city->GetOriginalOwner());
        city->SetOccupied(false);
        player.EditDiplomacy().ChangeNumCitiesLiberated(city->GetOriginalOwner(), 1);
        GameCore::Context::Globals::GetGame()->GetSignals().OnCityLiberated.Dispatch(player.GetID(), city);
        GameCore::Reporting::Event::Send(0x29115d4au, city->GetComponentID());
        return;
    }
    case 1:
    case 0x33ada40cu: {
        auto* city = GameCore::City::Manager::Transfer(
            pkCity, pkCity->GetOwnerBeforeOccupation(), GameCore::CityTransferTypes::BY_LIBERATION);
        if (GameCore::Context::Globals::GetPlayer(city->GetOwnerBeforeOccupation()).IsMajor()) {
            player.EditDiplomacy().ExpelFromTerritory(
                city->GetOwnerBeforeOccupation(), GameCore::Player::Diplomacy::ExpelReason::LIBERATION, nullptr);
        } else {
            const GameCore::PlotCoord location(city->GetLocation());
            player.EditDiplomacy().ExpelFromTile(
                GameCore::Player::Diplomacy::ExpelReason::LIBERATION, location, nullptr);
        }
        city->SetOwnerBeforeOccupation(city->GetOwnerBeforeOccupation());
        city->SetOccupied(false);
        player.EditDiplomacy().ChangeNumCitiesLiberated(city->GetOwnerBeforeOccupation(), 1);
        GameCore::Context::Globals::GetGame()->GetSignals().OnCityLiberated.Dispatch(player.GetID(), city);
        GameCore::Reporting::Event::Send(0x29115d4au, city->GetComponentID());
        return;
    }
    case 2:
    case 0x029a5a40u: {
        if (pkCity->GetLastTransferType() == GameCore::CityTransferTypes::BY_GIFT) return;
        if (GameCore::Context::Globals::GetPlayer(pkCity->GetOwnerBeforeOccupation()).IsAlive() ||
            GameCore::Context::Globals::GetParameters()->COMBAT_CITIES_OCCUPIED_FOREVER()) {
            pkCity->SetOccupied(player.GetDiplomacy().IsAtWarWith(pkCity->GetOwnerBeforeOccupation()));
            GameCore::Context::Globals::EditPlayer(pkCity->GetOwner()).EditDiplomacy().SetOccupyingOriginalCity(
                pkCity->GetOwnerBeforeOccupation(), true);
            GameCore::Context::Globals::EditGame()->GetSignals().OnCityOccupied.Dispatch(
                pkCity->GetOwnerBeforeOccupation(), pkCity);
        } else {
            GameCore::Context::Globals::GetGame()->GetSignals().OnLastCityOccupied.Dispatch(
                pkCity->GetOwnerBeforeOccupation(), pkCity);
        }
        player.EditDiplomacy().ExpelForeignUnitsFromTerritory(GameCore::Player::Diplomacy::ExpelReason::TRANSFER);
        return;
    }
    case 3:
    case 0x880500fcu:
        player.EditDiplomacy().ChangeNumCitiesRazed(pkCity->GetOwnerBeforeOccupation(), 1);
        GameCore::Context::Globals::GetGame()->GetSignals().OnCityRazed.Dispatch(
            pkCity->GetOwnerBeforeOccupation(), pkCity);
        GameCore::City::Manager::Destroy(pkCity, false);
        return;
    default:
        return;
    }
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
    if (handler) {
        pkRequest->eCommand = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->SetParameters(directive, pkRequest->pkParameters.get());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2819c60
AutoVariableString Destroy::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u, eDirective: %u",
        uiModifiers, eDirective);
    return result;
}

} // namespace GameCore::City::Commands
