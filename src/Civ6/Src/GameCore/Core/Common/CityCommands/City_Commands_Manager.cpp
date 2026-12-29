#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_NameCity.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_WMDStrike.h"
#include "Civ6/Src/GameCore/Shared/XP2/CItyCommands/XP2_City_Commands_Purchase.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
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
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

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
        C6_SRC_CORE_COMMON_CITY_COMMANDS("City_Commands_Manager.cpp"),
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

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c03aa0
uint Manager::ms_uiComponentID;

} // namespace GameCore::City::Commands

// Linux XP2 RVA 0x281afb0
void GameCore::City::Commands::Manager::Reset() {
}

// Linux XP2 RVA 0x281afc0
void GameCore::City::Commands::Manager::RegisterCommands() {
}
