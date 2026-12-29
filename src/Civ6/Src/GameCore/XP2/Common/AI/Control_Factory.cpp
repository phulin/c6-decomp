#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "au/GameCore/AI/Control/Factory.cpp.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201c9a0
Factory::Factory() {
    Initialize();
}

// Linux XP2 RVA 0x201c9b0
void Factory::Initialize() {
    m_currentContractId = 1;
}

// Linux XP2 RVA 0x201c9c0
GameCore::AI::Control::Handle Factory::CreateContract(GameCore::AI::Control::ContractType contractType) {
    Handle result;
    result.Subscribe(CreateRawContract(contractType));
    return result;
}

// Linux XP2 RVA 0x201ca10
Contract * Factory::CreateRawContract(ContractType contractType) {
    Contract * contract;
    switch (contractType) {
    case ContractType::CreateUnit:
        contract = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.cpp",
            105, 51, 0) UnitRequestContract();
        break;
    case ContractType::ResearchCivic:
        contract = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.cpp",
            111, 51, 0) CivicResearchContract();
        break;
    case ContractType::PurchasePlot:
        contract = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.cpp",
            114, 51, 0) PurchasePlotContract();
        break;
    case ContractType::DiplomaticAction:
        contract = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.cpp",
            117, 51, 0) DiplomaticActionContract();
        break;
    case ContractType::ResearchTech:
        contract = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.cpp",
            108, 51, 0) TechResearchContract();
        break;
    default:
        return nullptr;
    }

    if (!contract) return nullptr;
    contract->m_contractType = contractType;
    contract->m_id = m_currentContractId++;
    return contract;
}

// Linux XP2 RVA 0x201cc00
::FAutoArchive * Factory::CreateContract(::FAutoArchiveHeader & archiveHeader,
                                         Serialization::IStream & archiveData) {
    GameCore::Player::ComponentID contractId(archiveHeader.GetID());
    GameCore::Player::Instance & kPlayer =
        GameCore::Context::Globals::GetPlayer(contractId.GetPlayer());
    GameCore::Game::Instance * game = GameCore::Context::Globals::GetGame();
    GameCore::AI::GlobalAi & globalAi = game->GetGlobalAi();
    Factory & factory = globalAi.GetControlFactory();
    Contract * contract = factory.CreateRawContract(static_cast<ContractType>(contractId.GetID() >> 16));
    if (contract) {
        contract->GetAutoArchive().load(archiveData);
        kPlayer.GetAiControlManager().DirectlyAddContract(contract);
        return &contract->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x201ccb0
bool Factory::DestroyContract(::FAutoArchiveHeader & destroyArchive) {
    GameCore::Player::ComponentID contractComponentId(destroyArchive.GetID());
    GameCore::Player::Instance & kPlayer =
        GameCore::Context::Globals::GetPlayer(contractComponentId.GetPlayer());
    GameCore::IDType contractId = contractComponentId.GetID() & 0xffff;
    Contract * contract = kPlayer.GetAiControlManager().FindContract(contractId);
    if (contract) delete contract;
    return true;
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x201c900
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::Factory & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
