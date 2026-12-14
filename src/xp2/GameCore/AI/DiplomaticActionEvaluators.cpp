#include "xp2/GameCore/AI/DiplomaticActionEvaluators.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2084d70
DiplomaticActionEvaluators::DiplomaticActionEvaluators() {
    /* XP2 assembly
    0x2084d70: push   rbp
    0x2084d71: push   r15
    0x2084d73: push   r14
    0x2084d75: push   r13
    0x2084d77: push   r12
    0x2084d79: push   rbx
    0x2084d7a: push   rax
    0x2084d7b: mov    rbx,rdi
    0x2084d7e: mov    BYTE PTR [rbx],0x0
    0x2084d81: lea    rdi,[rbx+0x8]
    0x2084d85: mov    QWORD PTR [rsp],rdi
    0x2084d89: call   1e5f4a0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::vector()@plt>
    0x2084d8e: lea    r15,[rbx+0x28]
    0x2084d92: mov    rdi,r15
    0x2084d95: call   1e5f4a0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::vector()@plt>
    0x2084d9a: lea    r12,[rbx+0x48]
    0x2084d9e: mov    rdi,r12
    0x2084da1: call   1f90dd0 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::vector()@plt>
    0x2084da6: lea    rbp,[rbx+0x68]
    0x2084daa: mov    rdi,rbp
    0x2084dad: call   1e04230 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::vector()@plt>
    0x2084db2: lea    r13,[rbx+0x88]
    0x2084db9: mov    rdi,r13
    0x2084dbc: call   1e04230 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::vector()@plt>
    0x2084dc1: lea    r14,[rbx+0xa8]
    0x2084dc8: mov    rdi,r14
    0x2084dcb: call   1ea9380 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::vector()@plt>
    0x2084dd0: add    rbx,0xc8
    0x2084dd7: mov    rdi,rbx
    0x2084dda: call   1fa3ae0 <eastl::vector<bool, eastl::allocator>::vector()@plt>
    0x2084ddf: add    rsp,0x8
    0x2084de3: pop    rbx
    0x2084de4: pop    r12
    0x2084de6: pop    r13
    0x2084de8: pop    r14
    0x2084dea: pop    r15
    0x2084dec: pop    rbp
    0x2084ded: ret
    0x2084dee: mov    rbx,rax
    0x2084df1: mov    rdi,r14
    0x2084df4: call   1e16fe0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::~vector()@plt>
    0x2084df9: jmp    2084dfe
    0x2084dfb: mov    rbx,rax
    0x2084dfe: mov    rdi,r13
    0x2084e01: call   1ea2850 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::~vector()@plt>
    0x2084e06: jmp    2084e0b
    0x2084e08: mov    rbx,rax
    0x2084e0b: mov    rdi,rbp
    0x2084e0e: call   1ea2850 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::~vector()@plt>
    0x2084e13: jmp    2084e18
    0x2084e15: mov    rbx,rax
    0x2084e18: mov    rdi,r12
    0x2084e1b: call   1f5e600 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::~vector()@plt>
    0x2084e20: jmp    2084e25
    0x2084e22: mov    rbx,rax
    0x2084e25: mov    rdi,r15
    0x2084e28: call   1eb7bd0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::~vector()@plt>
    0x2084e2d: mov    rdi,QWORD PTR [rsp]
    0x2084e31: call   1eb7bd0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::~vector()@plt>
    0x2084e36: mov    rdi,rbx
    0x2084e39: call   1f76d40 <_Unwind_Resume@plt>
    0x2084e3e: mov    rbx,rax
    0x2084e41: jmp    2084e2d
    */
    xp2::unimplemented(0x2084d70);
}

// XP2 pending 0x2084e50
DiplomaticActionEvaluators::~DiplomaticActionEvaluators() {
    /* XP2 assembly
    0x2084e50: push   rbx
    0x2084e51: mov    rbx,rdi
    0x2084e54: lea    rdi,[rbx+0xc8]
    0x2084e5b: call   1e5fcf0 <eastl::vector<bool, eastl::allocator>::~vector()@plt>
    0x2084e60: lea    rdi,[rbx+0xa8]
    0x2084e67: call   1e16fe0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::~vector()@plt>
    0x2084e6c: lea    rdi,[rbx+0x88]
    0x2084e73: call   1ea2850 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::~vector()@plt>
    0x2084e78: lea    rdi,[rbx+0x68]
    0x2084e7c: call   1ea2850 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::~vector()@plt>
    0x2084e81: lea    rdi,[rbx+0x48]
    0x2084e85: call   1f5e600 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::~vector()@plt>
    0x2084e8a: lea    rdi,[rbx+0x28]
    0x2084e8e: call   1eb7bd0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::~vector()@plt>
    0x2084e93: add    rbx,0x8
    0x2084e97: mov    rdi,rbx
    0x2084e9a: pop    rbx
    0x2084e9b: jmp    1eb7bd0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2084e50);
}

// XP2 pending 0x2084ea0
void DiplomaticActionEvaluators::Initialize() {
    /* XP2 assembly
    0x2084ea0: push   rbp
    0x2084ea1: push   r15
    0x2084ea3: push   r14
    0x2084ea5: push   rbx
    0x2084ea6: push   rax
    0x2084ea7: mov    rbx,rdi
    0x2084eaa: mov    BYTE PTR [rbx],0x1
    0x2084ead: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084eb2: mov    rdi,rax
    0x2084eb5: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084eba: mov    r14d,eax
    0x2084ebd: lea    r15,[rbx+0x8]
    0x2084ec1: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084ec6: mov    rdi,rax
    0x2084ec9: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084ece: mov    rdi,r15
    0x2084ed1: mov    esi,eax
    0x2084ed3: call   1ee3690 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084ed8: lea    rbp,[rbx+0x28]
    0x2084edc: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084ee1: mov    rdi,rax
    0x2084ee4: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084ee9: mov    rdi,rbp
    0x2084eec: mov    esi,eax
    0x2084eee: call   1ee3690 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084ef3: lea    rbp,[rbx+0x48]
    0x2084ef7: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084efc: mov    rdi,rax
    0x2084eff: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084f04: mov    rdi,rbp
    0x2084f07: mov    esi,eax
    0x2084f09: call   1e48150 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084f0e: lea    rbp,[rbx+0x68]
    0x2084f12: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084f17: mov    rdi,rax
    0x2084f1a: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084f1f: mov    rdi,rbp
    0x2084f22: mov    esi,eax
    0x2084f24: call   1e63210 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084f29: lea    rbp,[rbx+0x88]
    0x2084f30: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084f35: mov    rdi,rax
    0x2084f38: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084f3d: mov    rdi,rbp
    0x2084f40: mov    esi,eax
    0x2084f42: call   1e63210 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084f47: lea    rbp,[rbx+0xa8]
    0x2084f4e: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084f53: mov    rdi,rax
    0x2084f56: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084f5b: mov    rdi,rbp
    0x2084f5e: mov    esi,eax
    0x2084f60: call   1e12500 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::resize(unsigned int)@plt>
    0x2084f65: lea    rbp,[rbx+0xc8]
    0x2084f6c: call   1f4fa60 <GameCore::Definitions::GetDiplomaticActionDefinitions()@plt>
    0x2084f71: mov    rdi,rax
    0x2084f74: call   1dff620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::GetCount() const@plt>
    0x2084f79: mov    BYTE PTR [rsp+0x7],0x0
    0x2084f7e: lea    rdx,[rsp+0x7]
    0x2084f83: mov    rdi,rbp
    0x2084f86: mov    esi,eax
    0x2084f88: call   1f4b410 <eastl::vector<bool, eastl::allocator>::assign(unsigned int, bool const&)@plt>
    0x2084f8d: mov    rdi,r15
    0x2084f90: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x2084f95: cmp    eax,r14d
    0x2084f98: jne    2085362
    0x2084f9e: mov    rdi,rbp
    0x2084fa1: call   1f045f0 <eastl::vector<bool, eastl::allocator>::size() const@plt>
    0x2084fa6: cmp    eax,r14d
    0x2084fa9: jne    2085362
    0x2084faf: mov    rax,QWORD PTR [rip+0x1a84c42]        # 3b09bf8 <GameCore::AI::INDEX_DIPLOACTION_RESIDENT_EMBASSY-0xf6dbc>
    0x2084fb6: mov    esi,DWORD PTR [rax]
    0x2084fb8: xor    edx,edx
    0x2084fba: mov    rdi,rbx
    0x2084fbd: call   1e5d790 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DiplomaticEmbassyEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2084fc2: mov    rax,QWORD PTR [rip+0x1a898cf]        # 3b0e898 <GameCore::AI::INDEX_DIPLOACTION_DEMAND_TRIBUTE-0xf20e8>
    0x2084fc9: mov    esi,DWORD PTR [rax]
    0x2084fcb: xor    edx,edx
    0x2084fcd: mov    rdi,rbx
    0x2084fd0: call   1e12900 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DemandTributeEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2084fd5: mov    rax,QWORD PTR [rip+0x1a97db4]        # 3b1cd90 <GameCore::AI::INDEX_DIPLOACTION_OPEN_BORDERS-0xe3c14>
    0x2084fdc: mov    esi,DWORD PTR [rax]
    0x2084fde: xor    edx,edx
    0x2084fe0: mov    rdi,rbx
    0x2084fe3: call   1ed9b20 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::OpenBordersEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2084fe8: mov    rax,QWORD PTR [rip+0x1a875d1]        # 3b0c5c0 <GameCore::AI::INDEX_DIPLOACTION_DEFENSIVE_PACT-0xf43bc>
    0x2084fef: mov    esi,DWORD PTR [rax]
    0x2084ff1: xor    edx,edx
    0x2084ff3: mov    rdi,rbx
    0x2084ff6: call   1f41590 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefensivePactEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2084ffb: mov    rax,QWORD PTR [rip+0x1a8e4be]        # 3b134c0 <GameCore::AI::INDEX_DIPLOACTION_JOINT_WAR-0xed4d4>
    0x2085002: mov    esi,DWORD PTR [rax]
    0x2085004: mov    edx,0x1
    0x2085009: mov    rdi,rbx
    0x208500c: call   1fa9b00 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::JointWarEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085011: mov    rax,QWORD PTR [rip+0x1a85a70]        # 3b0aa88 <GameCore::AI::INDEX_DIPLOACTION_THIRD_PARTY_WAR-0xf5f10>
    0x2085018: mov    esi,DWORD PTR [rax]
    0x208501a: mov    edx,0x1
    0x208501f: mov    rdi,rbx
    0x2085022: call   1ebe390 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ThirdPartyWarEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085027: mov    rax,QWORD PTR [rip+0x1a8e53a]        # 3b13568 <GameCore::AI::INDEX_DIPLOACTION_RESEARCH_AGREEMENT-0xed448>
    0x208502e: mov    esi,DWORD PTR [rax]
    0x2085030: mov    edx,0x1
    0x2085035: mov    rdi,rbx
    0x2085038: call   1e14090 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ResearchAgreementEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x208503d: mov    rax,QWORD PTR [rip+0x1a99b64]        # 3b1eba8 <GameCore::AI::INDEX_DIPLOACTION_REQUEST_ASSISTANCE-0xe1e04>
    0x2085044: mov    esi,DWORD PTR [rax]
    0x2085046: xor    edx,edx
    0x2085048: mov    rdi,rbx
    0x208504b: call   1ee3b50 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::RequestAssistanceEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085050: mov    rax,QWORD PTR [rip+0x1a8c8c1]        # 3b11918 <GameCore::AI::INDEX_DIPLOACTION_DENOUNCE-0xef06c>
    0x2085057: mov    esi,DWORD PTR [rax]
    0x2085059: xor    edx,edx
    0x208505b: mov    rdi,rbx
    0x208505e: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085063: mov    rax,QWORD PTR [rip+0x1a87276]        # 3b0c2e0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR-0xf46ec>
    0x208506a: mov    esi,DWORD PTR [rax]
    0x208506c: mov    edx,0x4396d725
    0x2085071: xor    ecx,ecx
    0x2085073: mov    rdi,rbx
    0x2085076: call   1f5fb70 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x208507b: mov    rax,QWORD PTR [rip+0x1a8f1d6]        # 3b14258 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FORMAL_WAR-0xec77c>
    0x2085082: mov    esi,DWORD PTR [rax]
    0x2085084: mov    edx,0x73b8c966
    0x2085089: xor    ecx,ecx
    0x208508b: mov    rdi,rbx
    0x208508e: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x2085093: mov    rax,QWORD PTR [rip+0x1a8aa56]        # 3b0faf0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_HOLY_WAR-0xf0ee8>
    0x208509a: mov    esi,DWORD PTR [rax]
    0x208509c: mov    edx,0x9e5f2ae
    0x20850a1: xor    ecx,ecx
    0x20850a3: mov    rdi,rbx
    0x20850a6: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x20850ab: mov    rax,QWORD PTR [rip+0x1a9cdbe]        # 3b21e70 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR-0xdeb6c>
    0x20850b2: mov    esi,DWORD PTR [rax]
    0x20850b4: mov    edx,0xfff75c0e
    0x20850b9: xor    ecx,ecx
    0x20850bb: mov    rdi,rbx
    0x20850be: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x20850c3: mov    rax,QWORD PTR [rip+0x1a85cee]        # 3b0adb8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR-0xf5c2c>
    0x20850ca: mov    esi,DWORD PTR [rax]
    0x20850cc: mov    edx,0x75729ccc
    0x20850d1: xor    ecx,ecx
    0x20850d3: mov    rdi,rbx
    0x20850d6: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x20850db: mov    rax,QWORD PTR [rip+0x1a942ee]        # 3b193d0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR-0xe7610>
    0x20850e2: mov    esi,DWORD PTR [rax]
    0x20850e4: mov    edx,0x114b1c94
    0x20850e9: xor    ecx,ecx
    0x20850eb: mov    rdi,rbx
    0x20850ee: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x20850f3: mov    rax,QWORD PTR [rip+0x1a8e716]        # 3b13810 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR-0xed1c0>
    0x20850fa: mov    esi,DWORD PTR [rax]
    0x20850fc: mov    edx,0x21d37fe8
    0x2085101: xor    ecx,ecx
    0x2085103: mov    rdi,rbx
    0x2085106: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x208510b: mov    rax,QWORD PTR [rip+0x1a8bae6]        # 3b10bf8 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR-0xefdf0>
    0x2085112: mov    esi,DWORD PTR [rax]
    0x2085114: mov    edx,0x4599ae3f
    0x2085119: xor    ecx,ecx
    0x208511b: mov    rdi,rbx
    0x208511e: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x2085123: mov    rax,QWORD PTR [rip+0x1a81b76]        # 3b06ca0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR-0xf9d4c>
    0x208512a: mov    esi,DWORD PTR [rax]
    0x208512c: mov    edx,0xd75800ed
    0x2085131: xor    ecx,ecx
    0x2085133: mov    rdi,rbx
    0x2085136: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x208513b: mov    rax,QWORD PTR [rip+0x1a9c05e]        # 3b211a0 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION-0xdf850>
    0x2085142: mov    esi,DWORD PTR [rax]
    0x2085144: mov    edx,0x38eb3cec
    0x2085149: xor    ecx,ecx
    0x208514b: mov    rdi,rbx
    0x208514e: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x2085153: mov    rax,QWORD PTR [rip+0x1a97406]        # 3b1c560 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR-0xe4494>
    0x208515a: mov    esi,DWORD PTR [rax]
    0x208515c: mov    edx,0xab59e8ec
    0x2085161: xor    ecx,ecx
    0x2085163: mov    rdi,rbx
    0x2085166: call   1e51530 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)@plt>
    0x208516b: mov    rax,QWORD PTR [rip+0x1a896de]        # 3b0e850 <GameCore::AI::INDEX_DIPLOACTION_MAKE_PEACE-0xf214c>
    0x2085172: mov    esi,DWORD PTR [rax]
    0x2085174: xor    edx,edx
    0x2085176: mov    rdi,rbx
    0x2085179: call   1f661f0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ProposePeaceEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x208517e: mov    rax,QWORD PTR [rip+0x1a8ea8b]        # 3b13c10 <GameCore::AI::INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION-0xecd78>
    0x2085185: mov    esi,DWORD PTR [rax]
    0x2085187: xor    edx,edx
    0x2085189: mov    rdi,rbx
    0x208518c: call   1e53370 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DiplomaticDelegationEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085191: mov    rax,QWORD PTR [rip+0x1a9cd28]        # 3b21ec0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE-0xdeab4>
    0x2085198: mov    esi,DWORD PTR [rax]
    0x208519a: xor    edx,edx
    0x208519c: mov    rdi,rbx
    0x208519f: call   1ee4fe0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::MakeAllianceEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20851a4: mov    rax,QWORD PTR [rip+0x1a964ed]        # 3b1b698 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_FRIENDSHIP-0xe52e0>
    0x20851ab: mov    esi,DWORD PTR [rax]
    0x20851ad: xor    edx,edx
    0x20851af: mov    rdi,rbx
    0x20851b2: call   1f7f7c0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DeclareFriendEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20851b7: mov    rax,QWORD PTR [rip+0x1a84792]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x20851be: mov    esi,DWORD PTR [rax]
    0x20851c0: xor    edx,edx
    0x20851c2: mov    rdi,rbx
    0x20851c5: call   1f2b3a0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::ProposeDealEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20851ca: mov    rax,QWORD PTR [rip+0x1a9791f]        # 3b1caf0 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_RESEARCH-0xe3f08>
    0x20851d1: mov    ebp,DWORD PTR [rax]
    0x20851d3: mov    edi,ebp
    0x20851d5: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x20851da: xor    ecx,ecx
    0x20851dc: mov    rdi,rbx
    0x20851df: mov    esi,ebp
    0x20851e1: mov    edx,eax
    0x20851e3: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x20851e8: mov    rax,QWORD PTR [rip+0x1a912a9]        # 3b16498 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_MILITARY-0xea564>
    0x20851ef: mov    ebp,DWORD PTR [rax]
    0x20851f1: mov    edi,ebp
    0x20851f3: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x20851f8: xor    ecx,ecx
    0x20851fa: mov    rdi,rbx
    0x20851fd: mov    esi,ebp
    0x20851ff: mov    edx,eax
    0x2085201: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x2085206: mov    rax,QWORD PTR [rip+0x1a8aadb]        # 3b0fce8 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_ECONOMIC-0xf0d18>
    0x208520d: mov    ebp,DWORD PTR [rax]
    0x208520f: mov    edi,ebp
    0x2085211: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x2085216: xor    ecx,ecx
    0x2085218: mov    rdi,rbx
    0x208521b: mov    esi,ebp
    0x208521d: mov    edx,eax
    0x208521f: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x2085224: mov    rax,QWORD PTR [rip+0x1a8ee6d]        # 3b14098 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_CULTURAL-0xec96c>
    0x208522b: mov    ebp,DWORD PTR [rax]
    0x208522d: mov    edi,ebp
    0x208522f: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x2085234: xor    ecx,ecx
    0x2085236: mov    rdi,rbx
    0x2085239: mov    esi,ebp
    0x208523b: mov    edx,eax
    0x208523d: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x2085242: mov    rax,QWORD PTR [rip+0x1a83def]        # 3b09038 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS-0xf79d0>
    0x2085249: mov    ebp,DWORD PTR [rax]
    0x208524b: mov    edi,ebp
    0x208524d: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x2085252: xor    ecx,ecx
    0x2085254: mov    rdi,rbx
    0x2085257: mov    esi,ebp
    0x2085259: mov    edx,eax
    0x208525b: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x2085260: mov    rax,QWORD PTR [rip+0x1a8c8e9]        # 3b11b50 <GameCore::AI::INDEX_DIPLOACTION_ALLIANCE_TEAMUP-0xeeebc>
    0x2085267: mov    ebp,DWORD PTR [rax]
    0x2085269: mov    edi,ebp
    0x208526b: call   2085370 <GameCore::AI::DiplomaticActionEvaluators::Initialize()::$_0::operator()(GameCore::AI::DiplomaticActions) const>
    0x2085270: xor    ecx,ecx
    0x2085272: mov    rdi,rbx
    0x2085275: mov    esi,ebp
    0x2085277: mov    edx,eax
    0x2085279: call   1efaca0 <void GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)@plt>
    0x208527e: mov    rax,QWORD PTR [rip+0x1a95d4b]        # 3b1afd0 <GameCore::AI::INDEX_DIPLOACTION_VIEW_TRADE-0xe59e8>
    0x2085285: mov    esi,DWORD PTR [rax]
    0x2085287: xor    edx,edx
    0x2085289: mov    rdi,rbx
    0x208528c: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085291: mov    rax,QWORD PTR [rip+0x1a90f60]        # 3b161f8 <GameCore::AI::INDEX_DIPLOACTION_VIEW_DEMAND-0xea7c4>
    0x2085298: mov    esi,DWORD PTR [rax]
    0x208529a: xor    edx,edx
    0x208529c: mov    rdi,rbx
    0x208529f: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20852a4: mov    rax,QWORD PTR [rip+0x1a8540d]        # 3b0a6b8 <GameCore::AI::INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON-0xf6308>
    0x20852ab: mov    esi,DWORD PTR [rax]
    0x20852ad: xor    edx,edx
    0x20852af: mov    rdi,rbx
    0x20852b2: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20852b7: mov    rax,QWORD PTR [rip+0x1a89c72]        # 3b0ef30 <GameCore::AI::INDEX_DIPLOACTION_LIBERATE_CITY-0xf1a94>
    0x20852be: mov    esi,DWORD PTR [rax]
    0x20852c0: xor    edx,edx
    0x20852c2: mov    rdi,rbx
    0x20852c5: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20852ca: mov    rax,QWORD PTR [rip+0x1a874cf]        # 3b0c7a0 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY-0xf4270>
    0x20852d1: mov    esi,DWORD PTR [rax]
    0x20852d3: xor    edx,edx
    0x20852d5: mov    rdi,rbx
    0x20852d8: call   1e5e830 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontSpyEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20852dd: mov    rax,QWORD PTR [rip+0x1a86e64]        # 3b0c148 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT-0xf48cc>
    0x20852e4: mov    esi,DWORD PTR [rax]
    0x20852e6: xor    edx,edx
    0x20852e8: mov    rdi,rbx
    0x20852eb: call   1e62a80 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontConvertEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x20852f0: mov    rax,QWORD PTR [rip+0x1a80bf1]        # 3b05ee8 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS-0xfab30>
    0x20852f7: mov    esi,DWORD PTR [rax]
    0x20852f9: xor    edx,edx
    0x20852fb: mov    rdi,rbx
    0x20852fe: call   1f883c0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontDigArtifactsEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085303: mov    rax,QWORD PTR [rip+0x1a9213e]        # 3b17448 <GameCore::AI::INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR-0xe95d4>
    0x208530a: mov    esi,DWORD PTR [rax]
    0x208530c: xor    edx,edx
    0x208530e: mov    rdi,rbx
    0x2085311: call   1f669d0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::KeepPromiseDontSettleTooNearEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085316: mov    rax,QWORD PTR [rip+0x1a986db]        # 3b1d9f8 <GameCore::AI::INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN-0xe2f98>
    0x208531d: mov    esi,DWORD PTR [rax]
    0x208531f: xor    edx,edx
    0x2085321: mov    rdi,rbx
    0x2085324: call   1e95a90 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::GrantInfluenceEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085329: mov    rax,QWORD PTR [rip+0x1a80e28]        # 3b06158 <GameCore::AI::INDEX_DIPLOACTION_GIFT_UNIT-0xfa834>
    0x2085330: mov    esi,DWORD PTR [rax]
    0x2085332: xor    edx,edx
    0x2085334: mov    rdi,rbx
    0x2085337: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x208533c: mov    rax,QWORD PTR [rip+0x1a85a35]        # 3b0ad78 <GameCore::AI::INDEX_DIPLOACTION_MILITARY_REQUEST-0xf5c28>
    0x2085343: mov    esi,DWORD PTR [rax]
    0x2085345: xor    edx,edx
    0x2085347: mov    rdi,rbx
    0x208534a: call   1fa6bb0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::DefaultDiplomaticActionEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x208534f: mov    rax,QWORD PTR [rip+0x1a81532]        # 3b06888 <GameCore::AI::INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV-0xfa140>
    0x2085356: mov    esi,DWORD PTR [rax]
    0x2085358: xor    edx,edx
    0x208535a: mov    rdi,rbx
    0x208535d: call   1f473f0 <void GameCore::AI::DiplomaticActionEvaluators::Associate<GameCore::AI::MinorCivWarEvaluator>(GameCore::AI::DiplomaticActions, bool)@plt>
    0x2085362: add    rsp,0x8
    0x2085366: pop    rbx
    0x2085367: pop    r14
    0x2085369: pop    r15
    0x208536b: pop    rbp
    0x208536c: ret
    */
    xp2::unimplemented(0x2084ea0);
}

