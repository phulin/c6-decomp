#include "GameCore/City/Commands/XP1/Destroy.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/City/Commands/XP1/Destroy.cpp.h"

namespace GameCore::City::Commands::XP1 {

// Linux XP2 RVA 0x281ff30
GameCore::City::Commands::XP1::Destroy * Destroy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/CityCommands/XP1_City_Commands_Destroy.cpp",
        27, 51, 0) Destroy();
}


// Linux XP2 RVA 0x281ff00
void Destroy::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x281ffc0
bool Destroy::CanStart(const GameCore::City::Instance* pkCity,
                       const GameCore::District::Instance*,
                       const GameCore::City::Commands::Command& kRequest,
                       bool,
                       GameCore::City::Commands::ResultsType*) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    if (!pkCity || !parameters || parameters->eDirective != 4) return true;
    if (pkCity->GetJustRebelledFrom() == GameCore::PlayerTypes(-1)) return false;

    const auto& freeCityIDs = GameCore::Player::Manager::GetInstance().GetAliveFreeCityIDs();
    auto city = freeCityIDs.begin();
    if (city != freeCityIDs.end()) return *city != GameCore::PlayerTypes(-1);
    return false;
}

// Linux XP2 RVA 0x2820030
void Destroy::Start(GameCore::City::Instance* pkCity,
                    GameCore::District::Instance* pkDistrict,
                    const GameCore::City::Commands::Command& kRequest) {
    const auto* parameters = GetParameters(kRequest.pkParameters.get());
    if (!parameters) return;

    pkCity->SetJustConqueredFrom(GameCore::PlayerTypes(-1));
    pkCity->SetJustRebelledFrom(GameCore::PlayerTypes(-1));
    BaseHandler::Start(pkCity, pkDistrict, kRequest);

    const GameCore::PlayerTypes owner = pkCity->GetOwner();
    auto& player = GameCore::Context::Globals::GetPlayer(owner);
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
        city->SetLiberator(player.GetID());
        city->SetOccupied(false);
        player.EditDiplomacy().ChangeNumCitiesLiberated(city->GetOriginalOwner(), 1);
        GameCore::Context::Globals::GetGame()->GetSignals().OnCityLiberated.Dispatch(player.GetID(), city);
        GameCore::Reporting::Event::Send(
            0x29115d4au, city->GetComponentID());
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
        city->SetLiberator(player.GetID());
        city->SetOccupied(false);
        player.EditDiplomacy().ChangeNumCitiesLiberated(city->GetOwnerBeforeOccupation(), 1);
        GameCore::Context::Globals::GetGame()->GetSignals().OnCityLiberated.Dispatch(player.GetID(), city);
        GameCore::Reporting::Event::Send(
            0x29115d4au, city->GetComponentID());
        return;
    }
    case 2:
    case 0x029a5a40u: {
        if (pkCity->GetLastTransferType() == GameCore::CityTransferTypes::BY_GIFT ||
            pkCity->GetLastTransferType() == GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY) {
            if (pkCity->GetLastTransferType() == GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY) {
                pkCity->EditCulturalIdentity().ResetAccumulatedIdentity();
                GameCore::Context::Globals::GetGame()->GetSignals().OnDisloyalCityKept.Dispatch(
                    pkCity->GetOwner(), pkCity);
            }
        } else {
            const auto previousOwner = pkCity->GetOwnerBeforeOccupation();
            auto& previousPlayer = GameCore::Context::Globals::GetPlayer(previousOwner);
            if ((previousPlayer.IsAlive() && !previousPlayer.IsFreeCities()) ||
                GameCore::Context::Globals::GetParameters()->COMBAT_CITIES_OCCUPIED_FOREVER()) {
                pkCity->SetOccupied(player.GetDiplomacy().IsAtWarWith(pkCity->GetOwnerBeforeOccupation()));
                GameCore::Context::Globals::EditPlayer(pkCity->GetOwner()).EditDiplomacy().SetOccupyingOriginalCity(
                    pkCity->GetOwnerBeforeOccupation(), true);
                GameCore::Context::Globals::GetGame()->GetSignals().OnCityOccupied.Dispatch(
                    pkCity->GetOwnerBeforeOccupation(), pkCity);
            } else {
                GameCore::Context::Globals::GetGame()->GetSignals().OnLastCityOccupied.Dispatch(
                    pkCity->GetOwnerBeforeOccupation(), pkCity);
            }
            player.EditDiplomacy().ExpelForeignUnitsFromTerritory(
                GameCore::Player::Diplomacy::ExpelReason::TRANSFER);
        }
        pkCity->EditCulturalIdentity().DoCityKept();
        return;
    }
    case 3:
    case 0x880500fcu:
        player.EditDiplomacy().ChangeNumCitiesRazed(pkCity->GetOwnerBeforeOccupation(), 1);
        GameCore::Context::Globals::GetGame()->GetSignals().OnCityRazed.Dispatch(
            pkCity->GetOwnerBeforeOccupation(), pkCity);
        GameCore::City::Manager::Destroy(pkCity, false);
        return;
    case 4:
    case 0xaac25ec0u: {
        const auto& freeCityIDs = GameCore::Player::Manager::GetInstance().GetAliveFreeCityIDs();
        auto cityID = freeCityIDs.begin();
        if (cityID == freeCityIDs.end() || *cityID == GameCore::PlayerTypes(-1)) return;
        auto* city = GameCore::City::Manager::Transfer(
            pkCity, *cityID, GameCore::CityTransferTypes::BY_GIFT);
        city->EditCulturalIdentity().DoRejectedByPlayer(owner);
        const GameCore::PlotCoord location(city->GetLocation());
        return;
    }
    default:
        return;
    }
}

} // namespace GameCore::City::Commands::XP1

namespace GameCore::City::Commands::XP1 {
Destroy::Destroy() = default;
}
