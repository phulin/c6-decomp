#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Handle.hpp"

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

// XP2 pending 0x201cc00
::FAutoArchive * Factory::CreateContract(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x201cc00: push   r15
    0x201cc02: push   r14
    0x201cc04: push   rbx
    0x201cc05: sub    rsp,0x10
    0x201cc09: mov    r14,rsi
    0x201cc0c: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x201cc11: lea    rbx,[rsp+0x8]
    0x201cc16: mov    rdi,rbx
    0x201cc19: mov    rsi,rax
    0x201cc1c: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x201cc21: mov    rdi,rbx
    0x201cc24: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x201cc29: mov    edi,eax
    0x201cc2b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x201cc30: mov    r15,rax
    0x201cc33: mov    rdi,rbx
    0x201cc36: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x201cc3b: mov    ebx,eax
    0x201cc3d: shr    ebx,0x10
    0x201cc40: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x201cc45: mov    rdi,rax
    0x201cc48: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x201cc4d: mov    rdi,rax
    0x201cc50: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x201cc55: mov    rdi,rax
    0x201cc58: mov    esi,ebx
    0x201cc5a: call   1f88480 <GameCore::AI::Control::Factory::CreateRawContract(GameCore::AI::Control::ContractType)@plt>
    0x201cc5f: mov    rbx,rax
    0x201cc62: test   rbx,rbx
    0x201cc65: je     201cc97
    0x201cc67: mov    rdi,rbx
    0x201cc6a: call   1e2eae0 <GameCore::AI::Control::Contract::GetAutoArchive()@plt>
    0x201cc6f: mov    rdi,rax
    0x201cc72: mov    rsi,r14
    0x201cc75: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x201cc7a: mov    rdi,r15
    0x201cc7d: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x201cc82: mov    rdi,rax
    0x201cc85: mov    rsi,rbx
    0x201cc88: call   1fa8680 <GameCore::AI::Control::Manager::DirectlyAddContract(GameCore::AI::Control::Contract*)@plt>
    0x201cc8d: mov    rdi,rbx
    0x201cc90: call   1e2eae0 <GameCore::AI::Control::Contract::GetAutoArchive()@plt>
    0x201cc95: jmp    201cc99
    0x201cc97: xor    eax,eax
    0x201cc99: add    rsp,0x10
    0x201cc9d: pop    rbx
    0x201cc9e: pop    r14
    0x201cca0: pop    r15
    0x201cca2: ret
    */
    xp2::unimplemented(0x201cc00);
}

// XP2 pending 0x201ccb0
bool Factory::DestroyContract(::FAutoArchiveHeader & destroyArchive) {
    /* XP2 assembly
    0x201ccb0: push   rbp
    0x201ccb1: push   r14
    0x201ccb3: push   rbx
    0x201ccb4: sub    rsp,0x10
    0x201ccb8: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x201ccbd: lea    r14,[rsp+0x8]
    0x201ccc2: mov    rdi,r14
    0x201ccc5: mov    rsi,rax
    0x201ccc8: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x201cccd: mov    rdi,r14
    0x201ccd0: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x201ccd5: mov    edi,eax
    0x201ccd7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x201ccdc: mov    rbx,rax
    0x201ccdf: mov    rdi,r14
    0x201cce2: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x201cce7: movzx  ebp,ax
    0x201ccea: mov    rdi,rbx
    0x201cced: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x201ccf2: mov    rdi,rax
    0x201ccf5: mov    esi,ebp
    0x201ccf7: call   1ed1d60 <GameCore::AI::Control::Manager::FindContract(unsigned int)@plt>
    0x201ccfc: test   rax,rax
    0x201ccff: je     201cd0a
    0x201cd01: mov    rcx,QWORD PTR [rax]
    0x201cd04: mov    rdi,rax
    0x201cd07: call   QWORD PTR [rcx+0x8]
    0x201cd0a: mov    al,0x1
    0x201cd0c: add    rsp,0x10
    0x201cd10: pop    rbx
    0x201cd11: pop    r14
    0x201cd13: pop    rbp
    0x201cd14: ret
    */
    xp2::unimplemented(0x201ccb0);
}

} // namespace GameCore::AI::Control