// XP2 pending 0x20853e0
void DiplomaticActionEvaluators::Uninitialize() {
    /* XP2 assembly
    0x20853e0: push   rbx
    0x20853e1: mov    rbx,rdi
    0x20853e4: mov    BYTE PTR [rbx],0x0
    0x20853e7: lea    rdi,[rbx+0x28]
    0x20853eb: call   1fb4b20 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::clear()@plt>
    0x20853f0: lea    rdi,[rbx+0x48]
    0x20853f4: call   1f1c940 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::clear()@plt>
    0x20853f9: lea    rdi,[rbx+0x68]
    0x20853fd: call   1f39580 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::clear()@plt>
    0x2085402: lea    rdi,[rbx+0x88]
    0x2085409: call   1f39580 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::clear()@plt>
    0x208540e: lea    rdi,[rbx+0xa8]
    0x2085415: call   1e163d0 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::clear()@plt>
    0x208541a: add    rbx,0xc8
    0x2085421: mov    rdi,rbx
    0x2085424: pop    rbx
    0x2085425: jmp    1fa7bd0 <eastl::vector<bool, eastl::allocator>::clear()@plt>
    */
    xp2::unimplemented(0x20853e0);
}

// XP2 pending 0x2085430
GameCore::FixedPoint DiplomaticActionEvaluators::Cost(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    /* XP2 assembly
    0x2085430: push   rbp
    0x2085431: push   r15
    0x2085433: push   r14
    0x2085435: push   r13
    0x2085437: push   r12
    0x2085439: push   rbx
    0x208543a: sub    rsp,0x58
    0x208543e: mov    r12,r9
    0x2085441: mov    r15,r8
    0x2085444: mov    r13,rcx
    0x2085447: mov    ebp,edx
    0x2085449: mov    rbx,rsi
    0x208544c: mov    r14,rdi
    0x208544f: test   ebp,ebp
    0x2085451: js     20854f8
    0x2085457: add    rbx,0x8
    0x208545b: mov    rdi,rbx
    0x208545e: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x2085463: cmp    eax,ebp
    0x2085465: jle    20854f8
    0x208546b: mov    rdi,rbx
    0x208546e: mov    esi,ebp
    0x2085470: call   1f8ed30 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2085475: lea    rdi,[rsp+0x20]
    0x208547a: mov    rsi,rax
    0x208547d: call   1f8d630 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::function(std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)> const&)@plt>
    0x2085482: cmp    QWORD PTR [rsp+0x40],0x0
    0x2085488: je     2085504
    0x208548a: lea    rsi,[rsp+0x20]
    0x208548f: mov    rdi,r14
    0x2085492: mov    rdx,r13
    0x2085495: mov    rcx,r15
    0x2085498: mov    r8,r12
    0x208549b: call   1f80700 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*) const@plt>
    0x20854a0: mov    rdi,r12
    0x20854a3: mov    esi,ebp
    0x20854a5: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x20854aa: cmp    eax,0xffffffff
    0x20854ad: je     2085510
    0x20854af: cmp    eax,0x1
    0x20854b2: jne    2085577
    0x20854b8: lea    rdi,[rsp+0x18]
    0x20854bd: xor    esi,esi
    0x20854bf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20854c4: lea    rsi,[rsp+0x18]
    0x20854c9: mov    rdi,r14
    0x20854cc: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20854d1: test   al,al
    0x20854d3: je     2085550
    0x20854d5: lea    rdi,[rsp+0x10]
    0x20854da: mov    esi,0x2
    0x20854df: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20854e4: lea    rdi,[rsp+0x8]
    0x20854e9: lea    rdx,[rsp+0x10]
    0x20854ee: mov    rsi,r14
    0x20854f1: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20854f6: jmp    208556a
    0x20854f8: xor    esi,esi
    0x20854fa: mov    rdi,r14
    0x20854fd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085502: jmp    2085581
    0x2085504: xor    esi,esi
    0x2085506: mov    rdi,r14
    0x2085509: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208550e: jmp    2085577
    0x2085510: lea    rdi,[rsp+0x18]
    0x2085515: xor    esi,esi
    0x2085517: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208551c: lea    rsi,[rsp+0x18]
    0x2085521: mov    rdi,r14
    0x2085524: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2085529: test   al,al
    0x208552b: je     208555e
    0x208552d: lea    rdi,[rsp+0x10]
    0x2085532: mov    esi,0x2
    0x2085537: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208553c: lea    rdi,[rsp+0x8]
    0x2085541: lea    rdx,[rsp+0x10]
    0x2085546: mov    rsi,r14
    0x2085549: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x208554e: jmp    208556a
    0x2085550: lea    rdi,[rsp+0x8]
    0x2085555: xor    esi,esi
    0x2085557: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208555c: jmp    208556a
    0x208555e: lea    rdi,[rsp+0x8]
    0x2085563: xor    esi,esi
    0x2085565: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208556a: lea    rsi,[rsp+0x8]
    0x208556f: mov    rdi,r14
    0x2085572: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085577: lea    rdi,[rsp+0x20]
    0x208557c: call   1f9d350 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::~function()@plt>
    0x2085581: mov    rax,r14
    0x2085584: add    rsp,0x58
    0x2085588: pop    rbx
    0x2085589: pop    r12
    0x208558b: pop    r13
    0x208558d: pop    r14
    0x208558f: pop    r15
    0x2085591: pop    rbp
    0x2085592: ret
    0x2085593: jmp    208559f
    0x2085595: jmp    208559f
    0x2085597: jmp    208559f
    0x2085599: jmp    208559f
    0x208559b: jmp    208559f
    0x208559d: jmp    208559f
    0x208559f: mov    rbx,rax
    0x20855a2: lea    rdi,[rsp+0x20]
    0x20855a7: call   1f9d350 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::~function()@plt>
    0x20855ac: mov    rdi,rbx
    0x20855af: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2085430);
}

// XP2 pending 0x20855c0
GameCore::FixedPoint DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    /* XP2 assembly
    0x20855c0: push   rbp
    0x20855c1: push   r15
    0x20855c3: push   r14
    0x20855c5: push   r13
    0x20855c7: push   r12
    0x20855c9: push   rbx
    0x20855ca: sub    rsp,0x58
    0x20855ce: mov    r12,r9
    0x20855d1: mov    r15,r8
    0x20855d4: mov    r13,rcx
    0x20855d7: mov    ebp,edx
    0x20855d9: mov    rbx,rsi
    0x20855dc: mov    r14,rdi
    0x20855df: test   ebp,ebp
    0x20855e1: js     2085689
    0x20855e7: lea    rdi,[rbx+0x8]
    0x20855eb: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x20855f0: cmp    eax,ebp
    0x20855f2: jle    2085689
    0x20855f8: add    rbx,0x28
    0x20855fc: mov    rdi,rbx
    0x20855ff: mov    esi,ebp
    0x2085601: call   1f8ed30 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2085606: lea    rdi,[rsp+0x20]
    0x208560b: mov    rsi,rax
    0x208560e: call   1f8d630 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::function(std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)> const&)@plt>
    0x2085613: cmp    QWORD PTR [rsp+0x40],0x0
    0x2085619: je     2085695
    0x208561b: lea    rsi,[rsp+0x20]
    0x2085620: mov    rdi,r14
    0x2085623: mov    rdx,r13
    0x2085626: mov    rcx,r15
    0x2085629: mov    r8,r12
    0x208562c: call   1f80700 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*) const@plt>
    0x2085631: mov    rdi,r12
    0x2085634: mov    esi,ebp
    0x2085636: call   1f26950 <GameCore::AI::Diplomatic::GetActionDesirability(GameCore::AI::DiplomaticActions) const@plt>
    0x208563b: cmp    eax,0xffffffff
    0x208563e: je     20856a1
    0x2085640: cmp    eax,0x1
    0x2085643: jne    2085708
    0x2085649: lea    rdi,[rsp+0x18]
    0x208564e: xor    esi,esi
    0x2085650: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085655: lea    rsi,[rsp+0x18]
    0x208565a: mov    rdi,r14
    0x208565d: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2085662: test   al,al
    0x2085664: je     20856e1
    0x2085666: lea    rdi,[rsp+0x10]
    0x208566b: mov    esi,0x2
    0x2085670: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085675: lea    rdi,[rsp+0x8]
    0x208567a: lea    rdx,[rsp+0x10]
    0x208567f: mov    rsi,r14
    0x2085682: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2085687: jmp    20856fb
    0x2085689: xor    esi,esi
    0x208568b: mov    rdi,r14
    0x208568e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2085693: jmp    2085712
    0x2085695: xor    esi,esi
    0x2085697: mov    rdi,r14
    0x208569a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208569f: jmp    2085708
    0x20856a1: lea    rdi,[rsp+0x18]
    0x20856a6: xor    esi,esi
    0x20856a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20856ad: lea    rsi,[rsp+0x18]
    0x20856b2: mov    rdi,r14
    0x20856b5: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x20856ba: test   al,al
    0x20856bc: je     20856ef
    0x20856be: lea    rdi,[rsp+0x10]
    0x20856c3: mov    esi,0x2
    0x20856c8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20856cd: lea    rdi,[rsp+0x8]
    0x20856d2: lea    rdx,[rsp+0x10]
    0x20856d7: mov    rsi,r14
    0x20856da: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20856df: jmp    20856fb
    0x20856e1: lea    rdi,[rsp+0x8]
    0x20856e6: xor    esi,esi
    0x20856e8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20856ed: jmp    20856fb
    0x20856ef: lea    rdi,[rsp+0x8]
    0x20856f4: xor    esi,esi
    0x20856f6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20856fb: lea    rsi,[rsp+0x8]
    0x2085700: mov    rdi,r14
    0x2085703: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2085708: lea    rdi,[rsp+0x20]
    0x208570d: call   1f9d350 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::~function()@plt>
    0x2085712: mov    rax,r14
    0x2085715: add    rsp,0x58
    0x2085719: pop    rbx
    0x208571a: pop    r12
    0x208571c: pop    r13
    0x208571e: pop    r14
    0x2085720: pop    r15
    0x2085722: pop    rbp
    0x2085723: ret
    0x2085724: jmp    2085730
    0x2085726: jmp    2085730
    0x2085728: jmp    2085730
    0x208572a: jmp    2085730
    0x208572c: jmp    2085730
    0x208572e: jmp    2085730
    0x2085730: mov    rbx,rax
    0x2085733: lea    rdi,[rsp+0x20]
    0x2085738: call   1f9d350 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::~function()@plt>
    0x208573d: mov    rdi,rbx
    0x2085740: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20855c0);
}

// XP2 pending 0x2085750
GameCore::FixedPoint DiplomaticActionEvaluators::EvaluateDeal(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & extra, unsigned int & secondExtra, GameCore::AI::DealDirection direction) const {
    /* XP2 assembly
    0x2085750: push   rbp
    0x2085751: push   r15
    0x2085753: push   r14
    0x2085755: push   r13
    0x2085757: push   r12
    0x2085759: push   rbx
    0x208575a: sub    rsp,0x48
    0x208575e: mov    r14,r9
    0x2085761: mov    r15,r8
    0x2085764: mov    r12,rcx
    0x2085767: mov    ebp,edx
    0x2085769: mov    rbx,rsi
    0x208576c: mov    r13,rdi
    0x208576f: test   ebp,ebp
    0x2085771: js     20857d8
    0x2085773: lea    rdi,[rbx+0x8]
    0x2085777: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208577c: cmp    eax,ebp
    0x208577e: jle    20857d8
    0x2085780: add    rbx,0xa8
    0x2085787: mov    rdi,rbx
    0x208578a: mov    esi,ebp
    0x208578c: call   1e0e870 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2085791: lea    rdi,[rsp+0x10]
    0x2085796: mov    rsi,rax
    0x2085799: call   1e24260 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::function(std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)> const&)@plt>
    0x208579e: cmp    QWORD PTR [rsp+0x30],0x0
    0x20857a4: je     20857e4
    0x20857a6: mov    rdi,rbx
    0x20857a9: mov    esi,ebp
    0x20857ab: call   1e0e870 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x20857b0: mov    ecx,DWORD PTR [rsp+0x88]
    0x20857b7: mov    DWORD PTR [rsp],ecx
    0x20857ba: mov    rdi,r13
    0x20857bd: mov    rsi,rax
    0x20857c0: mov    rdx,r12
    0x20857c3: mov    rcx,r15
    0x20857c6: mov    r8,r14
    0x20857c9: mov    r9,QWORD PTR [rsp+0x80]
    0x20857d1: call   1edca10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection) const@plt>
    0x20857d6: jmp    20857ee
    0x20857d8: xor    esi,esi
    0x20857da: mov    rdi,r13
    0x20857dd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20857e2: jmp    20857f8
    0x20857e4: xor    esi,esi
    0x20857e6: mov    rdi,r13
    0x20857e9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20857ee: lea    rdi,[rsp+0x10]
    0x20857f3: call   1f4a750 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::~function()@plt>
    0x20857f8: mov    rax,r13
    0x20857fb: add    rsp,0x48
    0x20857ff: pop    rbx
    0x2085800: pop    r12
    0x2085802: pop    r13
    0x2085804: pop    r14
    0x2085806: pop    r15
    0x2085808: pop    rbp
    0x2085809: ret
    0x208580a: mov    rbx,rax
    0x208580d: lea    rdi,[rsp+0x10]
    0x2085812: call   1f4a750 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::~function()@plt>
    0x2085817: mov    rdi,rbx
    0x208581a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2085750);
}

// XP2 pending 0x208c880
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DiplomaticEmbassyEvaluator">) {
    /* XP2 assembly
    0x208c880: push   rbp
    0x208c881: push   r15
    0x208c883: push   r14
    0x208c885: push   rbx
    0x208c886: push   rax
    0x208c887: mov    r14d,edx
    0x208c88a: mov    ebp,esi
    0x208c88c: mov    rbx,rdi
    0x208c88f: lea    r15,[rbx+0x28]
    0x208c893: mov    rdi,r15
    0x208c896: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208c89b: test   ebp,ebp
    0x208c89d: js     208c98a
    0x208c8a3: cmp    eax,ebp
    0x208c8a5: jl     208c98a
    0x208c8ab: mov    rax,QWORD PTR [rip+0x1a9093e]        # 3b1d1f0 <GameCore::AI::DiplomaticEmbassyEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a94c40>
    0x208c8b2: mov    QWORD PTR [rsp],rax
    0x208c8b6: lea    rdi,[rbx+0x8]
    0x208c8ba: mov    esi,ebp
    0x208c8bc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c8c1: mov    rsi,rsp
    0x208c8c4: mov    rdi,rax
    0x208c8c7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208c8cc: mov    rax,QWORD PTR [rip+0x1a846dd]        # 3b10fb0 <GameCore::AI::DiplomaticEmbassyEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a889a0>
    0x208c8d3: mov    QWORD PTR [rsp],rax
    0x208c8d7: mov    rdi,r15
    0x208c8da: mov    esi,ebp
    0x208c8dc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c8e1: mov    rsi,rsp
    0x208c8e4: mov    rdi,rax
    0x208c8e7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208c8ec: mov    rax,QWORD PTR [rip+0x1a7d61d]        # 3b09f10 <GameCore::AI::DiplomaticEmbassyEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a817a0>
    0x208c8f3: mov    QWORD PTR [rsp],rax
    0x208c8f7: lea    rdi,[rbx+0x48]
    0x208c8fb: mov    esi,ebp
    0x208c8fd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c902: mov    rsi,rsp
    0x208c905: mov    rdi,rax
    0x208c908: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208c90d: mov    rax,QWORD PTR [rip+0x1a94d4c]        # 3b21660 <GameCore::AI::DiplomaticEmbassyEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8f930>
    0x208c914: mov    QWORD PTR [rsp],rax
    0x208c918: lea    rdi,[rbx+0x68]
    0x208c91c: mov    esi,ebp
    0x208c91e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c923: mov    rsi,rsp
    0x208c926: mov    rdi,rax
    0x208c929: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208c92e: mov    rax,QWORD PTR [rip+0x1a8a203]        # 3b16b38 <GameCore::AI::DiplomaticEmbassyEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8e278>
    0x208c935: mov    QWORD PTR [rsp],rax
    0x208c939: lea    rdi,[rbx+0x88]
    0x208c940: mov    esi,ebp
    0x208c942: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c947: mov    rsi,rsp
    0x208c94a: mov    rdi,rax
    0x208c94d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208c952: mov    rax,QWORD PTR [rip+0x1a8b6ef]        # 3b18048 <GameCore::AI::DiplomaticEmbassyEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a862c8>
    0x208c959: mov    QWORD PTR [rsp],rax
    0x208c95d: lea    rdi,[rbx+0xa8]
    0x208c964: mov    esi,ebp
    0x208c966: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c96b: mov    rsi,rsp
    0x208c96e: mov    rdi,rax
    0x208c971: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208c976: add    rbx,0xc8
    0x208c97d: mov    rdi,rbx
    0x208c980: mov    esi,ebp
    0x208c982: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c987: mov    BYTE PTR [rax],r14b
    0x208c98a: add    rsp,0x8
    0x208c98e: pop    rbx
    0x208c98f: pop    r14
    0x208c991: pop    r15
    0x208c993: pop    rbp
    0x208c994: ret
    */
    xp2::unimplemented(0x208c880);
}

