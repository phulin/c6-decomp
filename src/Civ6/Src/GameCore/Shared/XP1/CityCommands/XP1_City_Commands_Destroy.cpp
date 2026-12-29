#include "Civ6/Src/GameCore/Shared/XP1/CityCommands/XP1_City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/City/Commands/XP1/Destroy.cpp.h"

namespace GameCore::City::Commands::XP1 {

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
