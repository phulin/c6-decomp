#include "xp2/GameCore/Game/Economic/Manager.hpp"

namespace xp2::GameCore::Game::Economic {

// XP2 pending 0x2646990
Manager::~Manager() {
    /* XP2 assembly
    0x2646990: push   rbx
    0x2646991: mov    rbx,rdi
    0x2646994: call   1f594d0 <GameCore::Game::Economic::Manager::~Manager()@plt>
    0x2646999: mov    rdi,rbx
    0x264699c: pop    rbx
    0x264699d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2646990);
}

// XP2 pending 0x26471e0
void Manager::HandleLogging(String::Basic sEventType, GameCore::ResourceTypes eResource, int iAmount, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x26471e0: push   rbp
    0x26471e1: push   r15
    0x26471e3: push   r14
    0x26471e5: push   r13
    0x26471e7: push   r12
    0x26471e9: push   rbx
    0x26471ea: sub    rsp,0x18
    0x26471ee: mov    r15d,r8d
    0x26471f1: mov    r14d,ecx
    0x26471f4: mov    ebp,edx
    0x26471f6: mov    r12,rsi
    0x26471f9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26471fe: mov    rcx,QWORD PTR [rax]
    0x2647201: mov    esi,0x3a65e180
    0x2647206: mov    rdi,rax
    0x2647209: call   QWORD PTR [rcx+0x48]
    0x264720c: mov    rbx,rax
    0x264720f: test   rbx,rbx
    0x2647212: je     264729e
    0x2647218: mov    rax,QWORD PTR [rbx]
    0x264721b: mov    rdi,rbx
    0x264721e: call   QWORD PTR [rax+0x38]
    0x2647221: cmp    ebp,0xffffffff
    0x2647224: je     264729e
    0x2647226: test   al,al
    0x2647228: je     264729e
    0x264722a: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x264722f: mov    rdi,rax
    0x2647232: mov    esi,ebp
    0x2647234: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2647239: mov    rbp,rax
    0x264723c: mov    rax,QWORD PTR [rbx]
    0x264723f: mov    rax,QWORD PTR [rax+0x10]
    0x2647243: mov    QWORD PTR [rsp+0x10],rax
    0x2647248: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x264724d: mov    rdi,rax
    0x2647250: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2647255: mov    r13d,eax
    0x2647258: mov    rdi,r12
    0x264725b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2647260: mov    r12,rax
    0x2647263: mov    rdi,rbp
    0x2647266: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x264726b: mov    rbp,rax
    0x264726e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2647273: mov    rdi,rax
    0x2647276: mov    esi,r15d
    0x2647279: call   1ee6e10 <GameCore::Player::Manager::GetCivilizationName(GameCore::PlayerTypes) const@plt>
    0x264727e: mov    QWORD PTR [rsp],rax
    0x2647282: lea    rsi,[rip+0x8a8e87]        # 2ef0110 <typeinfo name for GameCore::Game::Economic::Manager+0x5f0>
    0x2647289: xor    eax,eax
    0x264728b: mov    rdi,rbx
    0x264728e: mov    edx,r13d
    0x2647291: mov    rcx,r12
    0x2647294: mov    r8,rbp
    0x2647297: mov    r9d,r14d
    0x264729a: call   QWORD PTR [rsp+0x10]
    0x264729e: add    rsp,0x18
    0x26472a2: pop    rbx
    0x26472a3: pop    r12
    0x26472a5: pop    r13
    0x26472a7: pop    r14
    0x26472a9: pop    r15
    0x26472ab: pop    rbp
    0x26472ac: ret
    */
    xp2::unimplemented(0x26471e0);
}

} // namespace xp2::GameCore::Game::Economic