// XP2 pending 0x208c9a0
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DemandTributeEvaluator">) {
    /* XP2 assembly
    0x208c9a0: push   rbp
    0x208c9a1: push   r15
    0x208c9a3: push   r14
    0x208c9a5: push   rbx
    0x208c9a6: push   rax
    0x208c9a7: mov    r14d,edx
    0x208c9aa: mov    ebp,esi
    0x208c9ac: mov    rbx,rdi
    0x208c9af: lea    r15,[rbx+0x28]
    0x208c9b3: mov    rdi,r15
    0x208c9b6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208c9bb: test   ebp,ebp
    0x208c9bd: js     208caaa
    0x208c9c3: cmp    eax,ebp
    0x208c9c5: jl     208caaa
    0x208c9cb: mov    rax,QWORD PTR [rip+0x1a8c636]        # 3b19008 <GameCore::AI::DemandTributeEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a91138>
    0x208c9d2: mov    QWORD PTR [rsp],rax
    0x208c9d6: lea    rdi,[rbx+0x8]
    0x208c9da: mov    esi,ebp
    0x208c9dc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208c9e1: mov    rsi,rsp
    0x208c9e4: mov    rdi,rax
    0x208c9e7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208c9ec: mov    rax,QWORD PTR [rip+0x1a7de15]        # 3b0a808 <GameCore::AI::DemandTributeEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a828c8>
    0x208c9f3: mov    QWORD PTR [rsp],rax
    0x208c9f7: mov    rdi,r15
    0x208c9fa: mov    esi,ebp
    0x208c9fc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ca01: mov    rsi,rsp
    0x208ca04: mov    rdi,rax
    0x208ca07: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208ca0c: mov    rax,QWORD PTR [rip+0x1a8d5d5]        # 3b19fe8 <GameCore::AI::DemandTributeEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a91f38>
    0x208ca13: mov    QWORD PTR [rsp],rax
    0x208ca17: lea    rdi,[rbx+0x48]
    0x208ca1b: mov    esi,ebp
    0x208ca1d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ca22: mov    rsi,rsp
    0x208ca25: mov    rdi,rax
    0x208ca28: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208ca2d: mov    rax,QWORD PTR [rip+0x1a8e16c]        # 3b1aba0 <GameCore::AI::DemandTributeEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a88910>
    0x208ca34: mov    QWORD PTR [rsp],rax
    0x208ca38: lea    rdi,[rbx+0x68]
    0x208ca3c: mov    esi,ebp
    0x208ca3e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ca43: mov    rsi,rsp
    0x208ca46: mov    rdi,rax
    0x208ca49: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208ca4e: mov    rax,QWORD PTR [rip+0x1a8697b]        # 3b133d0 <GameCore::AI::DemandTributeEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8b2d0>
    0x208ca55: mov    QWORD PTR [rsp],rax
    0x208ca59: lea    rdi,[rbx+0x88]
    0x208ca60: mov    esi,ebp
    0x208ca62: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ca67: mov    rsi,rsp
    0x208ca6a: mov    rdi,rax
    0x208ca6d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208ca72: mov    rax,QWORD PTR [rip+0x1a92017]        # 3b1ea90 <GameCore::AI::DemandTributeEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a8c7f0>
    0x208ca79: mov    QWORD PTR [rsp],rax
    0x208ca7d: lea    rdi,[rbx+0xa8]
    0x208ca84: mov    esi,ebp
    0x208ca86: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ca8b: mov    rsi,rsp
    0x208ca8e: mov    rdi,rax
    0x208ca91: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208ca96: add    rbx,0xc8
    0x208ca9d: mov    rdi,rbx
    0x208caa0: mov    esi,ebp
    0x208caa2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208caa7: mov    BYTE PTR [rax],r14b
    0x208caaa: add    rsp,0x8
    0x208caae: pop    rbx
    0x208caaf: pop    r14
    0x208cab1: pop    r15
    0x208cab3: pop    rbp
    0x208cab4: ret
    */
    xp2::unimplemented(0x208c9a0);
}

// XP2 pending 0x208cac0
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::OpenBordersEvaluator">) {
    /* XP2 assembly
    0x208cac0: push   rbp
    0x208cac1: push   r15
    0x208cac3: push   r14
    0x208cac5: push   rbx
    0x208cac6: push   rax
    0x208cac7: mov    r14d,edx
    0x208caca: mov    ebp,esi
    0x208cacc: mov    rbx,rdi
    0x208cacf: lea    r15,[rbx+0x28]
    0x208cad3: mov    rdi,r15
    0x208cad6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208cadb: test   ebp,ebp
    0x208cadd: js     208cbca
    0x208cae3: cmp    eax,ebp
    0x208cae5: jl     208cbca
    0x208caeb: mov    rax,QWORD PTR [rip+0x1a9211e]        # 3b1ec10 <GameCore::AI::OpenBordersEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a94a10>
    0x208caf2: mov    QWORD PTR [rsp],rax
    0x208caf6: lea    rdi,[rbx+0x8]
    0x208cafa: mov    esi,ebp
    0x208cafc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cb01: mov    rsi,rsp
    0x208cb04: mov    rdi,rax
    0x208cb07: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cb0c: mov    rax,QWORD PTR [rip+0x1a79d45]        # 3b06858 <GameCore::AI::OpenBordersEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7c5b8>
    0x208cb13: mov    QWORD PTR [rsp],rax
    0x208cb17: mov    rdi,r15
    0x208cb1a: mov    esi,ebp
    0x208cb1c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cb21: mov    rsi,rsp
    0x208cb24: mov    rdi,rax
    0x208cb27: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cb2c: mov    rax,QWORD PTR [rip+0x1a8594d]        # 3b12480 <GameCore::AI::OpenBordersEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a87f10>
    0x208cb33: mov    QWORD PTR [rsp],rax
    0x208cb37: lea    rdi,[rbx+0x48]
    0x208cb3b: mov    esi,ebp
    0x208cb3d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cb42: mov    rsi,rsp
    0x208cb45: mov    rdi,rax
    0x208cb48: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208cb4d: mov    rax,QWORD PTR [rip+0x1a8746c]        # 3b13fc0 <GameCore::AI::OpenBordersEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a81d10>
    0x208cb54: mov    QWORD PTR [rsp],rax
    0x208cb58: lea    rdi,[rbx+0x68]
    0x208cb5c: mov    esi,ebp
    0x208cb5e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cb63: mov    rsi,rsp
    0x208cb66: mov    rdi,rax
    0x208cb69: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cb6e: mov    rax,QWORD PTR [rip+0x1a79b6b]        # 3b066e0 <GameCore::AI::OpenBordersEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7c160>
    0x208cb75: mov    QWORD PTR [rsp],rax
    0x208cb79: lea    rdi,[rbx+0x88]
    0x208cb80: mov    esi,ebp
    0x208cb82: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cb87: mov    rsi,rsp
    0x208cb8a: mov    rdi,rax
    0x208cb8d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cb92: mov    rax,QWORD PTR [rip+0x1a9439f]        # 3b20f38 <GameCore::AI::OpenBordersEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a8ec78>
    0x208cb99: mov    QWORD PTR [rsp],rax
    0x208cb9d: lea    rdi,[rbx+0xa8]
    0x208cba4: mov    esi,ebp
    0x208cba6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cbab: mov    rsi,rsp
    0x208cbae: mov    rdi,rax
    0x208cbb1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208cbb6: add    rbx,0xc8
    0x208cbbd: mov    rdi,rbx
    0x208cbc0: mov    esi,ebp
    0x208cbc2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cbc7: mov    BYTE PTR [rax],r14b
    0x208cbca: add    rsp,0x8
    0x208cbce: pop    rbx
    0x208cbcf: pop    r14
    0x208cbd1: pop    r15
    0x208cbd3: pop    rbp
    0x208cbd4: ret
    */
    xp2::unimplemented(0x208cac0);
}

