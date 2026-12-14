#include "GameCore/AI/UnitInfluenceJob.hpp"

#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"

#include <algorithm>
#include <atomic>
#include <stdexcept>

namespace GameCore::AI {

// Linux XP2 RVA 0x2142af0
UnitInfluenceJob::UnitInfluenceJob() {
    m_pkInfluenceLock = nullptr;
    m_paUnits = nullptr;
    m_paAvailableUnits = nullptr;
    m_paInfluence = nullptr;
}

// Linux XP2 RVA 0x2142b20
void UnitInfluenceJob::Intialize(GameCore::PlayerTypes eForPlayer, UnitVector* paUnits, AvailableUnitsVector* paAvailableUnits, InfluenceVector* paInfluence, InfluenceVector* paReligiousInfluence, Platform::CriticalSection * pkInfluenceLock) {
    m_eForPlayer = eForPlayer;
    m_paUnits = paUnits;
    m_paAvailableUnits = paAvailableUnits;
    m_paInfluence = paInfluence;
    m_paReligiousInfluence = paReligiousInfluence;
    m_pkInfluenceLock = pkInfluenceLock;
}

// Linux XP2 RVA 0x2142b40
void UnitInfluenceJob::ExecuteIndex(unsigned int uiIndex) {
    /* XP2 assembly
    0x2142b40: push   rbp
    0x2142b41: push   r15
    0x2142b43: push   r14
    0x2142b45: push   r13
    0x2142b47: push   r12
    0x2142b49: push   rbx
    0x2142b4a: sub    rsp,0xd8
    0x2142b51: mov    r13,rdi
    0x2142b54: mov    rdi,QWORD PTR [r13+0x30]
    0x2142b58: mov    esi,esi
    0x2142b5a: call   1e48980 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x2142b5f: mov    rbx,QWORD PTR [rax]
    0x2142b62: mov    rdi,rbx
    0x2142b65: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2142b6a: mov    r14d,eax
    0x2142b6d: mov    rdi,rbx
    0x2142b70: call   1fb8db0 <GameCore::Unit::Instance::GetMaxMoves() const@plt>
    0x2142b75: mov    rdi,rbx
    0x2142b78: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2142b7d: mov    ebp,eax
    0x2142b7f: xor    esi,esi
    0x2142b81: mov    rdi,rbx
    0x2142b84: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2142b89: mov    r15d,eax
    0x2142b8c: mov    rdi,rbx
    0x2142b8f: test   ebp,ebp
    0x2142b91: jle    2142bcb
    0x2142b93: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2142b98: mov    ebp,eax
    0x2142b9a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2142b9f: mov    rdi,rax
    0x2142ba2: call   1e06630 <GameCore::Game::GlobalParameters::COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER() const@plt>
    0x2142ba7: sub    ebp,eax
    0x2142ba9: cmp    r15d,ebp
    0x2142bac: jg     2142bd5
    0x2142bae: mov    rdi,rbx
    0x2142bb1: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x2142bb6: mov    r12d,eax
    0x2142bb9: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2142bbe: mov    rdi,rax
    0x2142bc1: call   1e06630 <GameCore::Game::GlobalParameters::COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER() const@plt>
    0x2142bc6: sub    r12d,eax
    0x2142bc9: jmp    2142bec
    0x2142bcb: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2142bd0: cmp    r15d,eax
    0x2142bd3: jle    2142be1
    0x2142bd5: xor    esi,esi
    0x2142bd7: mov    rdi,rbx
    0x2142bda: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2142bdf: jmp    2142be9
    0x2142be1: mov    rdi,rbx
    0x2142be4: call   1e0bfc0 <GameCore::Unit::Instance::GetRangedCombat() const@plt>
    0x2142be9: mov    r12d,eax
    0x2142bec: mov    rdi,rbx
    0x2142bef: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2142bf4: mov    rdi,rax
    0x2142bf7: call   1fb8cd0 <GameCore::Unit::Religion::GetSpreadCharges() const@plt>
    0x2142bfc: test   eax,eax
    0x2142bfe: jle    2142c18
    0x2142c00: mov    rdi,rbx
    0x2142c03: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2142c08: mov    rdi,rax
    0x2142c0b: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x2142c10: mov    r12d,eax
    0x2142c13: mov    bpl,0x1
    0x2142c16: jmp    2142c1a
    0x2142c18: xor    ebp,ebp
    0x2142c1a: mov    rdi,rbx
    0x2142c1d: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x2142c22: mov    DWORD PTR [rsp+0x4],eax
    0x2142c26: mov    rdi,rbx
    0x2142c29: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2142c2e: lea    rdi,[rsp+0x28]
    0x2142c33: mov    rsi,rax
    0x2142c36: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2142c3b: lea    rdi,[rsp+0x40]
    0x2142c40: call   1f8be20 <GameCore::AI::Planning::PlotsOnly::PlotsOnly()@plt>
    0x2142c45: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2142c4a: mov    QWORD PTR [rsp+0x8],rax
    0x2142c4f: mov    rdi,rbx
    0x2142c52: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x2142c57: cmp    eax,0x1
    0x2142c5a: jne    2142c9e
    0x2142c5c: mov    rdi,QWORD PTR [r13+0x50]
    0x2142c60: test   rdi,rdi
    0x2142c63: je     2142c6a
    0x2142c65: call   1f0b7c0 <Platform::CriticalSection::Enter()@plt>
    0x2142c6a: mov    rax,r13
    0x2142c6d: mov    r13d,r12d
    0x2142c70: mov    r12,rax
    0x2142c73: mov    r14d,DWORD PTR [rsp+0x4]
    0x2142c78: mov    eax,r14d
    0x2142c7b: neg    eax
    0x2142c7d: cmp    r14d,eax
    0x2142c80: jge    214309d
    0x2142c86: mov    rdi,QWORD PTR [r12+0x50]
    0x2142c8b: test   rdi,rdi
    0x2142c8e: je     2143081
    0x2142c94: call   1fae9f0 <Platform::CriticalSection::Leave()@plt>
    0x2142c99: jmp    2143081
    0x2142c9e: xor    edx,edx
    0x2142ca0: test   r14d,r14d
    0x2142ca3: setg   dl
    0x2142ca6: lea    rdi,[rsp+0x40]
    0x2142cab: mov    ecx,0x1
    0x2142cb0: mov    rsi,rbx
    0x2142cb3: call   1f32e00 <GameCore::AI::Planning::PlotsOnly::Initialize(GameCore::Unit::Instance const*, bool, int)@plt>
    0x2142cb8: mov    rdi,rbx
    0x2142cbb: call   1e58530 <GameCore::Unit::Instance::GetFormation() const@plt>
    0x2142cc0: lea    rsi,[rsp+0x40]
    0x2142cc5: mov    edx,0x1
    0x2142cca: mov    ecx,0x1
    0x2142ccf: mov    r8d,0x311
    0x2142cd5: mov    rdi,rax
    0x2142cd8: call   1edf2f0 <void GameCore::Formation::Movement::BreadthFirstSearch<GameCore::AI::Planning::PlotsOnly>(GameCore::Formation::Instance const*, GameCore::AI::Planning::PlotsOnly&, bool, int, unsigned int)@plt>
    0x2142cdd: lea    rdi,[rsp+0x60]
    0x2142ce2: call   1f42af0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2142ce7: lea    rdi,[rsp+0x60]
    0x2142cec: mov    esi,0x24
    0x2142cf1: call   1f616d0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2142cf6: mov    r15,r13
    0x2142cf9: mov    QWORD PTR [rsp+0x88],rbx
    0x2142d01: lea    rdi,[rsp+0x40]
    0x2142d06: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2142d0b: mov    r13,rax
    0x2142d0e: mov    DWORD PTR [rsp+0x38],ebp
    0x2142d12: lea    rdi,[rsp+0x40]
    0x2142d17: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2142d1c: mov    r14,rax
    0x2142d1f: cmp    r13,r14
    0x2142d22: mov    ebx,DWORD PTR [rsp+0x4]
    0x2142d26: je     2142efd
    0x2142d2c: mov    ebp,ebx
    0x2142d2e: neg    ebp
    0x2142d30: lea    rdx,[rsp+0x28]
    0x2142d35: mov    QWORD PTR [rsp+0x80],r15
    0x2142d3d: mov    DWORD PTR [rsp+0x34],r12d
    0x2142d42: mov    QWORD PTR [rsp+0x78],r14
    0x2142d47: mov    DWORD PTR [rsp+0x3c],ebp
    0x2142d4b: jmp    2142ec0
    0x2142d50: mov    rdi,rbp
    0x2142d53: mov    rsi,r13
    0x2142d56: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2142d5b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2142d60: mov    rsi,rbp
    0x2142d63: mov    rdx,QWORD PTR [rsp+0x10]
    0x2142d68: mov    ecx,r12d
    0x2142d6b: mov    r15d,ebx
    0x2142d6e: mov    r8d,ebx
    0x2142d71: call   1f786b0 <GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x2142d76: mov    r13,rax
    0x2142d79: test   r13,r13
    0x2142d7c: je     2142e70
    0x2142d82: lea    rdi,[rsp+0x40]
    0x2142d87: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2142d8c: mov    r14,rax
    0x2142d8f: lea    rdi,[rsp+0x40]
    0x2142d94: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2142d99: mov    rbx,rax
    0x2142d9c: lea    rdi,[rsp+0x20]
    0x2142da1: mov    rsi,r13
    0x2142da4: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2142da9: cmp    r14,rbx
    0x2142dac: je     2142dca
    0x2142dae: xchg   ax,ax
    0x2142db0: mov    rdi,r14
    0x2142db3: lea    rsi,[rsp+0x20]
    0x2142db8: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2142dbd: test   al,al
    0x2142dbf: jne    2142dca
    0x2142dc1: add    r14,0x8
    0x2142dc5: cmp    rbx,r14
    0x2142dc8: jne    2142db0
    0x2142dca: lea    rdi,[rsp+0x40]
    0x2142dcf: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2142dd4: cmp    r14,rax
    0x2142dd7: jne    2142e70
    0x2142ddd: lea    rbp,[rsp+0x60]
    0x2142de2: mov    rdi,rbp
    0x2142de5: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2142dea: mov    rbx,rax
    0x2142ded: mov    rdi,rbp
    0x2142df0: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2142df5: mov    rbp,rax
    0x2142df8: lea    r14,[rsp+0x20]
    0x2142dfd: mov    rdi,r14
    0x2142e00: mov    rsi,r13
    0x2142e03: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2142e08: cmp    rbx,rbp
    0x2142e0b: je     2142e28
    0x2142e0d: nop    DWORD PTR [rax]
    0x2142e10: mov    rdi,rbx
    0x2142e13: mov    rsi,r14
    0x2142e16: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2142e1b: test   al,al
    0x2142e1d: jne    2142e28
    0x2142e1f: add    rbx,0x8
    0x2142e23: cmp    rbp,rbx
    0x2142e26: jne    2142e10
    0x2142e28: lea    rdi,[rsp+0x60]
    0x2142e2d: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2142e32: cmp    rbx,rax
    0x2142e35: mov    r15d,DWORD PTR [rsp+0x4]
    0x2142e3a: lea    rbp,[rsp+0x90]
    0x2142e42: jne    2142e70
    0x2142e44: lea    rbx,[rsp+0x20]
    0x2142e49: mov    rdi,rbx
    0x2142e4c: mov    rsi,r13
    0x2142e4f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2142e54: lea    rdi,[rsp+0x60]
    0x2142e59: mov    rsi,rbx
    0x2142e5c: call   1e480e0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlotCoord&&)@plt>
    0x2142e61: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2142e70: lea    eax,[r12+0x1]
    0x2142e75: mov    ebx,r15d
    0x2142e78: cmp    r12d,ebx
    0x2142e7b: mov    r12d,eax
    0x2142e7e: mov    r13,QWORD PTR [rsp+0x18]
    0x2142e83: jl     2142d50
    0x2142e89: jmp    2142ea3
    0x2142e8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2142e90: mov    r12d,ebp
    0x2142e93: cmp    ebx,ebp
    0x2142e95: lea    rbp,[rsp+0x90]
    0x2142e9d: jge    2142d50
    0x2142ea3: mov    rcx,QWORD PTR [rsp+0x10]
    0x2142ea8: lea    eax,[rcx+0x1]
    0x2142eab: cmp    ecx,ebx
    0x2142ead: mov    QWORD PTR [rsp+0x10],rax
    0x2142eb2: mov    ebp,DWORD PTR [rsp+0x3c]
    0x2142eb6: jl     2142e90
    0x2142eb8: jmp    2142edd
    0x2142eba: nop    WORD PTR [rax+rax*1+0x0]
    0x2142ec0: mov    rdi,QWORD PTR [rsp+0x8]
    0x2142ec5: mov    rsi,r13
    0x2142ec8: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2142ecd: mov    eax,ebp
    0x2142ecf: mov    QWORD PTR [rsp+0x10],rax
    0x2142ed4: cmp    ebx,ebp
    0x2142ed6: mov    QWORD PTR [rsp+0x18],r13
    0x2142edb: jge    2142e90
    0x2142edd: add    r13,0x8
    0x2142ee1: mov    r14,QWORD PTR [rsp+0x78]
    0x2142ee6: cmp    r13,r14
    0x2142ee9: mov    r15,QWORD PTR [rsp+0x80]
    0x2142ef1: mov    r12d,DWORD PTR [rsp+0x34]
    0x2142ef6: lea    rdx,[rsp+0x28]
    0x2142efb: jne    2142ec0
    0x2142efd: mov    rdi,QWORD PTR [rsp+0x88]
    0x2142f05: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x2142f0a: mov    r13,r15
    0x2142f0d: mov    rdi,rax
    0x2142f10: call   1ecf330 <GameCore::Unit::CombatModifiers::CanConductRaid() const@plt>
    0x2142f15: test   al,al
    0x2142f17: je     2142f81
    0x2142f19: lea    rdi,[rsp+0x40]
    0x2142f1e: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2142f23: mov    rbx,rax
    0x2142f26: lea    rdi,[rsp+0x40]
    0x2142f2b: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2142f30: mov    r14,rax
    0x2142f33: cmp    rbx,r14
    0x2142f36: je     2142f81
    0x2142f38: lea    rbp,[rsp+0xa0]
    0x2142f40: lea    r15,[rsp+0x60]
    0x2142f45: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2142f50: mov    rdi,rbp
    0x2142f53: mov    rsi,r15
    0x2142f56: call   1e94dd0 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::UnitInfluenceJob::ExecuteIndex(unsigned int)::{lambda(GameCore::Map::Plot::Instance const*)#1}, void>(GameCore::AI::UnitInfluenceJob::ExecuteIndex(unsigned int)::{lambda(GameCore::Map::Plot::Instance const*)#1})@plt>
    0x2142f5b: mov    edx,0x1
    0x2142f60: mov    rdi,QWORD PTR [rsp+0x8]
    0x2142f65: mov    rsi,rbx
    0x2142f68: mov    rcx,rbp
    0x2142f6b: call   1e78ac0 <GameCore::Map::IInstance::IterateRing(GameCore::PlotCoord const&, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2142f70: mov    rdi,rbp
    0x2142f73: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2142f78: add    rbx,0x8
    0x2142f7c: cmp    r14,rbx
    0x2142f7f: jne    2142f50
    0x2142f81: mov    rdi,QWORD PTR [r13+0x50]
    0x2142f85: test   rdi,rdi
    0x2142f88: mov    r15d,DWORD PTR [rsp+0x38]
    0x2142f8d: je     2142f94
    0x2142f8f: call   1f0b7c0 <Platform::CriticalSection::Enter()@plt>
    0x2142f94: lea    rdi,[rsp+0x40]
    0x2142f99: call   1eee250 <GameCore::AI::Planning::PlotsOnly::begin()@plt>
    0x2142f9e: mov    rbx,rax
    0x2142fa1: lea    rdi,[rsp+0x40]
    0x2142fa6: call   1ebcfc0 <GameCore::AI::Planning::PlotsOnly::end()@plt>
    0x2142fab: mov    r14,rax
    0x2142fae: cmp    rbx,r14
    0x2142fb1: je     2143019
    0x2142fb3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2142fc0: test   r15b,r15b
    0x2142fc3: je     2142ff0
    0x2142fc5: mov    rbp,QWORD PTR [r13+0x48]
    0x2142fc9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2142fce: mov    rsi,rbx
    0x2142fd1: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2142fd6: movsxd rsi,eax
    0x2142fd9: mov    rdi,rbp
    0x2142fdc: call   1e2fb10 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x2142fe1: jmp    214300c
    0x2142fe3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2142ff0: mov    rbp,QWORD PTR [r13+0x40]
    0x2142ff4: mov    rdi,QWORD PTR [rsp+0x8]
    0x2142ff9: mov    rsi,rbx
    0x2142ffc: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2143001: movsxd rsi,eax
    0x2143004: mov    rdi,rbp
    0x2143007: call   1e2fb10 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x214300c: add    WORD PTR [rax],r12w
    0x2143010: add    rbx,0x8
    0x2143014: cmp    r14,rbx
    0x2143017: jne    2142fc0
    0x2143019: lea    rbp,[rsp+0x60]
    0x214301e: mov    rdi,rbp
    0x2143021: call   1e08160 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2143026: mov    rbx,rax
    0x2143029: mov    rdi,rbp
    0x214302c: call   1edd650 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2143031: mov    r14,rax
    0x2143034: cmp    rbx,r14
    0x2143037: je     2143069
    0x2143039: nop    DWORD PTR [rax+0x0]
    0x2143040: mov    rbp,QWORD PTR [r13+0x40]
    0x2143044: mov    rdi,QWORD PTR [rsp+0x8]
    0x2143049: mov    rsi,rbx
    0x214304c: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2143051: movsxd rsi,eax
    0x2143054: mov    rdi,rbp
    0x2143057: call   1e2fb10 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x214305c: add    WORD PTR [rax],r12w
    0x2143060: add    rbx,0x8
    0x2143064: cmp    r14,rbx
    0x2143067: jne    2143040
    0x2143069: mov    rdi,QWORD PTR [r13+0x50]
    0x214306d: test   rdi,rdi
    0x2143070: je     2143077
    0x2143072: call   1fae9f0 <Platform::CriticalSection::Leave()@plt>
    0x2143077: lea    rdi,[rsp+0x60]
    0x214307c: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2143081: lea    rdi,[rsp+0x40]
    0x2143086: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x214308b: add    rsp,0xd8
    0x2143092: pop    rbx
    0x2143093: pop    r12
    0x2143095: pop    r13
    0x2143097: pop    r14
    0x2143099: pop    r15
    0x214309b: pop    rbp
    0x214309c: ret
    0x214309d: mov    ecx,r14d
    0x21430a0: not    ecx
    0x21430a2: mov    DWORD PTR [rsp+0x10],ecx
    0x21430a6: lea    r15,[rsp+0x98]
    0x21430ae: mov    ebx,eax
    0x21430b0: mov    DWORD PTR [rsp+0x18],eax
    0x21430b4: mov    ebp,DWORD PTR [rsp+0x10]
    0x21430b8: cmp    r14d,eax
    0x21430bb: jl     2143103
    0x21430bd: nop    DWORD PTR [rax]
    0x21430c0: add    ebp,0x1
    0x21430c3: mov    rdi,r15
    0x21430c6: lea    rsi,[rsp+0x28]
    0x21430cb: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21430d0: mov    rdi,QWORD PTR [rsp+0x8]
    0x21430d5: mov    rsi,r15
    0x21430d8: mov    edx,ebx
    0x21430da: mov    ecx,ebp
    0x21430dc: mov    r8d,r14d
    0x21430df: call   1fb2e20 <GameCore::Map::IInstance::GetPlotIndexFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x21430e4: test   eax,eax
    0x21430e6: js     21430f9
    0x21430e8: mov    rdi,QWORD PTR [r12+0x40]
    0x21430ed: movsxd rsi,eax
    0x21430f0: call   1e2fb10 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long)@plt>
    0x21430f5: add    WORD PTR [rax],r13w
    0x21430f9: mov    r14d,DWORD PTR [rsp+0x4]
    0x21430fe: cmp    ebp,r14d
    0x2143101: jl     21430c0
    0x2143103: lea    eax,[rbx+0x1]
    0x2143106: cmp    ebx,r14d
    0x2143109: mov    ebx,eax
    0x214310b: mov    eax,DWORD PTR [rsp+0x18]
    0x214310f: jl     21430b4
    0x2143111: jmp    2142c86
    0x2143116: jmp    214314a
    0x2143118: jmp    214314a
    0x214311a: jmp    214314a
    0x214311c: jmp    214314a
    0x214311e: jmp    214314a
    0x2143120: jmp    214314a
    0x2143122: jmp    2143159
    0x2143124: jmp    214314a
    0x2143126: jmp    2143159
    0x2143128: jmp    2143159
    0x214312a: jmp    214314a
    0x214312c: jmp    214314a
    0x214312e: jmp    214314a
    0x2143130: mov    rbx,rax
    0x2143133: lea    rdi,[rsp+0xa0]
    0x214313b: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2143140: jmp    214314d
    0x2143142: jmp    214314a
    0x2143144: jmp    214314a
    0x2143146: jmp    214314a
    0x2143148: jmp    214314a
    0x214314a: mov    rbx,rax
    0x214314d: lea    rdi,[rsp+0x60]
    0x2143152: call   1f47f30 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2143157: jmp    214315c
    0x2143159: mov    rbx,rax
    0x214315c: lea    rdi,[rsp+0x40]
    0x2143161: call   1e8a760 <GameCore::AI::Planning::PlotsOnly::~PlotsOnly()@plt>
    0x2143166: mov    rdi,rbx
    0x2143169: call   1f76d40 <_Unwind_Resume@plt>
    */
    if (!sites_ || m_pkInfluenceLock) throw std::logic_error("influence requires a serial world binding");
    if (uiIndex >= m_paUnits->size()) throw std::out_of_range("influence unit index");
    const auto& unit = *(*m_paUnits)[uiIndex];
    auto& builder = sites_->terrain.builder;
    const auto& grants = builder.game.grants;
    const auto& map = *grants.game.map;
    const auto& roster = grants.players.at(unit.GetOwner()).movement;
    const auto& moving = roster.units.at(unit.GetID());
    const int range = unit.range;
    int attack = moving.ranged_combat;
    if (moving.bombard_combat > 0) {
        const auto* parameters = Context::Globals::GetParameters();
        if (!parameters) throw std::logic_error("missing bombard combat parameter");
        attack = static_cast<int>(unsigned(moving.bombard_combat) -
                                  unsigned(parameters->COMBAT_BOMBARD_VS_UNIT_STRENGTH_MODIFIER()));
    }
    const bool religious = unit.GetReligion().GetSpreadCharges() > 0;
    const auto strength = static_cast<short>(religious ? unit.GetReligion().GetReligiousStrength(moving)
                                                       : std::max(moving.combat, attack));
    const auto origin = unit.GetLocation();
    Planning::PlotsOnly reachable;
    if (moving.GetDomain() == 1) {
        for (int dx = -range; dx <= range; ++dx)
            for (int dy = -range; dy <= range; ++dy) {
                const int index = map.GetPlotIndexFromDeltaWithRangeCheck(origin, dx, dy, range);
                if (index >= 0) m_paInfluence->at(index) += strength;
            }
        return;
    }

    reachable.Initialize(moving, range > 0, 1);
    const auto* planner = unit.GetAiPlanner();
    if (!planner || planner->GetUnit() != &unit)
        throw std::logic_error("influence search requires formation placement and visibility");
    Formation::Movement::searchWithPlanner(roster.GetFormation(unit.GetID()), *planner, reachable, true, 1, 0x311);
    Planning::PlotsOnly::PlotCoordVector extra;
    extra.reserve(36);
    const auto append = [&](PlotCoord location) {
        if (std::find(extra.begin(), extra.end(), location) == extra.end()) extra.push_back(location);
    };
    for (const auto& from : reachable) {
        for (int dx = -range; dx <= range; ++dx)
            for (int dy = -range; dy <= range; ++dy) {
                const auto* p = map.GetPlotFromDeltaWithRangeCheck(from, dx, dy, range);
                if (p && std::find(reachable.begin(), reachable.end(), p->location) == reachable.end())
                    append(p->location);
            }
    }
    if (raids_ && raids_->Effects(unit).CanConductRaid()) {
        for (const auto& from : reachable)
            map.IterateRing(from, 1, [&](const auto* p) {
                if (!builder.yields.plots.at(p->index).IsWater(builder.yields.defs)) append(p->location);
            });
    }
    auto& primary = religious ? *m_paReligiousInfluence : *m_paInfluence;
    for (const auto& location : reachable) primary.at(map.GetPlotIndex(location)) += strength;
    for (const auto& location : extra) m_paInfluence->at(map.GetPlotIndex(location)) += strength;
}

// Linux XP2 RVA 0x21434a0
UnitInfluenceJob::~UnitInfluenceJob() = default;

// Linux XP2 RVA 0x21434c0
void UnitInfluenceJob::Execute(uint32_t) {
    const auto count = m_paAvailableUnits->size();
    for (unsigned i = 0; i < count; ++i) {
        long expected = 0;
        if (std::atomic_ref((*m_paAvailableUnits)[i]).compare_exchange_strong(expected, 1))
            ExecuteIndex(i);
    }
}

// XP2 pending 0x2145220
UnitInfluenceJob::UnitInfluenceJob(GameCore::AI::UnitInfluenceJob &&) {
    /* XP2 assembly
    0x2145220: push   r14
    0x2145222: push   rbx
    0x2145223: push   rax
    0x2145224: mov    r14,rsi
    0x2145227: mov    rbx,rdi
    0x214522a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x214522f: mov    rax,QWORD PTR [rip+0x19d2eda]        # 3b18110 <vtable for GameCore::AI::UnitInfluenceJob+0xfaa08>
    0x2145236: add    rax,0x10
    0x214523a: mov    QWORD PTR [rbx],rax
    0x214523d: movups xmm0,XMMWORD PTR [r14+0x28]
    0x2145242: movups xmm1,XMMWORD PTR [r14+0x38]
    0x2145247: movups xmm2,XMMWORD PTR [r14+0x48]
    0x214524c: movups XMMWORD PTR [rbx+0x48],xmm2
    0x2145250: movups XMMWORD PTR [rbx+0x38],xmm1
    0x2145254: movups XMMWORD PTR [rbx+0x28],xmm0
    0x2145258: add    rsp,0x8
    0x214525c: pop    rbx
    0x214525d: pop    r14
    0x214525f: ret
    */
    xp2::unimplemented(0x2145220);
}

} // namespace GameCore::AI
