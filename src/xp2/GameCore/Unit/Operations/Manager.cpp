#include "xp2/GameCore/Unit/Operations/Manager.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da12a0
void Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x2da12a0: push   r15
    0x2da12a2: push   r14
    0x2da12a4: push   r12
    0x2da12a6: push   rbx
    0x2da12a7: sub    rsp,0x38
    0x2da12ab: mov    rbx,rsi
    0x2da12ae: mov    r14,rdi
    0x2da12b1: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2da12b6: mov    r15,rax
    0x2da12b9: mov    r12,rsp
    0x2da12bc: mov    rdi,r12
    0x2da12bf: mov    rsi,rbx
    0x2da12c2: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x2da12c7: mov    rdi,r15
    0x2da12ca: mov    rsi,r14
    0x2da12cd: mov    rdx,r12
    0x2da12d0: call   1eac6d0 <GameCore::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x2da12d5: mov    rcx,QWORD PTR [rip+0xd73194]        # 3b14470 <GameCore::Unit::Operations::Manager::ms_uiComponentIndex-0xec214>
    0x2da12dc: mov    DWORD PTR [rcx],eax
    0x2da12de: mov    rdi,rsp
    0x2da12e1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2da12e6: mov    rdi,r14
    0x2da12e9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2da12ee: mov    rcx,QWORD PTR [rip+0xd6b3e3]        # 3b0c6d8 <GameCore::Unit::Operations::Manager::ms_uiComponentID-0xfb640>
    0x2da12f5: mov    DWORD PTR [rcx],eax
    0x2da12f7: add    rsp,0x38
    0x2da12fb: pop    rbx
    0x2da12fc: pop    r12
    0x2da12fe: pop    r14
    0x2da1300: pop    r15
    0x2da1302: ret
    0x2da1303: mov    rbx,rax
    0x2da1306: mov    rdi,rsp
    0x2da1309: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x2da130e: mov    rdi,rbx
    0x2da1311: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2da12a0);
}

// XP2 pending 0x2da1320
GameCore::Unit::Operations::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2da1320: push   rbp
    0x2da1321: push   r14
    0x2da1323: push   rbx
    0x2da1324: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2da1329: mov    ebp,eax
    0x2da132b: lea    rdx,[rip+0x1f52c6]        # 2f965f8 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::MakeTradeRoute::ClassParameters>+0x58>
    0x2da1332: mov    edi,0x68
    0x2da1337: mov    ecx,0x25
    0x2da133c: mov    r8d,0x33
    0x2da1342: xor    r9d,r9d
    0x2da1345: mov    esi,ebp
    0x2da1347: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2da134c: mov    rbx,rax
    0x2da134f: xorps  xmm0,xmm0
    0x2da1352: movups XMMWORD PTR [rbx+0x50],xmm0
    0x2da1356: movups XMMWORD PTR [rbx+0x40],xmm0
    0x2da135a: movups XMMWORD PTR [rbx+0x30],xmm0
    0x2da135e: movups XMMWORD PTR [rbx+0x20],xmm0
    0x2da1362: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2da1366: movups XMMWORD PTR [rbx],xmm0
    0x2da1369: mov    QWORD PTR [rbx+0x60],0x0
    0x2da1371: mov    rdi,rbx
    0x2da1374: call   1e96880 <GameCore::Unit::Operations::Manager::Manager()@plt>
    0x2da1379: mov    rax,rbx
    0x2da137c: pop    rbx
    0x2da137d: pop    r14
    0x2da137f: pop    rbp
    0x2da1380: ret
    0x2da1381: mov    r14,rax
    0x2da1384: lea    rdx,[rip+0x1f526d]        # 2f965f8 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::MakeTradeRoute::ClassParameters>+0x58>
    0x2da138b: mov    ecx,0x25
    0x2da1390: mov    r8d,0x33
    0x2da1396: xor    r9d,r9d
    0x2da1399: mov    rdi,rbx
    0x2da139c: mov    esi,ebp
    0x2da139e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2da13a3: mov    rdi,r14
    0x2da13a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2da1320);
}

// XP2 pending 0x2da16b0
const char * Manager::GetHandlerName(GameCore::UnitOperationTypes eOperation) const {
    /* XP2 assembly
    0x2da16b0: mov    edi,esi
    0x2da16b2: jmp    1e74f60 <GameCore::Types::GetName(GameCore::UnitOperationTypes)@plt>
    */
    xp2::unimplemented(0x2da16b0);
}