// XP2 pending 0x208cbe0
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DefensivePactEvaluator">) {
    /* XP2 assembly
    0x208cbe0: push   rbp
    0x208cbe1: push   r15
    0x208cbe3: push   r14
    0x208cbe5: push   rbx
    0x208cbe6: push   rax
    0x208cbe7: mov    r14d,edx
    0x208cbea: mov    ebp,esi
    0x208cbec: mov    rbx,rdi
    0x208cbef: lea    r15,[rbx+0x28]
    0x208cbf3: mov    rdi,r15
    0x208cbf6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208cbfb: test   ebp,ebp
    0x208cbfd: js     208ccea
    0x208cc03: cmp    eax,ebp
    0x208cc05: jl     208ccea
    0x208cc0b: mov    rax,QWORD PTR [rip+0x1a8e5ce]        # 3b1b1e0 <GameCore::AI::DefensivePactEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a934b0>
    0x208cc12: mov    QWORD PTR [rsp],rax
    0x208cc16: lea    rdi,[rbx+0x8]
    0x208cc1a: mov    esi,ebp
    0x208cc1c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cc21: mov    rsi,rsp
    0x208cc24: mov    rdi,rax
    0x208cc27: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cc2c: mov    rax,QWORD PTR [rip+0x1a8830d]        # 3b14f40 <GameCore::AI::DefensivePactEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a8d170>
    0x208cc33: mov    QWORD PTR [rsp],rax
    0x208cc37: mov    rdi,r15
    0x208cc3a: mov    esi,ebp
    0x208cc3c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cc41: mov    rsi,rsp
    0x208cc44: mov    rdi,rax
    0x208cc47: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cc4c: mov    rax,QWORD PTR [rip+0x1a7fadd]        # 3b0c730 <GameCore::AI::DefensivePactEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a848c0>
    0x208cc53: mov    QWORD PTR [rsp],rax
    0x208cc57: lea    rdi,[rbx+0x48]
    0x208cc5b: mov    esi,ebp
    0x208cc5d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cc62: mov    rsi,rsp
    0x208cc65: mov    rdi,rax
    0x208cc68: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208cc6d: mov    rax,QWORD PTR [rip+0x1a8e024]        # 3b1ac98 <GameCore::AI::DefensivePactEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a889c8>
    0x208cc74: mov    QWORD PTR [rsp],rax
    0x208cc78: lea    rdi,[rbx+0x68]
    0x208cc7c: mov    esi,ebp
    0x208cc7e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cc83: mov    rsi,rsp
    0x208cc86: mov    rdi,rax
    0x208cc89: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cc8e: mov    rax,QWORD PTR [rip+0x1a7d6c3]        # 3b0a358 <GameCore::AI::DefensivePactEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a82498>
    0x208cc95: mov    QWORD PTR [rsp],rax
    0x208cc99: lea    rdi,[rbx+0x88]
    0x208cca0: mov    esi,ebp
    0x208cca2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cca7: mov    rsi,rsp
    0x208ccaa: mov    rdi,rax
    0x208ccad: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208ccb2: mov    rax,QWORD PTR [rip+0x1a7e7a7]        # 3b0b460 <GameCore::AI::DefensivePactEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a79180>
    0x208ccb9: mov    QWORD PTR [rsp],rax
    0x208ccbd: lea    rdi,[rbx+0xa8]
    0x208ccc4: mov    esi,ebp
    0x208ccc6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cccb: mov    rsi,rsp
    0x208ccce: mov    rdi,rax
    0x208ccd1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208ccd6: add    rbx,0xc8
    0x208ccdd: mov    rdi,rbx
    0x208cce0: mov    esi,ebp
    0x208cce2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cce7: mov    BYTE PTR [rax],r14b
    0x208ccea: add    rsp,0x8
    0x208ccee: pop    rbx
    0x208ccef: pop    r14
    0x208ccf1: pop    r15
    0x208ccf3: pop    rbp
    0x208ccf4: ret
    */
    xp2::unimplemented(0x208cbe0);
}

// XP2 pending 0x208cd00
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::JointWarEvaluator">) {
    /* XP2 assembly
    0x208cd00: push   rbp
    0x208cd01: push   r15
    0x208cd03: push   r14
    0x208cd05: push   rbx
    0x208cd06: push   rax
    0x208cd07: mov    r14d,edx
    0x208cd0a: mov    ebp,esi
    0x208cd0c: mov    rbx,rdi
    0x208cd0f: lea    r15,[rbx+0x28]
    0x208cd13: mov    rdi,r15
    0x208cd16: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208cd1b: test   ebp,ebp
    0x208cd1d: js     208ce0a
    0x208cd23: cmp    eax,ebp
    0x208cd25: jl     208ce0a
    0x208cd2b: mov    rax,QWORD PTR [rip+0x1a8013e]        # 3b0ce70 <GameCore::AI::JointWarEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a844e0>
    0x208cd32: mov    QWORD PTR [rsp],rax
    0x208cd36: lea    rdi,[rbx+0x8]
    0x208cd3a: mov    esi,ebp
    0x208cd3c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cd41: mov    rsi,rsp
    0x208cd44: mov    rdi,rax
    0x208cd47: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cd4c: mov    rax,QWORD PTR [rip+0x1a8e2bd]        # 3b1b010 <GameCore::AI::JointWarEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a92670>
    0x208cd53: mov    QWORD PTR [rsp],rax
    0x208cd57: mov    rdi,r15
    0x208cd5a: mov    esi,ebp
    0x208cd5c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cd61: mov    rsi,rsp
    0x208cd64: mov    rdi,rax
    0x208cd67: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cd6c: mov    rax,QWORD PTR [rip+0x1a80e7d]        # 3b0dbf0 <GameCore::AI::JointWarEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a85040>
    0x208cd73: mov    QWORD PTR [rsp],rax
    0x208cd77: lea    rdi,[rbx+0x48]
    0x208cd7b: mov    esi,ebp
    0x208cd7d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cd82: mov    rsi,rsp
    0x208cd85: mov    rdi,rax
    0x208cd88: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208cd8d: mov    rax,QWORD PTR [rip+0x1a7a90c]        # 3b076a0 <GameCore::AI::JointWarEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a753b0>
    0x208cd94: mov    QWORD PTR [rsp],rax
    0x208cd98: lea    rdi,[rbx+0x68]
    0x208cd9c: mov    esi,ebp
    0x208cd9e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cda3: mov    rsi,rsp
    0x208cda6: mov    rdi,rax
    0x208cda9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cdae: mov    rax,QWORD PTR [rip+0x1a864eb]        # 3b132a0 <GameCore::AI::JointWarEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8a6e0>
    0x208cdb5: mov    QWORD PTR [rsp],rax
    0x208cdb9: lea    rdi,[rbx+0x88]
    0x208cdc0: mov    esi,ebp
    0x208cdc2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cdc7: mov    rsi,rsp
    0x208cdca: mov    rdi,rax
    0x208cdcd: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cdd2: mov    rax,QWORD PTR [rip+0x1a8cb37]        # 3b19910 <GameCore::AI::JointWarEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a90d40>
    0x208cdd9: mov    QWORD PTR [rsp],rax
    0x208cddd: lea    rdi,[rbx+0xa8]
    0x208cde4: mov    esi,ebp
    0x208cde6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cdeb: mov    rsi,rsp
    0x208cdee: mov    rdi,rax
    0x208cdf1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208cdf6: add    rbx,0xc8
    0x208cdfd: mov    rdi,rbx
    0x208ce00: mov    esi,ebp
    0x208ce02: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ce07: mov    BYTE PTR [rax],r14b
    0x208ce0a: add    rsp,0x8
    0x208ce0e: pop    rbx
    0x208ce0f: pop    r14
    0x208ce11: pop    r15
    0x208ce13: pop    rbp
    0x208ce14: ret
    */
    xp2::unimplemented(0x208cd00);
}

// XP2 pending 0x208ce20
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::ThirdPartyWarEvaluator">) {
    /* XP2 assembly
    0x208ce20: push   rbp
    0x208ce21: push   r15
    0x208ce23: push   r14
    0x208ce25: push   rbx
    0x208ce26: push   rax
    0x208ce27: mov    r14d,edx
    0x208ce2a: mov    ebp,esi
    0x208ce2c: mov    rbx,rdi
    0x208ce2f: lea    r15,[rbx+0x28]
    0x208ce33: mov    rdi,r15
    0x208ce36: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208ce3b: test   ebp,ebp
    0x208ce3d: js     208cf2a
    0x208ce43: cmp    eax,ebp
    0x208ce45: jl     208cf2a
    0x208ce4b: mov    rax,QWORD PTR [rip+0x1a7a766]        # 3b075b8 <GameCore::AI::ThirdPartyWarEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7e318>
    0x208ce52: mov    QWORD PTR [rsp],rax
    0x208ce56: lea    rdi,[rbx+0x8]
    0x208ce5a: mov    esi,ebp
    0x208ce5c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ce61: mov    rsi,rsp
    0x208ce64: mov    rdi,rax
    0x208ce67: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208ce6c: mov    rax,QWORD PTR [rip+0x1a78d55]        # 3b05bc8 <GameCore::AI::ThirdPartyWarEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7c918>
    0x208ce73: mov    QWORD PTR [rsp],rax
    0x208ce77: mov    rdi,r15
    0x208ce7a: mov    esi,ebp
    0x208ce7c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ce81: mov    rsi,rsp
    0x208ce84: mov    rdi,rax
    0x208ce87: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208ce8c: mov    rax,QWORD PTR [rip+0x1a8bfd5]        # 3b18e68 <GameCore::AI::ThirdPartyWarEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a8fa88>
    0x208ce93: mov    QWORD PTR [rsp],rax
    0x208ce97: lea    rdi,[rbx+0x48]
    0x208ce9b: mov    esi,ebp
    0x208ce9d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cea2: mov    rsi,rsp
    0x208cea5: mov    rdi,rax
    0x208cea8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208cead: mov    rax,QWORD PTR [rip+0x1a8cc94]        # 3b19b48 <GameCore::AI::ThirdPartyWarEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a87848>
    0x208ceb4: mov    QWORD PTR [rsp],rax
    0x208ceb8: lea    rdi,[rbx+0x68]
    0x208cebc: mov    esi,ebp
    0x208cebe: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cec3: mov    rsi,rsp
    0x208cec6: mov    rdi,rax
    0x208cec9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cece: mov    rax,QWORD PTR [rip+0x1a81a7b]        # 3b0e950 <GameCore::AI::ThirdPartyWarEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a85560>
    0x208ced5: mov    QWORD PTR [rsp],rax
    0x208ced9: lea    rdi,[rbx+0x88]
    0x208cee0: mov    esi,ebp
    0x208cee2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cee7: mov    rsi,rsp
    0x208ceea: mov    rdi,rax
    0x208ceed: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cef2: mov    rax,QWORD PTR [rip+0x1a8335f]        # 3b10258 <GameCore::AI::ThirdPartyWarEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a86e58>
    0x208cef9: mov    QWORD PTR [rsp],rax
    0x208cefd: lea    rdi,[rbx+0xa8]
    0x208cf04: mov    esi,ebp
    0x208cf06: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cf0b: mov    rsi,rsp
    0x208cf0e: mov    rdi,rax
    0x208cf11: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208cf16: add    rbx,0xc8
    0x208cf1d: mov    rdi,rbx
    0x208cf20: mov    esi,ebp
    0x208cf22: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cf27: mov    BYTE PTR [rax],r14b
    0x208cf2a: add    rsp,0x8
    0x208cf2e: pop    rbx
    0x208cf2f: pop    r14
    0x208cf31: pop    r15
    0x208cf33: pop    rbp
    0x208cf34: ret
    */
    xp2::unimplemented(0x208ce20);
}

// XP2 pending 0x208cf40
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::ResearchAgreementEvaluator">) {
    /* XP2 assembly
    0x208cf40: push   rbp
    0x208cf41: push   r15
    0x208cf43: push   r14
    0x208cf45: push   rbx
    0x208cf46: push   rax
    0x208cf47: mov    r14d,edx
    0x208cf4a: mov    ebp,esi
    0x208cf4c: mov    rbx,rdi
    0x208cf4f: lea    r15,[rbx+0x28]
    0x208cf53: mov    rdi,r15
    0x208cf56: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208cf5b: test   ebp,ebp
    0x208cf5d: js     208d04a
    0x208cf63: cmp    eax,ebp
    0x208cf65: jl     208d04a
    0x208cf6b: mov    rax,QWORD PTR [rip+0x1a8f45e]        # 3b1c3d0 <GameCore::AI::ResearchAgreementEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a91e40>
    0x208cf72: mov    QWORD PTR [rsp],rax
    0x208cf76: lea    rdi,[rbx+0x8]
    0x208cf7a: mov    esi,ebp
    0x208cf7c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cf81: mov    rsi,rsp
    0x208cf84: mov    rdi,rax
    0x208cf87: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cf8c: mov    rax,QWORD PTR [rip+0x1a87e3d]        # 3b14dd0 <GameCore::AI::ResearchAgreementEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a8a7a0>
    0x208cf93: mov    QWORD PTR [rsp],rax
    0x208cf97: mov    rdi,r15
    0x208cf9a: mov    esi,ebp
    0x208cf9c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cfa1: mov    rsi,rsp
    0x208cfa4: mov    rdi,rax
    0x208cfa7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208cfac: mov    rax,QWORD PTR [rip+0x1a89115]        # 3b160c8 <GameCore::AI::ResearchAgreementEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a8b9f8>
    0x208cfb3: mov    QWORD PTR [rsp],rax
    0x208cfb7: lea    rdi,[rbx+0x48]
    0x208cfbb: mov    esi,ebp
    0x208cfbd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cfc2: mov    rsi,rsp
    0x208cfc5: mov    rdi,rax
    0x208cfc8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208cfcd: mov    rax,QWORD PTR [rip+0x1a7b54c]        # 3b08520 <GameCore::AI::ResearchAgreementEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a76210>
    0x208cfd4: mov    QWORD PTR [rsp],rax
    0x208cfd8: lea    rdi,[rbx+0x68]
    0x208cfdc: mov    esi,ebp
    0x208cfde: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208cfe3: mov    rsi,rsp
    0x208cfe6: mov    rdi,rax
    0x208cfe9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208cfee: mov    rax,QWORD PTR [rip+0x1a82d73]        # 3b0fd68 <GameCore::AI::ResearchAgreementEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a85688>
    0x208cff5: mov    QWORD PTR [rsp],rax
    0x208cff9: lea    rdi,[rbx+0x88]
    0x208d000: mov    esi,ebp
    0x208d002: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d007: mov    rsi,rsp
    0x208d00a: mov    rdi,rax
    0x208d00d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d012: mov    rax,QWORD PTR [rip+0x1a9315f]        # 3b20178 <GameCore::AI::ResearchAgreementEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a95a88>
    0x208d019: mov    QWORD PTR [rsp],rax
    0x208d01d: lea    rdi,[rbx+0xa8]
    0x208d024: mov    esi,ebp
    0x208d026: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d02b: mov    rsi,rsp
    0x208d02e: mov    rdi,rax
    0x208d031: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d036: add    rbx,0xc8
    0x208d03d: mov    rdi,rbx
    0x208d040: mov    esi,ebp
    0x208d042: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d047: mov    BYTE PTR [rax],r14b
    0x208d04a: add    rsp,0x8
    0x208d04e: pop    rbx
    0x208d04f: pop    r14
    0x208d051: pop    r15
    0x208d053: pop    rbp
    0x208d054: ret
    */
    xp2::unimplemented(0x208cf40);
}

// XP2 pending 0x208d060
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::RequestAssistanceEvaluator">) {
    /* XP2 assembly
    0x208d060: push   rbp
    0x208d061: push   r15
    0x208d063: push   r14
    0x208d065: push   rbx
    0x208d066: push   rax
    0x208d067: mov    r14d,edx
    0x208d06a: mov    ebp,esi
    0x208d06c: mov    rbx,rdi
    0x208d06f: lea    r15,[rbx+0x28]
    0x208d073: mov    rdi,r15
    0x208d076: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d07b: test   ebp,ebp
    0x208d07d: js     208d16a
    0x208d083: cmp    eax,ebp
    0x208d085: jl     208d16a
    0x208d08b: mov    rax,QWORD PTR [rip+0x1a807e6]        # 3b0d878 <GameCore::AI::RequestAssistanceEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a826a8>
    0x208d092: mov    QWORD PTR [rsp],rax
    0x208d096: lea    rdi,[rbx+0x8]
    0x208d09a: mov    esi,ebp
    0x208d09c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d0a1: mov    rsi,rsp
    0x208d0a4: mov    rdi,rax
    0x208d0a7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d0ac: mov    rax,QWORD PTR [rip+0x1a83be5]        # 3b10c98 <GameCore::AI::RequestAssistanceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a859b8>
    0x208d0b3: mov    QWORD PTR [rsp],rax
    0x208d0b7: mov    rdi,r15
    0x208d0ba: mov    esi,ebp
    0x208d0bc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d0c1: mov    rsi,rsp
    0x208d0c4: mov    rdi,rax
    0x208d0c7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d0cc: mov    rax,QWORD PTR [rip+0x1a816d5]        # 3b0e7a8 <GameCore::AI::RequestAssistanceEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a833d8>
    0x208d0d3: mov    QWORD PTR [rsp],rax
    0x208d0d7: lea    rdi,[rbx+0x48]
    0x208d0db: mov    esi,ebp
    0x208d0dd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d0e2: mov    rsi,rsp
    0x208d0e5: mov    rdi,rax
    0x208d0e8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d0ed: mov    rax,QWORD PTR [rip+0x1a88394]        # 3b15488 <GameCore::AI::RequestAssistanceEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a83168>
    0x208d0f4: mov    QWORD PTR [rsp],rax
    0x208d0f8: lea    rdi,[rbx+0x68]
    0x208d0fc: mov    esi,ebp
    0x208d0fe: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d103: mov    rsi,rsp
    0x208d106: mov    rdi,rax
    0x208d109: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d10e: mov    rax,QWORD PTR [rip+0x1a917cb]        # 3b1e8e0 <GameCore::AI::RequestAssistanceEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a934c0>
    0x208d115: mov    QWORD PTR [rsp],rax
    0x208d119: lea    rdi,[rbx+0x88]
    0x208d120: mov    esi,ebp
    0x208d122: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d127: mov    rsi,rsp
    0x208d12a: mov    rdi,rax
    0x208d12d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d132: mov    rax,QWORD PTR [rip+0x1a9096f]        # 3b1daa8 <GameCore::AI::RequestAssistanceEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a8b778>
    0x208d139: mov    QWORD PTR [rsp],rax
    0x208d13d: lea    rdi,[rbx+0xa8]
    0x208d144: mov    esi,ebp
    0x208d146: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d14b: mov    rsi,rsp
    0x208d14e: mov    rdi,rax
    0x208d151: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d156: add    rbx,0xc8
    0x208d15d: mov    rdi,rbx
    0x208d160: mov    esi,ebp
    0x208d162: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d167: mov    BYTE PTR [rax],r14b
    0x208d16a: add    rsp,0x8
    0x208d16e: pop    rbx
    0x208d16f: pop    r14
    0x208d171: pop    r15
    0x208d173: pop    rbp
    0x208d174: ret
    */
    xp2::unimplemented(0x208d060);
}

