#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/UnitCommand.hpp"
#include "GameCore/Messages/UnitOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Cache/Unit/Manager.hpp"
#include "au/GameCore/Cache/Unit/Manager.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2806020
bool Manager::CanStartOperation(const GameCore::Player::ComponentID& kUnit,
                                GameCore::Unit::Operations::Types::TypeHash eOperation,
                                const GameCore::Cache::Map::Plot::Instance* pkPlot,
                                const ::Data::TypedVariantMap& kParameters,
                                bool bIsExclusionTest,
                                ::Data::TypedVariantMap* pkResults) {
    bool bResult = false;
    if (static_cast<unsigned int>(kUnit.GetOwner()) < 64) {
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
        const GameCore::Player::Instance& kPlayer =
            GameCore::Context::Globals::GetPlayer(kUnit.GetOwner());
        const GameCore::Unit::Instance* pkUnit = kPlayer.GetUnits().Find(kUnit.GetID());
        if (pkUnit) {
            GameCore::Unit::Operations::Request kRequest;
            if (GameCore::Unit::Operations::Manager::Get().MakeRequest(
                    eOperation, kParameters, &kRequest)) {
                if (pkPlot) {
                    const GameCore::Map::Instance* pkMap = GameCore::Context::Globals::GetMap();
                    bResult = GameCore::Unit::Operations::Manager::Get().CanStart(
                        pkUnit, kRequest, pkMap->GetPlot(pkPlot->GetLocation()),
                        bIsExclusionTest, pkResults);
                } else {
                    bResult = GameCore::Unit::Operations::Manager::Get().CanStart(
                        pkUnit, kRequest, nullptr, bIsExclusionTest, pkResults);
                }
            }
        }
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    }
    return bResult;
}

// Linux XP2 RVA 0x28061a0
void Manager::RequestOperation(const GameCore::Player::ComponentID& kUnit,
                               GameCore::Unit::Operations::Types::TypeHash eOperation,
                               const ::Data::TypedVariantMap& kParameters) {
    if (static_cast<unsigned int>(kUnit.GetOwner()) >= 64) return;
    const GameCore::Cache::Player::Instance& kPlayer =
        GameCore::Cache::Player::Manager::GetInstance().GetPlayer(kUnit.GetOwner());
    if (!kPlayer.IsTurnActive()) return;

    GameCore::Unit::Operations::Request kRequest;
    if (!GameCore::Unit::Operations::Manager::Get().MakeRequest(
            eOperation, kParameters, &kRequest)) return;
    GameCore::Messages::UnitOperation kMsg;
    kMsg.Init(kUnit, kRequest, GameCore::Unit::Operations::USE_REQUEST);
    GameCore::Messages::Manager::BroadcastMessage(kMsg);
}

// Linux XP2 RVA 0x2806280
bool Manager::CanStartCommand(const GameCore::Player::ComponentID& kUnit,
                              GameCore::Unit::Commands::Types::TypeHash eCommand,
                              const ::Data::TypedVariantMap& kParameters,
                              bool bIsExclusionTest,
                              ::Data::TypedVariantMap* pkResults) {
    bool bResult = false;
    if (static_cast<unsigned int>(kUnit.GetOwner()) < 64) {
        GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
        const GameCore::Player::Instance& kPlayer =
            GameCore::Context::Globals::GetPlayer(kUnit.GetOwner());
        const GameCore::Unit::Instance* pkUnit = kPlayer.GetUnits().Find(kUnit.GetID());
        if (pkUnit) {
            GameCore::Unit::Commands::Request kRequest;
            if (GameCore::Unit::Commands::Manager::Get().MakeRequest(
                    eCommand, kParameters, &kRequest)) {
                bResult = GameCore::Unit::Commands::Manager::Edit().CanStart(
                    pkUnit, kRequest, bIsExclusionTest, pkResults);
            }
        }
        GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    }
    return bResult;
}

// Linux XP2 RVA 0x2806380
bool Manager::GetCommandResults(const GameCore::Player::ComponentID& kUnit,
                                GameCore::Unit::Commands::Types::TypeHash eCommand,
                                const ::Data::TypedVariantMap& kParameters,
                                bool bIsExclusionTest,
                                ::Data::TypedVariantMap* pkResults) {
    if (static_cast<unsigned int>(kUnit.GetOwner()) < 64) {
        const GameCore::Player::Instance& kPlayer =
            GameCore::Context::Globals::GetPlayer(kUnit.GetOwner());
        const GameCore::Unit::Instance* pkUnit = kPlayer.GetUnits().Find(kUnit.GetID());
        if (pkUnit) {
            GameCore::Unit::Commands::Request kRequest;
            if (GameCore::Unit::Commands::Manager::Get().MakeRequest(
                    eCommand, kParameters, &kRequest)) {
                return GameCore::Unit::Commands::Manager::Edit().GetResults(
                    pkUnit, kRequest, bIsExclusionTest, pkResults);
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2806550
void Manager::RequestCommand(const GameCore::Player::ComponentID& kUnit,
                             GameCore::Unit::Commands::Types::TypeHash eCommand,
                             const ::Data::TypedVariantMap& kParameters) {
    if (static_cast<unsigned int>(kUnit.GetOwner()) >= 64) return;
    const GameCore::Cache::Player::Instance& kPlayer =
        GameCore::Cache::Player::Manager::GetInstance().GetPlayer(kUnit.GetOwner());
    if (!kPlayer.IsTurnActive()) return;

    GameCore::Unit::Commands::Request kRequest;
    if (!GameCore::Unit::Commands::Manager::Get().MakeRequest(
            eCommand, kParameters, &kRequest)) return;
    GameCore::Messages::UnitCommand kMsg;
    kMsg.Init(kUnit, kRequest);
    GameCore::Messages::Manager::BroadcastMessage(kMsg);
}

// Linux XP2 RVA 0x2806630
void Manager::RequestCommandImmediate(const GameCore::Player::ComponentID& kUnit,
                                      GameCore::Unit::Commands::Types::TypeHash eCommand,
                                      const ::Data::TypedVariantMap& kParameters) {
    if (static_cast<unsigned int>(kUnit.GetOwner()) >= 64) return;
    GameCore::Player::Instance& kPlayer =
        GameCore::Context::Globals::GetPlayer(kUnit.GetOwner());
    if (!kPlayer.IsTurnActive()) return;
    if (static_cast<unsigned int>(kUnit.GetOwner()) >= 64) return;
    GameCore::Unit::Instance* pkUnit = kPlayer.GetUnits().Find(kUnit.GetID());
    if (!pkUnit) return;

    GameCore::Unit::Commands::Request kRequest;
    if (!GameCore::Unit::Commands::Manager::Get().MakeRequest(
            eCommand, kParameters, &kRequest)) return;
    if (GameCore::Unit::Commands::Manager::Edit().CanStart(
            pkUnit, kRequest, false, nullptr)) {
        GameCore::Unit::Commands::Manager::Edit().Start(pkUnit, kRequest);
    }
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x28077d0
Localization::String Manager::GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Cache::Unit::Instance * pkUnit, const GameCore::Cache::Map::Plot::Instance * pkPlot) {
    auto* value = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetUnits().Find(pkUnit->GetID());
    auto* map = GameCore::Context::Globals::GetMap();
    auto& value2 = GameCore::Unit::Operations::Manager::Get();
    map->GetPlot(pkPlot->GetLocation());
    return value2.GetOperationConfirmationText(eOperation, value);
}

} // namespace GameCore::Cache::Unit