// XP2 pending 0x2da2d40
xp2::Type<"Localization::String"> Manager::GetOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2da2d40: push   rbp
    0x2da2d41: push   r15
    0x2da2d43: push   r14
    0x2da2d45: push   r12
    0x2da2d47: push   rbx
    0x2da2d48: mov    r14,rcx
    0x2da2d4b: mov    ebp,edx
    0x2da2d4d: mov    rbx,rsi
    0x2da2d50: mov    r15,rdi
    0x2da2d53: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2da2d58: mov    rcx,QWORD PTR [rbx]
    0x2da2d5b: mov    r12,QWORD PTR [rcx+0x98]
    0x2da2d62: mov    rdi,rax
    0x2da2d65: mov    esi,ebp
    0x2da2d67: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x2da2d6c: mov    rdi,rax
    0x2da2d6f: call   1e6c680 <GameCore::Definition::UnitOperation::GetTypeHash() const@plt>
    0x2da2d74: mov    rdi,rbx
    0x2da2d77: mov    esi,eax
    0x2da2d79: call   r12
    0x2da2d7c: mov    rcx,QWORD PTR [rax]
    0x2da2d7f: mov    rdi,r15
    0x2da2d82: mov    rsi,rax
    0x2da2d85: mov    rdx,r14
    0x2da2d88: call   QWORD PTR [rcx+0xa0]
    0x2da2d8e: mov    rax,r15
    0x2da2d91: pop    rbx
    0x2da2d92: pop    r12
    0x2da2d94: pop    r14
    0x2da2d96: pop    r15
    0x2da2d98: pop    rbp
    0x2da2d99: ret
    */
    xp2::unimplemented(0x2da2d40);
}

// XP2 pending 0x2da2da0
xp2::Type<"Localization::String"> Manager::GetOperationDetailText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2da2da0: push   rbp
    0x2da2da1: push   r15
    0x2da2da3: push   r14
    0x2da2da5: push   r13
    0x2da2da7: push   r12
    0x2da2da9: push   rbx
    0x2da2daa: push   rax
    0x2da2dab: mov    r14,r8
    0x2da2dae: mov    r15,rcx
    0x2da2db1: mov    ebp,edx
    0x2da2db3: mov    rbx,rsi
    0x2da2db6: mov    r12,rdi
    0x2da2db9: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2da2dbe: mov    rcx,QWORD PTR [rbx]
    0x2da2dc1: mov    r13,QWORD PTR [rcx+0x98]
    0x2da2dc8: mov    rdi,rax
    0x2da2dcb: mov    esi,ebp
    0x2da2dcd: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x2da2dd2: mov    rdi,rax
    0x2da2dd5: call   1e6c680 <GameCore::Definition::UnitOperation::GetTypeHash() const@plt>
    0x2da2dda: mov    rdi,rbx
    0x2da2ddd: mov    esi,eax
    0x2da2ddf: call   r13
    0x2da2de2: mov    rbp,QWORD PTR [rax]
    0x2da2de5: mov    rdi,r12
    0x2da2de8: mov    rsi,rax
    0x2da2deb: mov    rdx,r15
    0x2da2dee: mov    rcx,r14
    0x2da2df1: call   QWORD PTR [rbp+0xa8]
    0x2da2df7: mov    rax,r12
    0x2da2dfa: add    rsp,0x8
    0x2da2dfe: pop    rbx
    0x2da2dff: pop    r12
    0x2da2e01: pop    r13
    0x2da2e03: pop    r14
    0x2da2e05: pop    r15
    0x2da2e07: pop    rbp
    0x2da2e08: ret
    */
    xp2::unimplemented(0x2da2da0);
}

// XP2 pending 0x2da3230
// XP2 pending 0x2da3260
Manager::~Manager() {
    /* XP2 assembly
    0x2da3230: push   rbx
    0x2da3231: mov    rbx,rdi
    0x2da3234: mov    rax,QWORD PTR [rip+0xd66865]        # 3b09aa0 <vtable for GameCore::Unit::Operations::Manager+0xa230>
    0x2da323b: add    rax,0x10
    0x2da323f: mov    QWORD PTR [rbx],rax
    0x2da3242: lea    rdi,[rbx+0x38]
    0x2da3246: call   1f672a0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::UnitOperationTypes>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::UnitOperationTypes> >, true, true>::~rbtree()@plt>
    0x2da324b: lea    rdi,[rbx+0x18]
    0x2da324f: call   1eece30 <eastl::vector<GameCore::Unit::Operations::BaseHandler*, eastl::allocator>::~vector()@plt>
    0x2da3254: mov    rdi,rbx
    0x2da3257: pop    rbx
    0x2da3258: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2da3260: push   rbx
    0x2da3261: mov    rbx,rdi
    0x2da3264: call   1f3aef0 <GameCore::Unit::Operations::Manager::~Manager()@plt>
    0x2da3269: mov    rdi,rbx
    0x2da326c: pop    rbx
    0x2da326d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da3230);
}

} // namespace xp2::GameCore::Unit::Operations
