#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI::Control {

// XP2 pending 0x201c950
AutoVariableString Factory::toString() const {
    /* XP2 assembly
    0x201c950: push   r14
    0x201c952: push   rbx
    0x201c953: push   rax
    0x201c954: mov    r14,rsi
    0x201c957: mov    rbx,rdi
    0x201c95a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x201c95f: mov    esi,0x20
    0x201c964: mov    rdi,rbx
    0x201c967: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x201c96c: mov    edx,DWORD PTR [r14]
    0x201c96f: lea    rsi,[rip+0xde2660]        # 2dfefd6 <typeinfo name for FAutoVariable<FixedPointT<8u>, GameCore::AI::Control::Contract>+0xa6>
    0x201c976: xor    eax,eax
    0x201c978: mov    rdi,rbx
    0x201c97b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x201c980: mov    rax,rbx
    0x201c983: add    rsp,0x8
    0x201c987: pop    rbx
    0x201c988: pop    r14
    0x201c98a: ret
    0x201c98b: mov    r14,rax
    0x201c98e: mov    rdi,rbx
    0x201c991: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x201c996: mov    rdi,r14
    0x201c999: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x201c950);
}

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
GameCore::AI::Control::Contract * Factory::CreateRawContract(GameCore::AI::Control::ContractType contractType) {
    Contract* contract;
    switch (contractType) {
    case ContractType::CreateUnit: contract = new UnitRequestContract; break;
    case ContractType::ResearchTech: contract = new TechResearchContract; break;
    case ContractType::ResearchCivic: contract = new CivicResearchContract; break;
    case ContractType::PurchasePlot: contract = new PurchasePlotContract; break;
    case ContractType::DiplomaticAction: contract = new DiplomaticActionContract; break;
    default: return nullptr;
    }
    contract->m_contractType = contractType;
    contract->editId() = m_currentContractId++;
    return contract;
}

static Player::Instance* archivePlayer(Player::ComponentID key) {
    auto* context = Context::Globals::GetContext();
    if (!context || !context->GetGame() || !key.IsValid() || key.GetType() != Player::ComponentID::AI_CONTRACT ||
        unsigned(key.GetPlayer()) >= 64) return nullptr;
    auto* player = context->GetStream().game.GameGetPlayer(int(key.GetPlayer()));
    return player && player->ai_control ? player : nullptr;
}

// Linux XP2 RVA 0x201cc00
::FAutoArchive * Factory::CreateContract(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    const Player::ComponentID key{archiveHeader.GetID()};
    auto* player = archivePlayer(key);
    auto* game = Context::Globals::GetGame();
    if (!player || !game || !game->HasGlobalAi()) return nullptr;
    auto& factory = game->GetGlobalAi().GetControlFactory();
    std::unique_ptr<Contract> contract(factory.CreateRawContract(ContractType(key.GetID() >> 16)));
    if (!contract) return nullptr;
    auto& archive = contract->GetAutoArchive();
    archive.loadFields = [](void* owner, Serialization::IStream& input) {
        static_cast<Contract*>(owner)->loadArchiveFields(input);
    };
    archive.load(archiveData);
    if (contract->GetPlayer() != key.GetPlayer() || contract->GetId() == UINT32_MAX ||
        (contract->GetId() & 0xffffu) != (key.GetID() & 0xffffu))
        throw std::invalid_argument("inconsistent control contract archive identity");
    contract->instance = player;
    contract->InitArchive();
    player->GetAiControlManager().DirectlyAddContract(contract.release());
    return &archive;
}

// Linux XP2 RVA 0x201ccb0
bool Factory::DestroyContract(::FAutoArchiveHeader & destroyArchive) {
    const Player::ComponentID key{destroyArchive.GetID()};
    auto* player = archivePlayer(key);
    if (!player) return false;
    if (auto* contract = player->GetAiControlManager().FindContract(key.GetID() & 0xffffu)) {
        // Keep the allocation alive while the deleting destructor unregisters it.
        auto owner = contract->shareOwnership();
        owner->value.reset();
    }
    return true;
}

} // namespace GameCore::AI::Control
