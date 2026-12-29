#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8b5c0
void Manager::Uninitialize() { UnregisterCommands(); }

// Linux XP2 RVA 0x2d8b3c0
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d8b3e0
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d8b400
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2d8b590
void Manager::Initialize(GameCore::Game::IInstance* pkParent) {
    Uninitialize();
    m_aHandlers.reserve(16);
    RegisterCommands();
}

// Linux XP2 RVA 0x2d8b770
void Manager::Start(GameCore::Unit::Instance* pkUnit, const Request& kInputRequest) {
    if (auto* handler = GetHandler(kInputRequest.eCommand)) handler->Start(pkUnit, kInputRequest);
}

// Linux XP2 RVA 0x2d8b9f0
void Manager::Execute(GameCore::Unit::Instance* pkUnit, const Request& kCommandRequest) {
    if (CanStart(pkUnit, kCommandRequest, false, nullptr)) Start(pkUnit, kCommandRequest);
}

// Linux XP2 RVA 0x2d8b650
BaseHandler* Manager::GetHandler(GameCore::UnitCommandTypes eCommand) {
    const auto index = static_cast<uint>(eCommand);
    return index < m_aHandlers.size() ? m_aHandlers[index] : nullptr;
}

// Linux XP2 RVA 0x2d8b680
const BaseHandler* Manager::GetHandler(GameCore::UnitCommandTypes eCommand) const {
    const auto index = static_cast<uint>(eCommand);
    return index < m_aHandlers.size() ? m_aHandlers[index] : nullptr;
}

// Linux XP2 RVA 0x2d8b6b0
BaseHandler* Manager::GetHandlerFromHash(Types::TypeHash hCommand) {
    const auto id = GetHandlerIDFromHash(hCommand);
    return id != UnitCommandTypes::NO_COMMAND ? GetHandler(id) : nullptr;
}

// Linux XP2 RVA 0x2d8b6e0
const BaseHandler* Manager::GetHandlerFromHash(Types::TypeHash hCommand) const {
    const auto id = GetHandlerIDFromHash(hCommand);
    return id != UnitCommandTypes::NO_COMMAND ? GetHandler(id) : nullptr;
}

// Linux XP2 RVA 0x2d8b710
GameCore::UnitCommandTypes Manager::GetHandlerIDFromHash(Types::TypeHash hCommand) const {
    const auto found = m_kHandlerMap.find(hCommand);
    if (found != m_kHandlerMap.end()) return (*found).second;
    return UnitCommandTypes::NO_COMMAND;
}

// Linux XP2 RVA 0x2d8ba30
bool Manager::MakeRequest(Types::TypeHash hCommand, const ::Data::TypedVariantMap& kParameters, Request* pkRequest) const {
    pkRequest->eCommand = GetHandlerIDFromHash(hCommand);
    if (pkRequest->eCommand != UnitCommandTypes::NO_COMMAND) {
        const auto* handler = GetHandler(pkRequest->eCommand);
        if (handler) return handler->MakeRequest(kParameters, pkRequest);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d8ba80
bool Manager::MakeParameters(Request* pkRequest) const {
    if (pkRequest->eCommand != UnitCommandTypes::NO_COMMAND) {
        const auto* handler = GetHandler(pkRequest->eCommand);
        if (!handler) return false;
        pkRequest->pkParameters = handler->MakeParameters();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d8b5f0
void Manager::UnregisterCommands() {
    for (auto it = m_aHandlers.begin(); it != m_aHandlers.end(); ++it) {
        if (*it) delete *it;
    }
    m_aHandlers.clear();
    m_kHandlerMap.clear();
}

// Linux XP2 RVA 0x2d8bc30
void Manager::Register(BaseHandler* handler) {
    uint index = 0;
    for (auto it = m_aHandlers.begin(); it != m_aHandlers.end(); ++it, ++index) {
        if ((*it)->GetHash() == handler->GetHash()) {
            delete *it;
            *it = handler;
            handler->Register(static_cast<UnitCommandTypes>(index));
            return;
        }
    }
    const auto id = static_cast<UnitCommandTypes>(m_aHandlers.size());
    handler->Register(id);
    m_aHandlers.push_back(handler);
    m_kHandlerMap[static_cast<const uint&>(handler->GetHash())] = id;
}

// Linux XP2 RVA 0x2d8b510
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x2d8b7b0
bool Manager::CanStart(const GameCore::Unit::Instance* pkUnit,
                       const GameCore::Unit::Commands::Command& kCommand,
                       bool bIsExclusionTest,
                       GameCore::Unit::Commands::ResultsType* pkResults) {
    if (!bIsExclusionTest &&
        !GameCore::Phase::Processor::IsAllowTacticalCommands(pkUnit->GetOwner()))
        return false;

    const auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!bIsExclusionTest && !player.IsTurnActive()) return false;

    const auto& game = Game::GetInstance();
    if (!bIsExclusionTest && player.IsHuman() && game.IsPaused()) return false;

    if (pkUnit->GetOperationQueue().GetSize() > 0 &&
        !GameCore::Unit::Operations::Manager::Get().CanCurrentOperationBeInterrupted(
            pkUnit, static_cast<GameCore::UnitOperationTypes>(-1)))
        return false;
    if (pkUnit->IsDead() || pkUnit->IsDelayedDeath()) return false;

    return GetHandler(kCommand.eCommand)->CanStart(pkUnit, kCommand, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2d8b8d0
bool Manager::GetResults(const GameCore::Unit::Instance* pkUnit,
                         const GameCore::Unit::Commands::Command& kCommand,
                         bool bIsExclusionTest,
                         GameCore::Unit::Commands::ResultsType* pkResults) {
    if (!bIsExclusionTest &&
        !GameCore::Phase::Processor::IsAllowTacticalCommands(pkUnit->GetOwner()))
        return false;

    const auto& player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (!bIsExclusionTest && !player.IsTurnActive()) return false;

    const auto& game = Game::GetInstance();
    if (!bIsExclusionTest && player.IsHuman() && game.IsPaused()) return false;

    if (pkUnit->GetOperationQueue().GetSize() > 0 &&
        !GameCore::Unit::Operations::Manager::Get().CanCurrentOperationBeInterrupted(
            pkUnit, static_cast<GameCore::UnitOperationTypes>(-1)))
        return false;
    if (pkUnit->IsDead() || pkUnit->IsDelayedDeath()) return false;

    return GetHandler(kCommand.eCommand)->GetResults(pkUnit, kCommand, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2d8bb00
bool Manager::HoldCycling(const GameCore::Unit::Instance* pkUnit) {
    const auto& definitions = GameCore::Definitions::GetUnitCommandDefinitions();
    for (auto it = m_aHandlers.begin(); it != m_aHandlers.end(); ++it) {
        const auto* definition = definitions.Find((*it)->GetHash());
        if (!definition || !definition->IsHoldCycling()) continue;

        GameCore::Unit::Commands::Command command;
        GameCore::Unit::Commands::ResultsType results;
        command.eCommand = GetHandlerIDFromHash(
            static_cast<GameCore::Unit::Commands::Types::TypeHash>((*it)->GetHash()));
        if (CanStart(pkUnit, command, false, &results)) return true;
    }
    return false;
}

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c07d14
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x2d8b480
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.cpp",
        30, 51, 0) Manager();
}

} // namespace GameCore::Unit::Commands

// Linux XP2 RVA 0x2d8b5d0
void GameCore::Unit::Commands::Manager::Reset() {
}

// Linux XP2 RVA 0x2d8b5e0
void GameCore::Unit::Commands::Manager::RegisterCommands() {
}
