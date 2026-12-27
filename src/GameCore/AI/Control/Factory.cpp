#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Control/Factory.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/IStream.hpp"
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
    GameCore::IDType contractType = contractId.GetID() >> 16;
    GameCore::Game::Instance * game = GameCore::Context::Globals::GetGame();
    GameCore::AI::GlobalAi & globalAi = game->GetGlobalAi();
    Factory & factory = globalAi.GetControlFactory();
    Contract * contract = factory.CreateRawContract(static_cast<ContractType>(contractType));
    if (!contract) return nullptr;
    contract->GetAutoArchive().load(archiveData);
    kPlayer.GetAiControlManager().DirectlyAddContract(contract);
    return &contract->GetAutoArchive();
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

// Linux XP2 RVA 0x201c950
AutoVariableString Factory::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Factory: %d", m_currentContractId);
    return text;
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x201c900
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::Factory & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