// XP2 pending 0x208d180
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DefaultDiplomaticActionEvaluator">) {
    /* XP2 assembly
    0x208d180: push   rbp
    0x208d181: push   r15
    0x208d183: push   r14
    0x208d185: push   rbx
    0x208d186: push   rax
    0x208d187: mov    r14d,edx
    0x208d18a: mov    ebp,esi
    0x208d18c: mov    rbx,rdi
    0x208d18f: lea    r15,[rbx+0x28]
    0x208d193: mov    rdi,r15
    0x208d196: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d19b: test   ebp,ebp
    0x208d19d: js     208d28a
    0x208d1a3: cmp    eax,ebp
    0x208d1a5: jl     208d28a
    0x208d1ab: mov    rax,QWORD PTR [rip+0x1a8e76e]        # 3b1b920 <GameCore::AI::DefaultDiplomaticActionEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a895e0>
    0x208d1b2: mov    QWORD PTR [rsp],rax
    0x208d1b6: lea    rdi,[rbx+0x8]
    0x208d1ba: mov    esi,ebp
    0x208d1bc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d1c1: mov    rsi,rsp
    0x208d1c4: mov    rdi,rax
    0x208d1c7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d1cc: mov    rax,QWORD PTR [rip+0x1a8ea85]        # 3b1bc58 <GameCore::AI::DefaultDiplomaticActionEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a898f8>
    0x208d1d3: mov    QWORD PTR [rsp],rax
    0x208d1d7: mov    rdi,r15
    0x208d1da: mov    esi,ebp
    0x208d1dc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d1e1: mov    rsi,rsp
    0x208d1e4: mov    rdi,rax
    0x208d1e7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d1ec: mov    rax,QWORD PTR [rip+0x1a8f2fd]        # 3b1c4f0 <GameCore::AI::DefaultDiplomaticActionEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a8a180>
    0x208d1f3: mov    QWORD PTR [rsp],rax
    0x208d1f7: lea    rdi,[rbx+0x48]
    0x208d1fb: mov    esi,ebp
    0x208d1fd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d202: mov    rsi,rsp
    0x208d205: mov    rdi,rax
    0x208d208: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d20d: mov    rax,QWORD PTR [rip+0x1a874e4]        # 3b146f8 <GameCore::AI::DefaultDiplomaticActionEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a82378>
    0x208d214: mov    QWORD PTR [rsp],rax
    0x208d218: lea    rdi,[rbx+0x68]
    0x208d21c: mov    esi,ebp
    0x208d21e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d223: mov    rsi,rsp
    0x208d226: mov    rdi,rax
    0x208d229: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d22e: mov    rax,QWORD PTR [rip+0x1a91c1b]        # 3b1ee50 <GameCore::AI::DefaultDiplomaticActionEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8cac0>
    0x208d235: mov    QWORD PTR [rsp],rax
    0x208d239: lea    rdi,[rbx+0x88]
    0x208d240: mov    esi,ebp
    0x208d242: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d247: mov    rsi,rsp
    0x208d24a: mov    rdi,rax
    0x208d24d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d252: mov    rax,QWORD PTR [rip+0x1a8016f]        # 3b0d3c8 <GameCore::AI::DefaultDiplomaticActionEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a7b028>
    0x208d259: mov    QWORD PTR [rsp],rax
    0x208d25d: lea    rdi,[rbx+0xa8]
    0x208d264: mov    esi,ebp
    0x208d266: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d26b: mov    rsi,rsp
    0x208d26e: mov    rdi,rax
    0x208d271: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d276: add    rbx,0xc8
    0x208d27d: mov    rdi,rbx
    0x208d280: mov    esi,ebp
    0x208d282: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d287: mov    BYTE PTR [rax],r14b
    0x208d28a: add    rsp,0x8
    0x208d28e: pop    rbx
    0x208d28f: pop    r14
    0x208d291: pop    r15
    0x208d293: pop    rbp
    0x208d294: ret
    */
    xp2::unimplemented(0x208d180);
}

// XP2 pending 0x208d2a0
void DiplomaticActionEvaluators::AssociateWithWarType(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::SurpriseWarEvaluator">) {
    /* XP2 assembly
    0x208d2a0: push   rbp
    0x208d2a1: push   r15
    0x208d2a3: push   r14
    0x208d2a5: push   r12
    0x208d2a7: push   rbx
    0x208d2a8: sub    rsp,0x10
    0x208d2ac: mov    r14d,ecx
    0x208d2af: mov    r15d,edx
    0x208d2b2: mov    ebp,esi
    0x208d2b4: mov    rbx,rdi
    0x208d2b7: lea    r12,[rbx+0x28]
    0x208d2bb: mov    rdi,r12
    0x208d2be: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d2c3: test   ebp,ebp
    0x208d2c5: js     208d3a8
    0x208d2cb: cmp    eax,ebp
    0x208d2cd: jl     208d3a8
    0x208d2d3: mov    DWORD PTR [rsp+0x8],r15d
    0x208d2d8: lea    rdi,[rbx+0x8]
    0x208d2dc: mov    esi,ebp
    0x208d2de: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d2e3: lea    rsi,[rsp+0x8]
    0x208d2e8: mov    rdi,rax
    0x208d2eb: call   1e6a5f0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}&&)@plt>
    0x208d2f0: mov    DWORD PTR [rsp+0x8],r15d
    0x208d2f5: mov    rdi,r12
    0x208d2f8: mov    esi,ebp
    0x208d2fa: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d2ff: lea    rsi,[rsp+0x8]
    0x208d304: mov    rdi,rax
    0x208d307: call   1eb57b0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}&&)@plt>
    0x208d30c: mov    DWORD PTR [rsp+0x8],r15d
    0x208d311: lea    rdi,[rbx+0x48]
    0x208d315: mov    esi,ebp
    0x208d317: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d31c: lea    rsi,[rsp+0x8]
    0x208d321: mov    rdi,rax
    0x208d324: call   1f734d0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}&&)@plt>
    0x208d329: mov    rax,QWORD PTR [rip+0x1a82ab8]        # 3b0fde8 <GameCore::AI::SurpriseWarEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a84398>
    0x208d330: mov    QWORD PTR [rsp+0x8],rax
    0x208d335: lea    rdi,[rbx+0x68]
    0x208d339: mov    esi,ebp
    0x208d33b: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d340: lea    rsi,[rsp+0x8]
    0x208d345: mov    rdi,rax
    0x208d348: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d34d: mov    DWORD PTR [rsp+0x8],r15d
    0x208d352: lea    rdi,[rbx+0x88]
    0x208d359: mov    esi,ebp
    0x208d35b: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d360: lea    rsi,[rsp+0x8]
    0x208d365: mov    rdi,rax
    0x208d368: call   1e4e360 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::SurpriseWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}&&)@plt>
    0x208d36d: mov    rax,QWORD PTR [rip+0x1a79a3c]        # 3b06db0 <GameCore::AI::SurpriseWarEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a74900>
    0x208d374: mov    QWORD PTR [rsp+0x8],rax
    0x208d379: lea    rdi,[rbx+0xa8]
    0x208d380: mov    esi,ebp
    0x208d382: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d387: lea    rsi,[rsp+0x8]
    0x208d38c: mov    rdi,rax
    0x208d38f: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d394: add    rbx,0xc8
    0x208d39b: mov    rdi,rbx
    0x208d39e: mov    esi,ebp
    0x208d3a0: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d3a5: mov    BYTE PTR [rax],r14b
    0x208d3a8: add    rsp,0x10
    0x208d3ac: pop    rbx
    0x208d3ad: pop    r12
    0x208d3af: pop    r14
    0x208d3b1: pop    r15
    0x208d3b3: pop    rbp
    0x208d3b4: ret
    */
    xp2::unimplemented(0x208d2a0);
}

// XP2 pending 0x208d3c0
void DiplomaticActionEvaluators::AssociateWithWarType(GameCore::AI::DiplomaticActions ACTION, GameCore::WarTypes warType, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DeclareWarEvaluator">) {
    /* XP2 assembly
    0x208d3c0: push   rbp
    0x208d3c1: push   r15
    0x208d3c3: push   r14
    0x208d3c5: push   r12
    0x208d3c7: push   rbx
    0x208d3c8: sub    rsp,0x10
    0x208d3cc: mov    r14d,ecx
    0x208d3cf: mov    r15d,edx
    0x208d3d2: mov    ebp,esi
    0x208d3d4: mov    rbx,rdi
    0x208d3d7: lea    r12,[rbx+0x28]
    0x208d3db: mov    rdi,r12
    0x208d3de: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d3e3: test   ebp,ebp
    0x208d3e5: js     208d4c8
    0x208d3eb: cmp    eax,ebp
    0x208d3ed: jl     208d4c8
    0x208d3f3: mov    DWORD PTR [rsp+0x8],r15d
    0x208d3f8: lea    rdi,[rbx+0x8]
    0x208d3fc: mov    esi,ebp
    0x208d3fe: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d403: lea    rsi,[rsp+0x8]
    0x208d408: mov    rdi,rax
    0x208d40b: call   1f21350 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}&&)@plt>
    0x208d410: mov    DWORD PTR [rsp+0x8],r15d
    0x208d415: mov    rdi,r12
    0x208d418: mov    esi,ebp
    0x208d41a: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d41f: lea    rsi,[rsp+0x8]
    0x208d424: mov    rdi,rax
    0x208d427: call   1e511d0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}&&)@plt>
    0x208d42c: mov    DWORD PTR [rsp+0x8],r15d
    0x208d431: lea    rdi,[rbx+0x48]
    0x208d435: mov    esi,ebp
    0x208d437: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d43c: lea    rsi,[rsp+0x8]
    0x208d441: mov    rdi,rax
    0x208d444: call   1e94e60 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}&&)@plt>
    0x208d449: mov    rax,QWORD PTR [rip+0x1a7abc8]        # 3b08018 <GameCore::AI::DeclareWarEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a813d8>
    0x208d450: mov    QWORD PTR [rsp+0x8],rax
    0x208d455: lea    rdi,[rbx+0x68]
    0x208d459: mov    esi,ebp
    0x208d45b: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d460: lea    rsi,[rsp+0x8]
    0x208d465: mov    rdi,rax
    0x208d468: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d46d: mov    DWORD PTR [rsp+0x8],r15d
    0x208d472: lea    rdi,[rbx+0x88]
    0x208d479: mov    esi,ebp
    0x208d47b: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d480: lea    rsi,[rsp+0x8]
    0x208d485: mov    rdi,rax
    0x208d488: call   1ee66a0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithWarType<GameCore::AI::DeclareWarEvaluator>(GameCore::AI::DiplomaticActions, GameCore::WarTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}&&)@plt>
    0x208d48d: mov    rax,QWORD PTR [rip+0x1a83f5c]        # 3b113f0 <GameCore::AI::DeclareWarEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a7e9c0>
    0x208d494: mov    QWORD PTR [rsp+0x8],rax
    0x208d499: lea    rdi,[rbx+0xa8]
    0x208d4a0: mov    esi,ebp
    0x208d4a2: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d4a7: lea    rsi,[rsp+0x8]
    0x208d4ac: mov    rdi,rax
    0x208d4af: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d4b4: add    rbx,0xc8
    0x208d4bb: mov    rdi,rbx
    0x208d4be: mov    esi,ebp
    0x208d4c0: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d4c5: mov    BYTE PTR [rax],r14b
    0x208d4c8: add    rsp,0x10
    0x208d4cc: pop    rbx
    0x208d4cd: pop    r12
    0x208d4cf: pop    r14
    0x208d4d1: pop    r15
    0x208d4d3: pop    rbp
    0x208d4d4: ret
    */
    xp2::unimplemented(0x208d3c0);
}

// XP2 pending 0x208d4e0
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::ProposePeaceEvaluator">) {
    /* XP2 assembly
    0x208d4e0: push   rbp
    0x208d4e1: push   r15
    0x208d4e3: push   r14
    0x208d4e5: push   rbx
    0x208d4e6: push   rax
    0x208d4e7: mov    r14d,edx
    0x208d4ea: mov    ebp,esi
    0x208d4ec: mov    rbx,rdi
    0x208d4ef: lea    r15,[rbx+0x28]
    0x208d4f3: mov    rdi,r15
    0x208d4f6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d4fb: test   ebp,ebp
    0x208d4fd: js     208d5ea
    0x208d503: cmp    eax,ebp
    0x208d505: jl     208d5ea
    0x208d50b: mov    rax,QWORD PTR [rip+0x1a90b9e]        # 3b1e0b0 <GameCore::AI::ProposePeaceEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a96900>
    0x208d512: mov    QWORD PTR [rsp],rax
    0x208d516: lea    rdi,[rbx+0x8]
    0x208d51a: mov    esi,ebp
    0x208d51c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d521: mov    rsi,rsp
    0x208d524: mov    rdi,rax
    0x208d527: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d52c: mov    rax,QWORD PTR [rip+0x1a846c5]        # 3b11bf8 <GameCore::AI::ProposePeaceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a8a3f8>
    0x208d533: mov    QWORD PTR [rsp],rax
    0x208d537: mov    rdi,r15
    0x208d53a: mov    esi,ebp
    0x208d53c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d541: mov    rsi,rsp
    0x208d544: mov    rdi,rax
    0x208d547: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d54c: mov    rax,QWORD PTR [rip+0x1a863a5]        # 3b138f8 <GameCore::AI::ProposePeaceEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a8c0e8>
    0x208d553: mov    QWORD PTR [rsp],rax
    0x208d557: lea    rdi,[rbx+0x48]
    0x208d55b: mov    esi,ebp
    0x208d55d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d562: mov    rsi,rsp
    0x208d565: mov    rdi,rax
    0x208d568: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d56d: mov    rax,QWORD PTR [rip+0x1a7f06c]        # 3b0c5e0 <GameCore::AI::ProposePeaceEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a79710>
    0x208d574: mov    QWORD PTR [rsp],rax
    0x208d578: lea    rdi,[rbx+0x68]
    0x208d57c: mov    esi,ebp
    0x208d57e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d583: mov    rsi,rsp
    0x208d586: mov    rdi,rax
    0x208d589: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d58e: mov    rax,QWORD PTR [rip+0x1a8779b]        # 3b14d30 <GameCore::AI::ProposePeaceEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8d360>
    0x208d595: mov    QWORD PTR [rsp],rax
    0x208d599: lea    rdi,[rbx+0x88]
    0x208d5a0: mov    esi,ebp
    0x208d5a2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d5a7: mov    rsi,rsp
    0x208d5aa: mov    rdi,rax
    0x208d5ad: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d5b2: mov    rax,QWORD PTR [rip+0x1a7b057]        # 3b08610 <GameCore::AI::ProposePeaceEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a75730>
    0x208d5b9: mov    QWORD PTR [rsp],rax
    0x208d5bd: lea    rdi,[rbx+0xa8]
    0x208d5c4: mov    esi,ebp
    0x208d5c6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d5cb: mov    rsi,rsp
    0x208d5ce: mov    rdi,rax
    0x208d5d1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d5d6: add    rbx,0xc8
    0x208d5dd: mov    rdi,rbx
    0x208d5e0: mov    esi,ebp
    0x208d5e2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d5e7: mov    BYTE PTR [rax],r14b
    0x208d5ea: add    rsp,0x8
    0x208d5ee: pop    rbx
    0x208d5ef: pop    r14
    0x208d5f1: pop    r15
    0x208d5f3: pop    rbp
    0x208d5f4: ret
    */
    xp2::unimplemented(0x208d4e0);
}

