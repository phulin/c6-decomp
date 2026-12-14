#include "xp2/GameCore/Unit/Sight/Manager.hpp"

namespace xp2::GameCore::Unit::Sight {

// XP2 pending 0x2c47a60
bool Manager::CanSeeDisplacedPlot(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * origin, const GameCore::Map::Plot::Instance * destination, int dX, int dY, bool firstPlot, bool outerRing) {
    /* XP2 assembly
    0x2c47a60: push   rbp
    0x2c47a61: push   r15
    0x2c47a63: push   r14
    0x2c47a65: push   r13
    0x2c47a67: push   r12
    0x2c47a69: push   rbx
    0x2c47a6a: sub    rsp,0xb8
    0x2c47a71: mov    r15d,r8d
    0x2c47a74: mov    r13d,ecx
    0x2c47a77: mov    rbx,rdx
    0x2c47a7a: mov    rbp,rsi
    0x2c47a7d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2c47a82: mov    r12,rax
    0x2c47a85: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2c47a8a: mov    QWORD PTR [rsp+0x30],rax
    0x2c47a8f: mov    r14b,0x1
    0x2c47a92: test   rbx,rbx
    0x2c47a95: je     2c47f90
    0x2c47a9b: mov    DWORD PTR [rsp+0x14],r13d
    0x2c47aa0: mov    DWORD PTR [rsp+0x2c],r15d
    0x2c47aa5: lea    r13,[rsp+0x70]
    0x2c47aaa: mov    rdi,r13
    0x2c47aad: mov    rsi,rbp
    0x2c47ab0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47ab5: mov    r15,rbp
    0x2c47ab8: mov    rbp,r12
    0x2c47abb: lea    r12,[rsp+0x50]
    0x2c47ac0: mov    rdi,r12
    0x2c47ac3: mov    rsi,rbx
    0x2c47ac6: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47acb: mov    rdi,rbp
    0x2c47ace: mov    rsi,r13
    0x2c47ad1: mov    rdx,r12
    0x2c47ad4: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2c47ad9: mov    ebx,eax
    0x2c47adb: lea    rdi,[rsp+0x70]
    0x2c47ae0: mov    esi,ebx
    0x2c47ae2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c47ae7: cmp    ebx,0x1
    0x2c47aea: jle    2c47f90
    0x2c47af0: mov    DWORD PTR [rsp+0x6c],ebx
    0x2c47af4: mov    QWORD PTR [rsp+0x40],rbp
    0x2c47af9: mov    r12,r15
    0x2c47afc: mov    rdi,r12
    0x2c47aff: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c47b04: mov    rdi,QWORD PTR [rsp+0x30]
    0x2c47b09: mov    esi,eax
    0x2c47b0b: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c47b10: mov    rdi,rax
    0x2c47b13: call   1e08560 <GameCore::Definition::Terrain::GetSightModifier() const@plt>
    0x2c47b18: mov    DWORD PTR [rsp+0x1c],eax
    0x2c47b1c: lea    rbx,[rsp+0x98]
    0x2c47b24: mov    rdi,rbx
    0x2c47b27: mov    esi,DWORD PTR [rsp+0x14]
    0x2c47b2b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c47b30: lea    r15,[rsp+0x50]
    0x2c47b35: lea    r13,[rsp+0x70]
    0x2c47b3a: mov    rdi,r15
    0x2c47b3d: mov    rsi,rbx
    0x2c47b40: mov    rdx,r13
    0x2c47b43: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2c47b48: lea    rbx,[rsp+0x90]
    0x2c47b50: mov    rdi,rbx
    0x2c47b53: mov    esi,DWORD PTR [rsp+0x2c]
    0x2c47b57: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c47b5c: lea    rbp,[rsp+0x28]
    0x2c47b61: mov    rdi,rbp
    0x2c47b64: mov    rsi,rbx
    0x2c47b67: mov    rdx,r13
    0x2c47b6a: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2c47b6f: lea    r14,[rsp+0x60]
    0x2c47b74: mov    rdi,r14
    0x2c47b77: mov    rsi,r15
    0x2c47b7a: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2c47b7f: lea    rdi,[rsp+0x38]
    0x2c47b84: mov    rsi,rbp
    0x2c47b87: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2c47b8c: lea    rbp,[rsp+0x20]
    0x2c47b91: mov    rdi,rbp
    0x2c47b94: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2c47b99: mov    esi,0x1
    0x2c47b9e: mov    rdi,rbp
    0x2c47ba1: call   1ed8ed0 <FixedPointT<8u>::SetRaw(int)@plt>
    0x2c47ba6: lea    r15,[rsp+0x10]
    0x2c47bab: movss  xmm0,DWORD PTR [rip+0x1b47a1]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2c47bb3: mov    rdi,r15
    0x2c47bb6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2c47bbb: lea    rbx,[rsp+0x88]
    0x2c47bc3: mov    rdi,rbx
    0x2c47bc6: mov    rsi,rbp
    0x2c47bc9: mov    rdx,r15
    0x2c47bcc: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2c47bd1: lea    rbp,[rsp+0x18]
    0x2c47bd6: mov    rdi,rbp
    0x2c47bd9: mov    rsi,rbx
    0x2c47bdc: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2c47be1: mov    rdi,r14
    0x2c47be4: mov    rsi,rbp
    0x2c47be7: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2c47bec: test   al,al
    0x2c47bee: je     2c47c2d
    0x2c47bf0: lea    rbx,[rsp+0x58]
    0x2c47bf5: movss  xmm0,DWORD PTR [rip+0x1b4757]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2c47bfd: mov    rdi,rbx
    0x2c47c00: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2c47c05: lea    rbp,[rsp+0x8]
    0x2c47c0a: lea    rsi,[rsp+0x20]
    0x2c47c0f: mov    rdi,rbp
    0x2c47c12: mov    rdx,rbx
    0x2c47c15: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47c1a: lea    rdi,[rsp+0x60]
    0x2c47c1f: mov    rsi,rbp
    0x2c47c22: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2c47c27: mov    DWORD PTR [rsp+0x14],eax
    0x2c47c2b: jmp    2c47c35
    0x2c47c2d: mov    DWORD PTR [rsp+0x14],0x0
    0x2c47c35: lea    rbx,[rsp+0x10]
    0x2c47c3a: movss  xmm0,DWORD PTR [rip+0x1b4712]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2c47c42: mov    rdi,rbx
    0x2c47c45: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2c47c4a: lea    rbp,[rsp+0x80]
    0x2c47c52: lea    rsi,[rsp+0x20]
    0x2c47c57: mov    rdi,rbp
    0x2c47c5a: mov    rdx,rbx
    0x2c47c5d: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2c47c62: lea    rbx,[rsp+0x18]
    0x2c47c67: mov    rdi,rbx
    0x2c47c6a: mov    rsi,rbp
    0x2c47c6d: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2c47c72: lea    rdi,[rsp+0x38]
    0x2c47c77: mov    rsi,rbx
    0x2c47c7a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2c47c7f: test   al,al
    0x2c47c81: mov    QWORD PTR [rsp+0x48],r12
    0x2c47c86: je     2c47cc3
    0x2c47c88: lea    rbx,[rsp+0x58]
    0x2c47c8d: movss  xmm0,DWORD PTR [rip+0x1b46bf]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2c47c95: mov    rdi,rbx
    0x2c47c98: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2c47c9d: lea    rbp,[rsp+0x8]
    0x2c47ca2: lea    rsi,[rsp+0x20]
    0x2c47ca7: mov    rdi,rbp
    0x2c47caa: mov    rdx,rbx
    0x2c47cad: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47cb2: lea    rdi,[rsp+0x38]
    0x2c47cb7: mov    rsi,rbp
    0x2c47cba: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2c47cbf: mov    ebp,eax
    0x2c47cc1: jmp    2c47cc5
    0x2c47cc3: xor    ebp,ebp
    0x2c47cc5: lea    rbx,[rsp+0x18]
    0x2c47cca: xor    esi,esi
    0x2c47ccc: mov    rdi,rbx
    0x2c47ccf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c47cd4: lea    rdi,[rsp+0x10]
    0x2c47cd9: xor    esi,esi
    0x2c47cdb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c47ce0: mov    eax,DWORD PTR [rsp+0x14]
    0x2c47ce4: mov    DWORD PTR [rsp+0x68],ebp
    0x2c47ce8: and    al,bpl
    0x2c47ceb: xor    al,0x1
    0x2c47ced: mov    BYTE PTR [rsp+0x2c],al
    0x2c47cf1: mov    r12d,0x1
    0x2c47cf7: lea    r13,[rsp+0x50]
    0x2c47cfc: nop    DWORD PTR [rax+0x0]
    0x2c47d00: mov    rdi,rbx
    0x2c47d03: mov    rsi,r13
    0x2c47d06: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2c47d0b: lea    rbp,[rsp+0x10]
    0x2c47d10: mov    rdi,rbp
    0x2c47d13: lea    rsi,[rsp+0x28]
    0x2c47d18: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2c47d1d: mov    rdi,rbx
    0x2c47d20: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47d25: mov    r14d,eax
    0x2c47d28: mov    rdi,rbp
    0x2c47d2b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47d30: mov    ebp,eax
    0x2c47d32: test   r12b,0x1
    0x2c47d36: sete   al
    0x2c47d39: or     al,BYTE PTR [rsp+0x2c]
    0x2c47d3d: je     2c47e10
    0x2c47d43: lea    rbx,[rsp+0xa8]
    0x2c47d4b: mov    rdi,rbx
    0x2c47d4e: mov    rsi,QWORD PTR [rsp+0x48]
    0x2c47d53: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47d58: mov    rdi,QWORD PTR [rsp+0x40]
    0x2c47d5d: mov    rsi,rbx
    0x2c47d60: mov    edx,r14d
    0x2c47d63: mov    ecx,ebp
    0x2c47d65: call   1e32ec0 <GameCore::Map::IInstance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x2c47d6a: test   rax,rax
    0x2c47d6d: je     2c47f00
    0x2c47d73: mov    rdi,rax
    0x2c47d76: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c47d7b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2c47d80: mov    esi,eax
    0x2c47d82: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c47d87: mov    rdi,rax
    0x2c47d8a: call   1e08560 <GameCore::Definition::Terrain::GetSightModifier() const@plt>
    0x2c47d8f: cmp    DWORD PTR [rsp+0x1c],eax
    0x2c47d93: setl   r13b
    0x2c47d97: test   r12b,0x1
    0x2c47d9b: je     2c47f6a
    0x2c47da1: test   r13b,r13b
    0x2c47da4: je     2c47f6a
    0x2c47daa: mov    r13b,0x1
    0x2c47dad: cmp    BYTE PTR [rsp+0x14],0x0
    0x2c47db2: je     2c47dd9
    0x2c47db4: lea    rbx,[rsp+0x8]
    0x2c47db9: mov    rdi,rbx
    0x2c47dbc: lea    rsi,[rsp+0x18]
    0x2c47dc1: lea    rdx,[rsp+0x50]
    0x2c47dc6: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47dcb: mov    rdi,rbx
    0x2c47dce: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47dd3: mov    r14d,eax
    0x2c47dd6: xor    r13d,r13d
    0x2c47dd9: cmp    BYTE PTR [rsp+0x68],0x0
    0x2c47dde: je     2c47f0f
    0x2c47de4: lea    rbx,[rsp+0x8]
    0x2c47de9: mov    rdi,rbx
    0x2c47dec: lea    rsi,[rsp+0x10]
    0x2c47df1: lea    rdx,[rsp+0x28]
    0x2c47df6: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47dfb: mov    rdi,rbx
    0x2c47dfe: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47e03: mov    ebp,eax
    0x2c47e05: xor    r13d,r13d
    0x2c47e08: jmp    2c47f14
    0x2c47e0d: nop    DWORD PTR [rax]
    0x2c47e10: lea    r15,[rsp+0x78]
    0x2c47e15: mov    rdi,r15
    0x2c47e18: mov    rsi,QWORD PTR [rsp+0x48]
    0x2c47e1d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47e22: mov    r15d,ebp
    0x2c47e25: lea    rbp,[rsp+0x8]
    0x2c47e2a: mov    rdi,rbp
    0x2c47e2d: mov    rsi,rbx
    0x2c47e30: mov    rdx,r13
    0x2c47e33: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47e38: mov    rdi,rbp
    0x2c47e3b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47e40: mov    rdi,QWORD PTR [rsp+0x40]
    0x2c47e45: lea    rsi,[rsp+0x78]
    0x2c47e4a: mov    edx,eax
    0x2c47e4c: mov    ecx,r15d
    0x2c47e4f: call   1e32ec0 <GameCore::Map::IInstance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x2c47e54: test   rax,rax
    0x2c47e57: je     2c47f8d
    0x2c47e5d: mov    rdi,rax
    0x2c47e60: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c47e65: mov    rdi,QWORD PTR [rsp+0x30]
    0x2c47e6a: mov    esi,eax
    0x2c47e6c: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c47e71: mov    rdi,rax
    0x2c47e74: call   1e08560 <GameCore::Definition::Terrain::GetSightModifier() const@plt>
    0x2c47e79: cmp    DWORD PTR [rsp+0x1c],eax
    0x2c47e7d: jge    2c47f6f
    0x2c47e83: lea    rbp,[rsp+0xb0]
    0x2c47e8b: mov    rdi,rbp
    0x2c47e8e: mov    rsi,QWORD PTR [rsp+0x48]
    0x2c47e93: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47e98: lea    rbx,[rsp+0x8]
    0x2c47e9d: mov    rdi,rbx
    0x2c47ea0: lea    rsi,[rsp+0x10]
    0x2c47ea5: lea    rdx,[rsp+0x28]
    0x2c47eaa: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47eaf: mov    rdi,rbx
    0x2c47eb2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47eb7: mov    rdi,QWORD PTR [rsp+0x40]
    0x2c47ebc: mov    rsi,rbp
    0x2c47ebf: mov    edx,r14d
    0x2c47ec2: mov    ecx,eax
    0x2c47ec4: call   1e32ec0 <GameCore::Map::IInstance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x2c47ec9: test   rax,rax
    0x2c47ecc: je     2c47f6f
    0x2c47ed2: mov    rdi,rax
    0x2c47ed5: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c47eda: mov    rdi,QWORD PTR [rsp+0x30]
    0x2c47edf: mov    esi,eax
    0x2c47ee1: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c47ee6: mov    rdi,rax
    0x2c47ee9: call   1e08560 <GameCore::Definition::Terrain::GetSightModifier() const@plt>
    0x2c47eee: cmp    DWORD PTR [rsp+0x1c],eax
    0x2c47ef2: setl   r13b
    0x2c47ef6: test   r13b,r13b
    0x2c47ef9: je     2c47f6f
    0x2c47efb: jmp    2c47f8d
    0x2c47f00: mov    r13b,0x1
    0x2c47f03: test   r12b,0x1
    0x2c47f07: jne    2c47da1
    0x2c47f0d: jmp    2c47f6a
    0x2c47f0f: test   r13b,r13b
    0x2c47f12: jne    2c47f6a
    0x2c47f14: lea    rbx,[rsp+0xa0]
    0x2c47f1c: mov    rdi,rbx
    0x2c47f1f: mov    rsi,QWORD PTR [rsp+0x48]
    0x2c47f24: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47f29: mov    rdi,QWORD PTR [rsp+0x40]
    0x2c47f2e: mov    rsi,rbx
    0x2c47f31: mov    edx,r14d
    0x2c47f34: mov    ecx,ebp
    0x2c47f36: call   1e32ec0 <GameCore::Map::IInstance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x2c47f3b: test   rax,rax
    0x2c47f3e: je     2c47f8d
    0x2c47f40: mov    rdi,rax
    0x2c47f43: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c47f48: mov    rdi,QWORD PTR [rsp+0x30]
    0x2c47f4d: mov    esi,eax
    0x2c47f4f: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c47f54: mov    rdi,rax
    0x2c47f57: call   1e08560 <GameCore::Definition::Terrain::GetSightModifier() const@plt>
    0x2c47f5c: mov    cl,0x1
    0x2c47f5e: cmp    DWORD PTR [rsp+0x1c],eax
    0x2c47f62: jl     2c47f67
    0x2c47f64: mov    ecx,r13d
    0x2c47f67: mov    r13d,ecx
    0x2c47f6a: test   r13b,r13b
    0x2c47f6d: jne    2c47f8d
    0x2c47f6f: add    r12d,0x1
    0x2c47f73: cmp    r12d,DWORD PTR [rsp+0x6c]
    0x2c47f78: lea    r13,[rsp+0x50]
    0x2c47f7d: lea    rbx,[rsp+0x18]
    0x2c47f82: jl     2c47d00
    0x2c47f88: mov    r14b,0x1
    0x2c47f8b: jmp    2c47f90
    0x2c47f8d: xor    r14d,r14d
    0x2c47f90: mov    eax,r14d
    0x2c47f93: add    rsp,0xb8
    0x2c47f9a: pop    rbx
    0x2c47f9b: pop    r12
    0x2c47f9d: pop    r13
    0x2c47f9f: pop    r14
    0x2c47fa1: pop    r15
    0x2c47fa3: pop    rbp
    0x2c47fa4: ret
    */
    xp2::unimplemented(0x2c47a60);
}

} // namespace xp2::GameCore::Unit::Sight
