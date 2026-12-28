#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Commands/BaseHandler.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/NameCity.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Commands/WMDStrike.hpp"
#include "GameCore/City/Commands/XP2/Purchase.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/City/Commands/Manager.cpp.h"

// Linux XP2 RVA 0x281afb0
void GameCore::City::Commands::Manager::Reset() {
}

// Linux XP2 RVA 0x281afc0
void GameCore::City::Commands::Manager::RegisterCommands() {
}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281aef0
Manager::~Manager() { Uninitialize(); }

// Linux XP2 RVA 0x281afa0
void Manager::Uninitialize() { UnregisterCommands(); }

// Linux XP2 RVA 0x281ada0
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x281adc0
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x281ade0
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x281ae60
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.cpp",
        30, 51, 0) Manager();
}

// Linux XP2 RVA 0x281b230
bool Manager::CanStart(const GameCore::City::Instance* city,
                       const GameCore::District::Instance* district,
                       const Command& command, bool isExclusionTest,
                       ResultsType* results) {
    const auto& player = Context::Globals::GetPlayer(city->GetOwner());
    if (!isExclusionTest) {
        if (!player.IsTurnActive() ||
            !Phase::Processor::IsAllowStrategicCommands(city->GetOwner())) return false;
        auto* game = &Game::GetInstance();
        if (player.IsHuman() && game->IsPaused()) return false;
    } else {
        Game::GetInstance();
    }
    auto* handler = GetHandler(command.eCommand);
    return handler && handler->CanStart(city, district, command, isExclusionTest, results);
}

// Linux XP2 RVA 0x281af70
void Manager::Initialize(GameCore::Game::IInstance* pkParent) {
    Uninitialize();
    m_aHandlers.reserve(8);
    RegisterCommands();
}

// Linux XP2 RVA 0x281b030
BaseHandler* Manager::GetHandler(GameCore::CityCommandTypes eCommand) {
    if (eCommand != CityCommandTypes::NO_CITY_COMMAND) return m_aHandlers[static_cast<uint>(eCommand)];
    return nullptr;
}

// Linux XP2 RVA 0x281b050
const BaseHandler* Manager::GetHandler(GameCore::CityCommandTypes eCommand) const {
    if (eCommand != CityCommandTypes::NO_CITY_COMMAND) return m_aHandlers[static_cast<uint>(eCommand)];
    return nullptr;
}

// Linux XP2 RVA 0x281b070
BaseHandler* Manager::GetHandlerFromHash(Types::TypeHash hCommand) {
    const auto id = GetHandlerIDFromHash(hCommand);
    return id != CityCommandTypes::NO_CITY_COMMAND ? GetHandler(id) : nullptr;
}

// Linux XP2 RVA 0x281b0a0
const BaseHandler* Manager::GetHandlerFromHash(Types::TypeHash hCommand) const {
    const auto id = GetHandlerIDFromHash(hCommand);
    return id != CityCommandTypes::NO_CITY_COMMAND ? GetHandler(id) : nullptr;
}

// Linux XP2 RVA 0x281b0d0
GameCore::CityCommandTypes Manager::GetHandlerIDFromHash(Types::TypeHash hCommand) const {
    const auto found = m_kHandlerMap.find(hCommand);
    if (found != m_kHandlerMap.end()) return (*found).second;
    return CityCommandTypes::NO_CITY_COMMAND;
}

// Linux XP2 RVA 0x281b130
Types::TypeHash Manager::GetHash(GameCore::CityCommandTypes eCommand) const {
    if (static_cast<uint>(eCommand) < m_aHandlers.size())
        return static_cast<Types::TypeHash>(m_aHandlers[static_cast<uint>(eCommand)]->GetHash());
    const auto it = m_kHandlerMap.find(static_cast<uint>(eCommand));
    return static_cast<Types::TypeHash>(it != m_kHandlerMap.end() ? static_cast<uint>(eCommand) : ~0u);
}

// Linux XP2 RVA 0x281b310
bool Manager::MakeRequest(Types::TypeHash hCommand, const ::Data::TypedVariantMap& kParameters, Request* pkRequest) const {
    pkRequest->eCommand = GetHandlerIDFromHash(hCommand);
    if (pkRequest->eCommand != CityCommandTypes::NO_CITY_COMMAND) {
        const auto* handler = GetHandler(pkRequest->eCommand);
        if (handler) return handler->MakeRequest(kParameters, pkRequest);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x281b360
bool Manager::MakeParameters(GameCore::CityCommandTypes eCommandType, Request* pkRequest) const {
    if (eCommandType != CityCommandTypes::NO_CITY_COMMAND) {
        const auto* handler = GetHandler(pkRequest->eCommand);
        if (!handler) return false;
        pkRequest->eCommand = eCommandType;
        pkRequest->pkParameters = handler->MakeParameters();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x281afd0
void Manager::UnregisterCommands() {
    for (auto handler = m_aHandlers.begin(); handler != m_aHandlers.end(); ++handler) {
        delete *handler;
    }
    m_aHandlers.clear();
    m_kHandlerMap.clear();
}

// Linux XP2 RVA 0x281b3e0
void Manager::Register(BaseHandler* handler) {
    uint index = 0;
    for (auto it = m_aHandlers.begin(); it != m_aHandlers.end(); ++it, ++index) {
        if ((*it)->GetHash() == handler->GetHash()) {
            delete *it;
            *it = handler;
            handler->Register(static_cast<CityCommandTypes>(index));
            return;
        }
    }
    const auto id = static_cast<CityCommandTypes>(m_aHandlers.size());
    handler->Register(id);
    m_aHandlers.push_back(handler);
    auto& handlerMap = m_kHandlerMap;
    const auto hash = handler->GetHash();
    handlerMap[hash] = id;
}

// Linux XP2 RVA 0x281b1b0
void Manager::Start(GameCore::City::Instance* city, District::Instance* district, const Request& request) {
    auto* handler = GetHandler(request.eCommand);
    if (!handler) return;
    handler->Start(city, district, request);
    if (handler->UpdatesEndTurnBlockingState()) {
        auto& player = Player::Manager::GetInstance().GetPlayer(city->GetOwner());
        Player::Processor::UpdateEndTurnBlockingState(player);
    }
}

} // namespace GameCore::City::Commands

namespace GameCore::City::Commands {

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c03aa0
uint Manager::ms_uiComponentID;

} // namespace GameCore::City::Commands