// XP2 pending 0x208d600
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DiplomaticDelegationEvaluator">) {
    /* XP2 assembly
    0x208d600: push   rbp
    0x208d601: push   r15
    0x208d603: push   r14
    0x208d605: push   rbx
    0x208d606: push   rax
    0x208d607: mov    r14d,edx
    0x208d60a: mov    ebp,esi
    0x208d60c: mov    rbx,rdi
    0x208d60f: lea    r15,[rbx+0x28]
    0x208d613: mov    rdi,r15
    0x208d616: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d61b: test   ebp,ebp
    0x208d61d: js     208d70a
    0x208d623: cmp    eax,ebp
    0x208d625: jl     208d70a
    0x208d62b: mov    rax,QWORD PTR [rip+0x1a87d16]        # 3b15348 <GameCore::AI::DiplomaticDelegationEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a8d178>
    0x208d632: mov    QWORD PTR [rsp],rax
    0x208d636: lea    rdi,[rbx+0x8]
    0x208d63a: mov    esi,ebp
    0x208d63c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d641: mov    rsi,rsp
    0x208d644: mov    rdi,rax
    0x208d647: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d64c: mov    rax,QWORD PTR [rip+0x1a7d2d5]        # 3b0a928 <GameCore::AI::DiplomaticDelegationEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a826f8>
    0x208d653: mov    QWORD PTR [rsp],rax
    0x208d657: mov    rdi,r15
    0x208d65a: mov    esi,ebp
    0x208d65c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d661: mov    rsi,rsp
    0x208d664: mov    rdi,rax
    0x208d667: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d66c: mov    rax,QWORD PTR [rip+0x1a8ba35]        # 3b190a8 <GameCore::AI::DiplomaticDelegationEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a90d18>
    0x208d673: mov    QWORD PTR [rsp],rax
    0x208d677: lea    rdi,[rbx+0x48]
    0x208d67b: mov    esi,ebp
    0x208d67d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d682: mov    rsi,rsp
    0x208d685: mov    rdi,rax
    0x208d688: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d68d: mov    rax,QWORD PTR [rip+0x1a7fb54]        # 3b0d1e8 <GameCore::AI::DiplomaticDelegationEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7a2f8>
    0x208d694: mov    QWORD PTR [rsp],rax
    0x208d698: lea    rdi,[rbx+0x68]
    0x208d69c: mov    esi,ebp
    0x208d69e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d6a3: mov    rsi,rsp
    0x208d6a6: mov    rdi,rax
    0x208d6a9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d6ae: mov    rax,QWORD PTR [rip+0x1a93a93]        # 3b21148 <GameCore::AI::DiplomaticDelegationEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a98c68>
    0x208d6b5: mov    QWORD PTR [rsp],rax
    0x208d6b9: lea    rdi,[rbx+0x88]
    0x208d6c0: mov    esi,ebp
    0x208d6c2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d6c7: mov    rsi,rsp
    0x208d6ca: mov    rdi,rax
    0x208d6cd: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d6d2: mov    rax,QWORD PTR [rip+0x1a90ed7]        # 3b1e5b0 <GameCore::AI::DiplomaticDelegationEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a8b6b0>
    0x208d6d9: mov    QWORD PTR [rsp],rax
    0x208d6dd: lea    rdi,[rbx+0xa8]
    0x208d6e4: mov    esi,ebp
    0x208d6e6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d6eb: mov    rsi,rsp
    0x208d6ee: mov    rdi,rax
    0x208d6f1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d6f6: add    rbx,0xc8
    0x208d6fd: mov    rdi,rbx
    0x208d700: mov    esi,ebp
    0x208d702: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d707: mov    BYTE PTR [rax],r14b
    0x208d70a: add    rsp,0x8
    0x208d70e: pop    rbx
    0x208d70f: pop    r14
    0x208d711: pop    r15
    0x208d713: pop    rbp
    0x208d714: ret
    */
    xp2::unimplemented(0x208d600);
}

// XP2 pending 0x208d720
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::MakeAllianceEvaluator">) {
    /* XP2 assembly
    0x208d720: push   rbp
    0x208d721: push   r15
    0x208d723: push   r14
    0x208d725: push   rbx
    0x208d726: push   rax
    0x208d727: mov    r14d,edx
    0x208d72a: mov    ebp,esi
    0x208d72c: mov    rbx,rdi
    0x208d72f: lea    r15,[rbx+0x28]
    0x208d733: mov    rdi,r15
    0x208d736: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d73b: test   ebp,ebp
    0x208d73d: js     208d82a
    0x208d743: cmp    eax,ebp
    0x208d745: jl     208d82a
    0x208d74b: mov    rax,QWORD PTR [rip+0x1a948a6]        # 3b21ff8 <GameCore::AI::MakeAllianceEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a988d8>
    0x208d752: mov    QWORD PTR [rsp],rax
    0x208d756: lea    rdi,[rbx+0x8]
    0x208d75a: mov    esi,ebp
    0x208d75c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d761: mov    rsi,rsp
    0x208d764: mov    rdi,rax
    0x208d767: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d76c: mov    rax,QWORD PTR [rip+0x1a85a05]        # 3b13178 <GameCore::AI::MakeAllianceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a89948>
    0x208d773: mov    QWORD PTR [rsp],rax
    0x208d777: mov    rdi,r15
    0x208d77a: mov    esi,ebp
    0x208d77c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d781: mov    rsi,rsp
    0x208d784: mov    rdi,rax
    0x208d787: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d78c: mov    rax,QWORD PTR [rip+0x1a8f4d5]        # 3b1cc68 <GameCore::AI::MakeAllianceEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a93328>
    0x208d793: mov    QWORD PTR [rsp],rax
    0x208d797: lea    rdi,[rbx+0x48]
    0x208d79b: mov    esi,ebp
    0x208d79d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d7a2: mov    rsi,rsp
    0x208d7a5: mov    rdi,rax
    0x208d7a8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d7ad: mov    rax,QWORD PTR [rip+0x1a7eff4]        # 3b0c7a8 <GameCore::AI::MakeAllianceEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a79898>
    0x208d7b4: mov    QWORD PTR [rsp],rax
    0x208d7b8: lea    rdi,[rbx+0x68]
    0x208d7bc: mov    esi,ebp
    0x208d7be: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d7c3: mov    rsi,rsp
    0x208d7c6: mov    rdi,rax
    0x208d7c9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d7ce: mov    rax,QWORD PTR [rip+0x1a8e65b]        # 3b1be30 <GameCore::AI::MakeAllianceEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a924e0>
    0x208d7d5: mov    QWORD PTR [rsp],rax
    0x208d7d9: lea    rdi,[rbx+0x88]
    0x208d7e0: mov    esi,ebp
    0x208d7e2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d7e7: mov    rsi,rsp
    0x208d7ea: mov    rdi,rax
    0x208d7ed: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d7f2: mov    rax,QWORD PTR [rip+0x1a85d9f]        # 3b13598 <GameCore::AI::MakeAllianceEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a80678>
    0x208d7f9: mov    QWORD PTR [rsp],rax
    0x208d7fd: lea    rdi,[rbx+0xa8]
    0x208d804: mov    esi,ebp
    0x208d806: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d80b: mov    rsi,rsp
    0x208d80e: mov    rdi,rax
    0x208d811: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d816: add    rbx,0xc8
    0x208d81d: mov    rdi,rbx
    0x208d820: mov    esi,ebp
    0x208d822: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d827: mov    BYTE PTR [rax],r14b
    0x208d82a: add    rsp,0x8
    0x208d82e: pop    rbx
    0x208d82f: pop    r14
    0x208d831: pop    r15
    0x208d833: pop    rbp
    0x208d834: ret
    */
    xp2::unimplemented(0x208d720);
}

// XP2 pending 0x208d840
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::DeclareFriendEvaluator">) {
    /* XP2 assembly
    0x208d840: push   rbp
    0x208d841: push   r15
    0x208d843: push   r14
    0x208d845: push   rbx
    0x208d846: push   rax
    0x208d847: mov    r14d,edx
    0x208d84a: mov    ebp,esi
    0x208d84c: mov    rbx,rdi
    0x208d84f: lea    r15,[rbx+0x28]
    0x208d853: mov    rdi,r15
    0x208d856: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d85b: test   ebp,ebp
    0x208d85d: js     208d94a
    0x208d863: cmp    eax,ebp
    0x208d865: jl     208d94a
    0x208d86b: mov    rax,QWORD PTR [rip+0x1a7adee]        # 3b08660 <GameCore::AI::DeclareFriendEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a82210>
    0x208d872: mov    QWORD PTR [rsp],rax
    0x208d876: lea    rdi,[rbx+0x8]
    0x208d87a: mov    esi,ebp
    0x208d87c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d881: mov    rsi,rsp
    0x208d884: mov    rdi,rax
    0x208d887: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d88c: mov    rax,QWORD PTR [rip+0x1a80fa5]        # 3b0e838 <GameCore::AI::DeclareFriendEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a881f8>
    0x208d893: mov    QWORD PTR [rsp],rax
    0x208d897: mov    rdi,r15
    0x208d89a: mov    esi,ebp
    0x208d89c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d8a1: mov    rsi,rsp
    0x208d8a4: mov    rdi,rax
    0x208d8a7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d8ac: mov    rax,QWORD PTR [rip+0x1a7f585]        # 3b0ce38 <GameCore::AI::DeclareFriendEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a86668>
    0x208d8b3: mov    QWORD PTR [rsp],rax
    0x208d8b7: lea    rdi,[rbx+0x48]
    0x208d8bb: mov    esi,ebp
    0x208d8bd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d8c2: mov    rsi,rsp
    0x208d8c5: mov    rdi,rax
    0x208d8c8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d8cd: mov    rax,QWORD PTR [rip+0x1a89b84]        # 3b17458 <GameCore::AI::DeclareFriendEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a84528>
    0x208d8d4: mov    QWORD PTR [rsp],rax
    0x208d8d8: lea    rdi,[rbx+0x68]
    0x208d8dc: mov    esi,ebp
    0x208d8de: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d8e3: mov    rsi,rsp
    0x208d8e6: mov    rdi,rax
    0x208d8e9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d8ee: mov    rax,QWORD PTR [rip+0x1a8322b]        # 3b10b20 <GameCore::AI::DeclareFriendEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8a290>
    0x208d8f5: mov    QWORD PTR [rsp],rax
    0x208d8f9: lea    rdi,[rbx+0x88]
    0x208d900: mov    esi,ebp
    0x208d902: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d907: mov    rsi,rsp
    0x208d90a: mov    rdi,rax
    0x208d90d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208d912: mov    rax,QWORD PTR [rip+0x1a8405f]        # 3b11978 <GameCore::AI::DeclareFriendEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a7ea38>
    0x208d919: mov    QWORD PTR [rsp],rax
    0x208d91d: lea    rdi,[rbx+0xa8]
    0x208d924: mov    esi,ebp
    0x208d926: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d92b: mov    rsi,rsp
    0x208d92e: mov    rdi,rax
    0x208d931: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208d936: add    rbx,0xc8
    0x208d93d: mov    rdi,rbx
    0x208d940: mov    esi,ebp
    0x208d942: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d947: mov    BYTE PTR [rax],r14b
    0x208d94a: add    rsp,0x8
    0x208d94e: pop    rbx
    0x208d94f: pop    r14
    0x208d951: pop    r15
    0x208d953: pop    rbp
    0x208d954: ret
    */
    xp2::unimplemented(0x208d840);
}

// XP2 pending 0x208d960
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::ProposeDealEvaluator">) {
    /* XP2 assembly
    0x208d960: push   rbp
    0x208d961: push   r15
    0x208d963: push   r14
    0x208d965: push   rbx
    0x208d966: push   rax
    0x208d967: mov    r14d,edx
    0x208d96a: mov    ebp,esi
    0x208d96c: mov    rbx,rdi
    0x208d96f: lea    r15,[rbx+0x28]
    0x208d973: mov    rdi,r15
    0x208d976: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208d97b: test   ebp,ebp
    0x208d97d: js     208da6a
    0x208d983: cmp    eax,ebp
    0x208d985: jl     208da6a
    0x208d98b: mov    rax,QWORD PTR [rip+0x1a8d0d6]        # 3b1aa68 <GameCore::AI::ProposeDealEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a87b18>
    0x208d992: mov    QWORD PTR [rsp],rax
    0x208d996: lea    rdi,[rbx+0x8]
    0x208d99a: mov    esi,ebp
    0x208d99c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d9a1: mov    rsi,rsp
    0x208d9a4: mov    rdi,rax
    0x208d9a7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d9ac: mov    rax,QWORD PTR [rip+0x1a85f4d]        # 3b13900 <GameCore::AI::ProposeDealEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a89050>
    0x208d9b3: mov    QWORD PTR [rsp],rax
    0x208d9b7: mov    rdi,r15
    0x208d9ba: mov    esi,ebp
    0x208d9bc: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d9c1: mov    rsi,rsp
    0x208d9c4: mov    rdi,rax
    0x208d9c7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208d9cc: mov    rax,QWORD PTR [rip+0x1a87915]        # 3b152e8 <GameCore::AI::ProposeDealEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a8a778>
    0x208d9d3: mov    QWORD PTR [rsp],rax
    0x208d9d7: lea    rdi,[rbx+0x48]
    0x208d9db: mov    esi,ebp
    0x208d9dd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208d9e2: mov    rsi,rsp
    0x208d9e5: mov    rdi,rax
    0x208d9e8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208d9ed: mov    rax,QWORD PTR [rip+0x1a8b3ec]        # 3b18de0 <GameCore::AI::ProposeDealEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a85e80>
    0x208d9f4: mov    QWORD PTR [rsp],rax
    0x208d9f8: lea    rdi,[rbx+0x68]
    0x208d9fc: mov    esi,ebp
    0x208d9fe: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208da03: mov    rsi,rsp
    0x208da06: mov    rdi,rax
    0x208da09: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208da0e: mov    rax,QWORD PTR [rip+0x1a8298b]        # 3b103a0 <GameCore::AI::ProposeDealEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a85630>
    0x208da15: mov    QWORD PTR [rsp],rax
    0x208da19: lea    rdi,[rbx+0x88]
    0x208da20: mov    esi,ebp
    0x208da22: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208da27: mov    rsi,rsp
    0x208da2a: mov    rdi,rax
    0x208da2d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208da32: mov    rax,QWORD PTR [rip+0x1a8e5c7]        # 3b1c000 <GameCore::AI::ProposeDealEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a89090>
    0x208da39: mov    QWORD PTR [rsp],rax
    0x208da3d: lea    rdi,[rbx+0xa8]
    0x208da44: mov    esi,ebp
    0x208da46: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208da4b: mov    rsi,rsp
    0x208da4e: mov    rdi,rax
    0x208da51: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208da56: add    rbx,0xc8
    0x208da5d: mov    rdi,rbx
    0x208da60: mov    esi,ebp
    0x208da62: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208da67: mov    BYTE PTR [rax],r14b
    0x208da6a: add    rsp,0x8
    0x208da6e: pop    rbx
    0x208da6f: pop    r14
    0x208da71: pop    r15
    0x208da73: pop    rbp
    0x208da74: ret
    */
    xp2::unimplemented(0x208d960);
}

// XP2 pending 0x208da80
void DiplomaticActionEvaluators::AssociateWithAllianceType(GameCore::AI::DiplomaticActions ACTION, GameCore::AllianceTypes allianceType, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::ProposeAllianceEvaluator">) {
    /* XP2 assembly
    0x208da80: push   rbp
    0x208da81: push   r15
    0x208da83: push   r14
    0x208da85: push   r12
    0x208da87: push   rbx
    0x208da88: sub    rsp,0x10
    0x208da8c: mov    r14d,ecx
    0x208da8f: mov    r15d,edx
    0x208da92: mov    ebp,esi
    0x208da94: mov    r12,rdi
    0x208da97: lea    rbx,[r12+0x28]
    0x208da9c: mov    rdi,rbx
    0x208da9f: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208daa4: cmp    eax,ebp
    0x208daa6: jl     208db98
    0x208daac: test   ebp,ebp
    0x208daae: js     208db98
    0x208dab4: cmp    r15d,0xffffffff
    0x208dab8: je     208db98
    0x208dabe: mov    DWORD PTR [rsp+0x8],r15d
    0x208dac3: lea    rdi,[r12+0x8]
    0x208dac8: mov    esi,ebp
    0x208daca: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dacf: lea    rsi,[rsp+0x8]
    0x208dad4: mov    rdi,rax
    0x208dad7: call   1f0f700 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#1}&&)@plt>
    0x208dadc: mov    DWORD PTR [rsp+0x8],r15d
    0x208dae1: mov    rdi,rbx
    0x208dae4: mov    esi,ebp
    0x208dae6: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208daeb: lea    rsi,[rsp+0x8]
    0x208daf0: mov    rdi,rax
    0x208daf3: call   1eda5b0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)#2}&&)@plt>
    0x208daf8: mov    DWORD PTR [rsp+0x8],r15d
    0x208dafd: lea    rdi,[r12+0x48]
    0x208db02: mov    esi,ebp
    0x208db04: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208db09: lea    rsi,[rsp+0x8]
    0x208db0e: mov    rdi,rax
    0x208db11: call   1f9e990 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)#1}&&)@plt>
    0x208db16: mov    rax,QWORD PTR [rip+0x1a7bcd3]        # 3b097f0 <GameCore::AI::ProposeAllianceEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a767b0>
    0x208db1d: mov    QWORD PTR [rsp+0x8],rax
    0x208db22: lea    rdi,[r12+0x68]
    0x208db27: mov    esi,ebp
    0x208db29: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208db2e: lea    rsi,[rsp+0x8]
    0x208db33: mov    rdi,rax
    0x208db36: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208db3b: mov    DWORD PTR [rsp+0x8],r15d
    0x208db40: lea    rdi,[r12+0x88]
    0x208db48: mov    esi,ebp
    0x208db4a: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208db4f: lea    rsi,[rsp+0x8]
    0x208db54: mov    rdi,rax
    0x208db57: call   1e6fb70 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}, void>(GameCore::AI::DiplomaticActionEvaluators::AssociateWithAllianceType<GameCore::AI::ProposeAllianceEvaluator>(GameCore::AI::DiplomaticActions, GameCore::AllianceTypes, bool)::{lambda(GameCore::Player::Instance&, GameCore::Player::Instance const&)#1}&&)@plt>
    0x208db5c: mov    rax,QWORD PTR [rip+0x1a909a5]        # 3b1e508 <GameCore::AI::ProposeAllianceEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a8b478>
    0x208db63: mov    QWORD PTR [rsp+0x8],rax
    0x208db68: lea    rdi,[r12+0xa8]
    0x208db70: mov    esi,ebp
    0x208db72: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208db77: lea    rsi,[rsp+0x8]
    0x208db7c: mov    rdi,rax
    0x208db7f: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208db84: add    r12,0xc8
    0x208db8b: mov    rdi,r12
    0x208db8e: mov    esi,ebp
    0x208db90: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208db95: mov    BYTE PTR [rax],r14b
    0x208db98: add    rsp,0x10
    0x208db9c: pop    rbx
    0x208db9d: pop    r12
    0x208db9f: pop    r14
    0x208dba1: pop    r15
    0x208dba3: pop    rbp
    0x208dba4: ret
    */
    xp2::unimplemented(0x208da80);
}

// XP2 pending 0x208dbb0
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::KeepPromiseDontSpyEvaluator">) {
    /* XP2 assembly
    0x208dbb0: push   rbp
    0x208dbb1: push   r15
    0x208dbb3: push   r14
    0x208dbb5: push   rbx
    0x208dbb6: push   rax
    0x208dbb7: mov    r14d,edx
    0x208dbba: mov    ebp,esi
    0x208dbbc: mov    rbx,rdi
    0x208dbbf: lea    r15,[rbx+0x28]
    0x208dbc3: mov    rdi,r15
    0x208dbc6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208dbcb: test   ebp,ebp
    0x208dbcd: js     208dcba
    0x208dbd3: cmp    eax,ebp
    0x208dbd5: jl     208dcba
    0x208dbdb: mov    rax,QWORD PTR [rip+0x1a8636e]        # 3b13f50 <GameCore::AI::KeepPromiseDontSpyEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a88060>
    0x208dbe2: mov    QWORD PTR [rsp],rax
    0x208dbe6: lea    rdi,[rbx+0x8]
    0x208dbea: mov    esi,ebp
    0x208dbec: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dbf1: mov    rsi,rsp
    0x208dbf4: mov    rdi,rax
    0x208dbf7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208dbfc: mov    rax,QWORD PTR [rip+0x1a84845]        # 3b12448 <GameCore::AI::KeepPromiseDontSpyEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7ef48>
    0x208dc03: mov    QWORD PTR [rsp],rax
    0x208dc07: mov    rdi,r15
    0x208dc0a: mov    esi,ebp
    0x208dc0c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dc11: mov    rsi,rsp
    0x208dc14: mov    rdi,rax
    0x208dc17: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208dc1c: mov    rax,QWORD PTR [rip+0x1a88335]        # 3b15f58 <GameCore::AI::KeepPromiseDontSpyEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a89fc8>
    0x208dc23: mov    QWORD PTR [rsp],rax
    0x208dc27: lea    rdi,[rbx+0x48]
    0x208dc2b: mov    esi,ebp
    0x208dc2d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dc32: mov    rsi,rsp
    0x208dc35: mov    rdi,rax
    0x208dc38: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208dc3d: mov    rax,QWORD PTR [rip+0x1a83efc]        # 3b11b40 <GameCore::AI::KeepPromiseDontSpyEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7e630>
    0x208dc44: mov    QWORD PTR [rsp],rax
    0x208dc48: lea    rdi,[rbx+0x68]
    0x208dc4c: mov    esi,ebp
    0x208dc4e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dc53: mov    rsi,rsp
    0x208dc56: mov    rdi,rax
    0x208dc59: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dc5e: mov    rax,QWORD PTR [rip+0x1a8de0b]        # 3b1ba70 <GameCore::AI::KeepPromiseDontSpyEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8fa90>
    0x208dc65: mov    QWORD PTR [rsp],rax
    0x208dc69: lea    rdi,[rbx+0x88]
    0x208dc70: mov    esi,ebp
    0x208dc72: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dc77: mov    rsi,rsp
    0x208dc7a: mov    rdi,rax
    0x208dc7d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dc82: mov    rax,QWORD PTR [rip+0x1a8d15f]        # 3b1ade8 <GameCore::AI::KeepPromiseDontSpyEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a878c8>
    0x208dc89: mov    QWORD PTR [rsp],rax
    0x208dc8d: lea    rdi,[rbx+0xa8]
    0x208dc94: mov    esi,ebp
    0x208dc96: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dc9b: mov    rsi,rsp
    0x208dc9e: mov    rdi,rax
    0x208dca1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208dca6: add    rbx,0xc8
    0x208dcad: mov    rdi,rbx
    0x208dcb0: mov    esi,ebp
    0x208dcb2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dcb7: mov    BYTE PTR [rax],r14b
    0x208dcba: add    rsp,0x8
    0x208dcbe: pop    rbx
    0x208dcbf: pop    r14
    0x208dcc1: pop    r15
    0x208dcc3: pop    rbp
    0x208dcc4: ret
    */
    xp2::unimplemented(0x208dbb0);
}

// XP2 pending 0x208dcd0
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::KeepPromiseDontConvertEvaluator">) {
    /* XP2 assembly
    0x208dcd0: push   rbp
    0x208dcd1: push   r15
    0x208dcd3: push   r14
    0x208dcd5: push   rbx
    0x208dcd6: push   rax
    0x208dcd7: mov    r14d,edx
    0x208dcda: mov    ebp,esi
    0x208dcdc: mov    rbx,rdi
    0x208dcdf: lea    r15,[rbx+0x28]
    0x208dce3: mov    rdi,r15
    0x208dce6: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208dceb: test   ebp,ebp
    0x208dced: js     208ddda
    0x208dcf3: cmp    eax,ebp
    0x208dcf5: jl     208ddda
    0x208dcfb: mov    rax,QWORD PTR [rip+0x1a7928e]        # 3b06f90 <GameCore::AI::KeepPromiseDontConvertEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7afa0>
    0x208dd02: mov    QWORD PTR [rsp],rax
    0x208dd06: lea    rdi,[rbx+0x8]
    0x208dd0a: mov    esi,ebp
    0x208dd0c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dd11: mov    rsi,rsp
    0x208dd14: mov    rdi,rax
    0x208dd17: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208dd1c: mov    rax,QWORD PTR [rip+0x1a936f5]        # 3b21418 <GameCore::AI::KeepPromiseDontConvertEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a8dee8>
    0x208dd23: mov    QWORD PTR [rsp],rax
    0x208dd27: mov    rdi,r15
    0x208dd2a: mov    esi,ebp
    0x208dd2c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dd31: mov    rsi,rsp
    0x208dd34: mov    rdi,rax
    0x208dd37: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208dd3c: mov    rax,QWORD PTR [rip+0x1a81c55]        # 3b0f998 <GameCore::AI::KeepPromiseDontConvertEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a83908>
    0x208dd43: mov    QWORD PTR [rsp],rax
    0x208dd47: lea    rdi,[rbx+0x48]
    0x208dd4b: mov    esi,ebp
    0x208dd4d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dd52: mov    rsi,rsp
    0x208dd55: mov    rdi,rax
    0x208dd58: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208dd5d: mov    rax,QWORD PTR [rip+0x1a91a7c]        # 3b1f7e0 <GameCore::AI::KeepPromiseDontConvertEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a8c2a0>
    0x208dd64: mov    QWORD PTR [rsp],rax
    0x208dd68: lea    rdi,[rbx+0x68]
    0x208dd6c: mov    esi,ebp
    0x208dd6e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dd73: mov    rsi,rsp
    0x208dd76: mov    rdi,rax
    0x208dd79: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dd7e: mov    rax,QWORD PTR [rip+0x1a7a81b]        # 3b085a0 <GameCore::AI::KeepPromiseDontConvertEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7c4c0>
    0x208dd85: mov    QWORD PTR [rsp],rax
    0x208dd89: lea    rdi,[rbx+0x88]
    0x208dd90: mov    esi,ebp
    0x208dd92: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dd97: mov    rsi,rsp
    0x208dd9a: mov    rdi,rax
    0x208dd9d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dda2: mov    rax,QWORD PTR [rip+0x1a8cbd7]        # 3b1a980 <GameCore::AI::KeepPromiseDontConvertEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a87430>
    0x208dda9: mov    QWORD PTR [rsp],rax
    0x208ddad: lea    rdi,[rbx+0xa8]
    0x208ddb4: mov    esi,ebp
    0x208ddb6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ddbb: mov    rsi,rsp
    0x208ddbe: mov    rdi,rax
    0x208ddc1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208ddc6: add    rbx,0xc8
    0x208ddcd: mov    rdi,rbx
    0x208ddd0: mov    esi,ebp
    0x208ddd2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208ddd7: mov    BYTE PTR [rax],r14b
    0x208ddda: add    rsp,0x8
    0x208ddde: pop    rbx
    0x208dddf: pop    r14
    0x208dde1: pop    r15
    0x208dde3: pop    rbp
    0x208dde4: ret
    */
    xp2::unimplemented(0x208dcd0);
}

// XP2 pending 0x208ddf0
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::KeepPromiseDontDigArtifactsEvaluator">) {
    /* XP2 assembly
    0x208ddf0: push   rbp
    0x208ddf1: push   r15
    0x208ddf3: push   r14
    0x208ddf5: push   rbx
    0x208ddf6: push   rax
    0x208ddf7: mov    r14d,edx
    0x208ddfa: mov    ebp,esi
    0x208ddfc: mov    rbx,rdi
    0x208ddff: lea    r15,[rbx+0x28]
    0x208de03: mov    rdi,r15
    0x208de06: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208de0b: test   ebp,ebp
    0x208de0d: js     208defa
    0x208de13: cmp    eax,ebp
    0x208de15: jl     208defa
    0x208de1b: mov    rax,QWORD PTR [rip+0x1a7b93e]        # 3b09760 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7d670>
    0x208de22: mov    QWORD PTR [rsp],rax
    0x208de26: lea    rdi,[rbx+0x8]
    0x208de2a: mov    esi,ebp
    0x208de2c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208de31: mov    rsi,rsp
    0x208de34: mov    rdi,rax
    0x208de37: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208de3c: mov    rax,QWORD PTR [rip+0x1a7bf05]        # 3b09d48 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a767e8>
    0x208de43: mov    QWORD PTR [rsp],rax
    0x208de47: mov    rdi,r15
    0x208de4a: mov    esi,ebp
    0x208de4c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208de51: mov    rsi,rsp
    0x208de54: mov    rdi,rax
    0x208de57: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208de5c: mov    rax,QWORD PTR [rip+0x1a8f3d5]        # 3b1d238 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a910a8>
    0x208de63: mov    QWORD PTR [rsp],rax
    0x208de67: lea    rdi,[rbx+0x48]
    0x208de6b: mov    esi,ebp
    0x208de6d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208de72: mov    rsi,rsp
    0x208de75: mov    rdi,rax
    0x208de78: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208de7d: mov    rax,QWORD PTR [rip+0x1a8e134]        # 3b1bfb8 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a88a48>
    0x208de84: mov    QWORD PTR [rsp],rax
    0x208de88: lea    rdi,[rbx+0x68]
    0x208de8c: mov    esi,ebp
    0x208de8e: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208de93: mov    rsi,rsp
    0x208de96: mov    rdi,rax
    0x208de99: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208de9e: mov    rax,QWORD PTR [rip+0x1a90353]        # 3b1e1f8 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a92018>
    0x208dea5: mov    QWORD PTR [rsp],rax
    0x208dea9: lea    rdi,[rbx+0x88]
    0x208deb0: mov    esi,ebp
    0x208deb2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208deb7: mov    rsi,rsp
    0x208deba: mov    rdi,rax
    0x208debd: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dec2: mov    rax,QWORD PTR [rip+0x1a7db97]        # 3b0ba60 <GameCore::AI::KeepPromiseDontDigArtifactsEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a784e0>
    0x208dec9: mov    QWORD PTR [rsp],rax
    0x208decd: lea    rdi,[rbx+0xa8]
    0x208ded4: mov    esi,ebp
    0x208ded6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dedb: mov    rsi,rsp
    0x208dede: mov    rdi,rax
    0x208dee1: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208dee6: add    rbx,0xc8
    0x208deed: mov    rdi,rbx
    0x208def0: mov    esi,ebp
    0x208def2: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208def7: mov    BYTE PTR [rax],r14b
    0x208defa: add    rsp,0x8
    0x208defe: pop    rbx
    0x208deff: pop    r14
    0x208df01: pop    r15
    0x208df03: pop    rbp
    0x208df04: ret
    */
    xp2::unimplemented(0x208ddf0);
}

// XP2 pending 0x208df10
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::KeepPromiseDontSettleTooNearEvaluator">) {
    /* XP2 assembly
    0x208df10: push   rbp
    0x208df11: push   r15
    0x208df13: push   r14
    0x208df15: push   rbx
    0x208df16: push   rax
    0x208df17: mov    r14d,edx
    0x208df1a: mov    ebp,esi
    0x208df1c: mov    rbx,rdi
    0x208df1f: lea    r15,[rbx+0x28]
    0x208df23: mov    rdi,r15
    0x208df26: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208df2b: test   ebp,ebp
    0x208df2d: js     208e01a
    0x208df33: cmp    eax,ebp
    0x208df35: jl     208e01a
    0x208df3b: mov    rax,QWORD PTR [rip+0x1a7a966]        # 3b088a8 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7c6b8>
    0x208df42: mov    QWORD PTR [rsp],rax
    0x208df46: lea    rdi,[rbx+0x8]
    0x208df4a: mov    esi,ebp
    0x208df4c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208df51: mov    rsi,rsp
    0x208df54: mov    rdi,rax
    0x208df57: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208df5c: mov    rax,QWORD PTR [rip+0x1a7fe15]        # 3b0dd78 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7a7e8>
    0x208df63: mov    QWORD PTR [rsp],rax
    0x208df67: mov    rdi,r15
    0x208df6a: mov    esi,ebp
    0x208df6c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208df71: mov    rsi,rsp
    0x208df74: mov    rdi,rax
    0x208df77: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208df7c: mov    rax,QWORD PTR [rip+0x1a793ad]        # 3b07330 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a7b0a0>
    0x208df83: mov    QWORD PTR [rsp],rax
    0x208df87: lea    rdi,[rbx+0x48]
    0x208df8b: mov    esi,ebp
    0x208df8d: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208df92: mov    rsi,rsp
    0x208df95: mov    rdi,rax
    0x208df98: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208df9d: mov    rax,QWORD PTR [rip+0x1a81e5c]        # 3b0fe00 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7c860>
    0x208dfa4: mov    QWORD PTR [rsp],rax
    0x208dfa8: lea    rdi,[rbx+0x68]
    0x208dfac: mov    esi,ebp
    0x208dfae: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dfb3: mov    rsi,rsp
    0x208dfb6: mov    rdi,rax
    0x208dfb9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dfbe: mov    rax,QWORD PTR [rip+0x1a8e9eb]        # 3b1c9b0 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a906d0>
    0x208dfc5: mov    QWORD PTR [rsp],rax
    0x208dfc9: lea    rdi,[rbx+0x88]
    0x208dfd0: mov    esi,ebp
    0x208dfd2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dfd7: mov    rsi,rsp
    0x208dfda: mov    rdi,rax
    0x208dfdd: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208dfe2: mov    rax,QWORD PTR [rip+0x1a82027]        # 3b10010 <GameCore::AI::KeepPromiseDontSettleTooNearEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a7ca60>
    0x208dfe9: mov    QWORD PTR [rsp],rax
    0x208dfed: lea    rdi,[rbx+0xa8]
    0x208dff4: mov    esi,ebp
    0x208dff6: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208dffb: mov    rsi,rsp
    0x208dffe: mov    rdi,rax
    0x208e001: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208e006: add    rbx,0xc8
    0x208e00d: mov    rdi,rbx
    0x208e010: mov    esi,ebp
    0x208e012: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e017: mov    BYTE PTR [rax],r14b
    0x208e01a: add    rsp,0x8
    0x208e01e: pop    rbx
    0x208e01f: pop    r14
    0x208e021: pop    r15
    0x208e023: pop    rbp
    0x208e024: ret
    */
    xp2::unimplemented(0x208df10);
}

// XP2 pending 0x208e030
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::GrantInfluenceEvaluator">) {
    /* XP2 assembly
    0x208e030: push   rbp
    0x208e031: push   r15
    0x208e033: push   r14
    0x208e035: push   rbx
    0x208e036: push   rax
    0x208e037: mov    r14d,edx
    0x208e03a: mov    ebp,esi
    0x208e03c: mov    rbx,rdi
    0x208e03f: lea    r15,[rbx+0x28]
    0x208e043: mov    rdi,r15
    0x208e046: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208e04b: test   ebp,ebp
    0x208e04d: js     208e13a
    0x208e053: cmp    eax,ebp
    0x208e055: jl     208e13a
    0x208e05b: mov    rax,QWORD PTR [rip+0x1a7b296]        # 3b092f8 <GameCore::AI::GrantInfluenceEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a75d38>
    0x208e062: mov    QWORD PTR [rsp],rax
    0x208e066: lea    rdi,[rbx+0x8]
    0x208e06a: mov    esi,ebp
    0x208e06c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e071: mov    rsi,rsp
    0x208e074: mov    rdi,rax
    0x208e077: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208e07c: mov    rax,QWORD PTR [rip+0x1a7f5bd]        # 3b0d640 <GameCore::AI::GrantInfluenceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a81a80>
    0x208e083: mov    QWORD PTR [rsp],rax
    0x208e087: mov    rdi,r15
    0x208e08a: mov    esi,ebp
    0x208e08c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e091: mov    rsi,rsp
    0x208e094: mov    rdi,rax
    0x208e097: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208e09c: mov    rax,QWORD PTR [rip+0x1a83b2d]        # 3b11bd0 <GameCore::AI::GrantInfluenceEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a85db0>
    0x208e0a3: mov    QWORD PTR [rsp],rax
    0x208e0a7: lea    rdi,[rbx+0x48]
    0x208e0ab: mov    esi,ebp
    0x208e0ad: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e0b2: mov    rsi,rsp
    0x208e0b5: mov    rdi,rax
    0x208e0b8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208e0bd: mov    rax,QWORD PTR [rip+0x1a79ddc]        # 3b07ea0 <GameCore::AI::GrantInfluenceEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7c030>
    0x208e0c4: mov    QWORD PTR [rsp],rax
    0x208e0c8: lea    rdi,[rbx+0x68]
    0x208e0cc: mov    esi,ebp
    0x208e0ce: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e0d3: mov    rsi,rsp
    0x208e0d6: mov    rdi,rax
    0x208e0d9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208e0de: mov    rax,QWORD PTR [rip+0x1a7898b]        # 3b06a70 <GameCore::AI::GrantInfluenceEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7abf0>
    0x208e0e5: mov    QWORD PTR [rsp],rax
    0x208e0e9: lea    rdi,[rbx+0x88]
    0x208e0f0: mov    esi,ebp
    0x208e0f2: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e0f7: mov    rsi,rsp
    0x208e0fa: mov    rdi,rax
    0x208e0fd: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208e102: mov    rax,QWORD PTR [rip+0x1a86cd7]        # 3b14de0 <GameCore::AI::GrantInfluenceEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a81810>
    0x208e109: mov    QWORD PTR [rsp],rax
    0x208e10d: lea    rdi,[rbx+0xa8]
    0x208e114: mov    esi,ebp
    0x208e116: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e11b: mov    rsi,rsp
    0x208e11e: mov    rdi,rax
    0x208e121: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208e126: add    rbx,0xc8
    0x208e12d: mov    rdi,rbx
    0x208e130: mov    esi,ebp
    0x208e132: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e137: mov    BYTE PTR [rax],r14b
    0x208e13a: add    rsp,0x8
    0x208e13e: pop    rbx
    0x208e13f: pop    r14
    0x208e141: pop    r15
    0x208e143: pop    rbp
    0x208e144: ret
    */
    xp2::unimplemented(0x208e030);
}

// XP2 pending 0x208e150
void DiplomaticActionEvaluators::Associate(GameCore::AI::DiplomaticActions ACTION, bool reevaluateForDeals, xp2::Specialization<"GameCore::AI::MinorCivWarEvaluator">) {
    /* XP2 assembly
    0x208e150: push   rbp
    0x208e151: push   r15
    0x208e153: push   r14
    0x208e155: push   rbx
    0x208e156: push   rax
    0x208e157: mov    r14d,edx
    0x208e15a: mov    ebp,esi
    0x208e15c: mov    rbx,rdi
    0x208e15f: lea    r15,[rbx+0x28]
    0x208e163: mov    rdi,r15
    0x208e166: call   1f16570 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::size() const@plt>
    0x208e16b: test   ebp,ebp
    0x208e16d: js     208e25a
    0x208e173: cmp    eax,ebp
    0x208e175: jl     208e25a
    0x208e17b: mov    rax,QWORD PTR [rip+0x1a828ce]        # 3b10a50 <GameCore::AI::MinorCivWarEvaluator::Cost(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a7d470>
    0x208e182: mov    QWORD PTR [rsp],rax
    0x208e186: lea    rdi,[rbx+0x8]
    0x208e18a: mov    esi,ebp
    0x208e18c: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e191: mov    rsi,rsp
    0x208e194: mov    rdi,rax
    0x208e197: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208e19c: mov    rax,QWORD PTR [rip+0x1a83755]        # 3b118f8 <GameCore::AI::MinorCivWarEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)+0x1a864c8>
    0x208e1a3: mov    QWORD PTR [rsp],rax
    0x208e1a7: mov    rdi,r15
    0x208e1aa: mov    esi,ebp
    0x208e1ac: call   1eff600 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e1b1: mov    rsi,rsp
    0x208e1b4: mov    rdi,rax
    0x208e1b7: call   1e20e10 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*))@plt>
    0x208e1bc: mov    rax,QWORD PTR [rip+0x1a7f96d]        # 3b0db30 <GameCore::AI::MinorCivWarEvaluator::IsReady(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)+0x1a823f0>
    0x208e1c3: mov    QWORD PTR [rsp],rax
    0x208e1c7: lea    rdi,[rbx+0x48]
    0x208e1cb: mov    esi,ebp
    0x208e1cd: call   1e77d50 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e1d2: mov    rsi,rsp
    0x208e1d5: mov    rdi,rax
    0x208e1d8: call   1f4c250 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>& std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator=<bool (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool), void>(bool (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool))@plt>
    0x208e1dd: mov    rax,QWORD PTR [rip+0x1a7a374]        # 3b08558 <GameCore::AI::MinorCivWarEvaluator::PrepareAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a7cd88>
    0x208e1e4: mov    QWORD PTR [rsp],rax
    0x208e1e8: lea    rdi,[rbx+0x68]
    0x208e1ec: mov    esi,ebp
    0x208e1ee: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e1f3: mov    rsi,rsp
    0x208e1f6: mov    rdi,rax
    0x208e1f9: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208e1fe: mov    rax,QWORD PTR [rip+0x1a92373]        # 3b20578 <GameCore::AI::MinorCivWarEvaluator::TakeAction(GameCore::Player::Instance&, GameCore::Player::Instance const&)+0x1a94d78>
    0x208e205: mov    QWORD PTR [rsp],rax
    0x208e209: lea    rdi,[rbx+0x88]
    0x208e210: mov    esi,ebp
    0x208e212: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e217: mov    rsi,rsp
    0x208e21a: mov    rdi,rax
    0x208e21d: call   1f7df20 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>& std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator=<void (*)(GameCore::Player::Instance&, GameCore::Player::Instance const&), void>(void (*&&)(GameCore::Player::Instance&, GameCore::Player::Instance const&))@plt>
    0x208e222: mov    rax,QWORD PTR [rip+0x1a86fd7]        # 3b15200 <GameCore::AI::MinorCivWarEvaluator::EvaluateDeal(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)+0x1a81c10>
    0x208e229: mov    QWORD PTR [rsp],rax
    0x208e22d: lea    rdi,[rbx+0xa8]
    0x208e234: mov    esi,ebp
    0x208e236: call   1e7b700 <eastl::vector<std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e23b: mov    rsi,rsp
    0x208e23e: mov    rdi,rax
    0x208e241: call   1f5ecf0 <std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>& std::__1::function<FixedPointT<8u> (GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection)>::operator=<FixedPointT<8u> (*)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection), void>(FixedPointT<8u> (*&&)(GameCore::Player::Instance const&, GameCore::Player::Instance const&, int&, unsigned int&, GameCore::AI::DealDirection))@plt>
    0x208e246: add    rbx,0xc8
    0x208e24d: mov    rdi,rbx
    0x208e250: mov    esi,ebp
    0x208e252: call   1f41900 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e257: mov    BYTE PTR [rax],r14b
    0x208e25a: add    rsp,0x8
    0x208e25e: pop    rbx
    0x208e25f: pop    r14
    0x208e261: pop    r15
    0x208e263: pop    rbp
    0x208e264: ret
    */
    xp2::unimplemented(0x208e150);
}

// XP2 pending 0x208e620
bool DiplomaticActionEvaluators::MustReevaluate(GameCore::AI::DiplomaticActions action) const {
    /* XP2 assembly
    0x208e620: push   rbp
    0x208e621: push   rbx
    0x208e622: push   rax
    0x208e623: mov    ebp,esi
    0x208e625: mov    rbx,rdi
    0x208e628: cmp    ebp,0xffffffff
    0x208e62b: je     208e652
    0x208e62d: add    rbx,0xc8
    0x208e634: mov    rdi,rbx
    0x208e637: call   1f045f0 <eastl::vector<bool, eastl::allocator>::size() const@plt>
    0x208e63c: cmp    eax,ebp
    0x208e63e: jle    208e652
    0x208e640: mov    rdi,rbx
    0x208e643: mov    esi,ebp
    0x208e645: call   1ebecd0 <eastl::vector<bool, eastl::allocator>::operator[](unsigned int) const@plt>
    0x208e64a: cmp    BYTE PTR [rax],0x0
    0x208e64d: setne  al
    0x208e650: jmp    208e654
    0x208e652: xor    eax,eax
    0x208e654: add    rsp,0x8
    0x208e658: pop    rbx
    0x208e659: pop    rbp
    0x208e65a: ret
    */
    xp2::unimplemented(0x208e620);
}

// XP2 pending 0x208e670
bool DiplomaticActionEvaluators::IsReady(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, bool isPrep) const {
    /* XP2 assembly
    0x208e670: push   rbp
    0x208e671: push   r14
    0x208e673: push   rbx
    0x208e674: sub    rsp,0x30
    0x208e678: mov    ebp,r8d
    0x208e67b: mov    r14,rcx
    0x208e67e: mov    rbx,rdx
    0x208e681: cmp    esi,0xffffffff
    0x208e684: je     208e6b8
    0x208e686: add    rdi,0x48
    0x208e68a: call   1fac1b0 <eastl::vector<std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>, eastl::allocator>::operator[](unsigned int) const@plt>
    0x208e68f: mov    rdi,rsp
    0x208e692: mov    rsi,rax
    0x208e695: call   1e2be50 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::function(std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)> const&)@plt>
    0x208e69a: cmp    QWORD PTR [rsp+0x20],0x0
    0x208e6a0: je     208e6bc
    0x208e6a2: movzx  ecx,bpl
    0x208e6a6: mov    rdi,rsp
    0x208e6a9: mov    rsi,rbx
    0x208e6ac: mov    rdx,r14
    0x208e6af: call   1eedfa0 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::operator()(GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool) const@plt>
    0x208e6b4: mov    ebx,eax
    0x208e6b6: jmp    208e6be
    0x208e6b8: xor    ebx,ebx
    0x208e6ba: jmp    208e6c6
    0x208e6bc: xor    ebx,ebx
    0x208e6be: mov    rdi,rsp
    0x208e6c1: call   1eebe90 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::~function()@plt>
    0x208e6c6: mov    eax,ebx
    0x208e6c8: add    rsp,0x30
    0x208e6cc: pop    rbx
    0x208e6cd: pop    r14
    0x208e6cf: pop    rbp
    0x208e6d0: ret
    0x208e6d1: mov    rbx,rax
    0x208e6d4: mov    rdi,rsp
    0x208e6d7: call   1eebe90 <std::__1::function<bool (GameCore::Player::Instance const&, GameCore::Player::Instance const&, bool)>::~function()@plt>
    0x208e6dc: mov    rdi,rbx
    0x208e6df: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x208e670);
}

// XP2 pending 0x208e6f0
void DiplomaticActionEvaluators::PrepareForAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    /* XP2 assembly
    0x208e6f0: push   r14
    0x208e6f2: push   rbx
    0x208e6f3: sub    rsp,0x38
    0x208e6f7: mov    r14,rcx
    0x208e6fa: mov    rbx,rdx
    0x208e6fd: cmp    esi,0xffffffff
    0x208e700: je     208e734
    0x208e702: add    rdi,0x68
    0x208e706: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e70b: mov    rdi,rsp
    0x208e70e: mov    rsi,rax
    0x208e711: call   1f0a160 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::function(std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)> const&)@plt>
    0x208e716: cmp    QWORD PTR [rsp+0x20],0x0
    0x208e71c: je     208e72c
    0x208e71e: mov    rdi,rsp
    0x208e721: mov    rsi,rbx
    0x208e724: mov    rdx,r14
    0x208e727: call   1e3b3b0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator()(GameCore::Player::Instance&, GameCore::Player::Instance const&) const@plt>
    0x208e72c: mov    rdi,rsp
    0x208e72f: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e734: add    rsp,0x38
    0x208e738: pop    rbx
    0x208e739: pop    r14
    0x208e73b: ret
    0x208e73c: mov    rbx,rax
    0x208e73f: mov    rdi,rsp
    0x208e742: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e747: mov    rdi,rbx
    0x208e74a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x208e6f0);
}

// XP2 pending 0x208e750
void DiplomaticActionEvaluators::TakeAction(GameCore::AI::DiplomaticActions action, GameCore::Player::Instance & a, const GameCore::Player::Instance & b) {
    /* XP2 assembly
    0x208e750: push   r14
    0x208e752: push   rbx
    0x208e753: sub    rsp,0x38
    0x208e757: mov    r14,rcx
    0x208e75a: mov    rbx,rdx
    0x208e75d: cmp    esi,0xffffffff
    0x208e760: je     208e797
    0x208e762: add    rdi,0x88
    0x208e769: call   1f4ec50 <eastl::vector<std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>, eastl::allocator>::operator[](unsigned int)@plt>
    0x208e76e: mov    rdi,rsp
    0x208e771: mov    rsi,rax
    0x208e774: call   1f0a160 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::function(std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)> const&)@plt>
    0x208e779: cmp    QWORD PTR [rsp+0x20],0x0
    0x208e77f: je     208e78f
    0x208e781: mov    rdi,rsp
    0x208e784: mov    rsi,rbx
    0x208e787: mov    rdx,r14
    0x208e78a: call   1e3b3b0 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::operator()(GameCore::Player::Instance&, GameCore::Player::Instance const&) const@plt>
    0x208e78f: mov    rdi,rsp
    0x208e792: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e797: add    rsp,0x38
    0x208e79b: pop    rbx
    0x208e79c: pop    r14
    0x208e79e: ret
    0x208e79f: mov    rbx,rax
    0x208e7a2: mov    rdi,rsp
    0x208e7a5: call   1e2a880 <std::__1::function<void (GameCore::Player::Instance&, GameCore::Player::Instance const&)>::~function()@plt>
    0x208e7aa: mov    rdi,rbx
    0x208e7ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x208e750);
}

} // namespace xp2::GameCore::AI
