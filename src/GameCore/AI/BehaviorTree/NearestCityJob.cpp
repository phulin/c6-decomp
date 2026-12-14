#include "GameCore/AI/BehaviorTree/NearestCityJob.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d7400
void NearestCityJob::Initialize(const Player::Instance& owner, unsigned unitId, DistrictTypes goal) {
    m_ownerId = PlayerTypes(owner.GetID());
    m_unitId = unitId;
    m_goalDistrict = goal;
    context = &owner.GetBehaviorTreeManager();
}

// Linux XP2 RVA 0x26d7460
NearestCityJob::NearestCityJob(const NearestCityJob&) = default;

// Linux XP2 RVA 0x26d74c0
unsigned NearestCityJob::GetUnit() const { return m_unitId; }

// Linux XP2 RVA 0x26d74d0
PlotCoord NearestCityJob::GetPlot() const { return PlotCoord::Copy(m_bestLocation); }

// Linux XP2 RVA 0x26d7500
GameCore::DistrictTypes NearestCityJob::GetNeededDistrict() const { return m_neededDistrict; }

// Linux XP2 RVA 0x26d7510
bool NearestCityJob::GetNeedsGreatWorkBuilding() const { return m_needsGreatWorkBuilding; }

// Linux XP2 RVA 0x26d76e0
NearestCityJob::~NearestCityJob() = default;

// Linux XP2 RVA 0x26d7700
void NearestCityJob::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x26d7700: push   rbp
    0x26d7701: push   r15
    0x26d7703: push   r14
    0x26d7705: push   r13
    0x26d7707: push   r12
    0x26d7709: push   rbx
    0x26d770a: sub    rsp,0xe8
    0x26d7711: mov    rbx,rdi
    0x26d7714: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d7719: mov    r14,rax
    0x26d771c: mov    edi,DWORD PTR [rbx+0x28]
    0x26d771f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x26d7724: mov    rbp,rax
    0x26d7727: mov    rdi,rbp
    0x26d772a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d772f: mov    esi,DWORD PTR [rbx+0x2c]
    0x26d7732: mov    rdi,rax
    0x26d7735: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d773a: mov    r12,rax
    0x26d773d: test   r12,r12
    0x26d7740: je     26d7d4b
    0x26d7746: mov    rdi,r12
    0x26d7749: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d774e: test   al,al
    0x26d7750: jne    26d7d4b
    0x26d7756: mov    rdi,r12
    0x26d7759: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d775e: mov    rdi,rax
    0x26d7761: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d7766: test   al,al
    0x26d7768: je     26d7d4b
    0x26d776e: mov    r15d,DWORD PTR [rbx+0x30]
    0x26d7772: lea    rdi,[rsp+0x68]
    0x26d7777: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d777c: mov    rdi,r12
    0x26d777f: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d7784: mov    rdi,rax
    0x26d7787: call   1fb8d78 <GameCore::Unit::GreatPerson::GetClass() const@plt>
    0x26d778c: cmp    eax,0xffffffff
    0x26d778f: mov    QWORD PTR [rsp+0x28],rbx
    0x26d7794: je     26d77c1
    0x26d7796: mov    rdi,r12
    0x26d7799: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d779e: mov    rdi,rax
    0x26d77a1: call   1f03bd0 <GameCore::Unit::GreatPerson::GetIndividualDefinition() const@plt>
    0x26d77a6: mov    rdi,rax
    0x26d77a9: call   1e26a80 <GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const@plt>
    0x26d77ae: mov    esi,DWORD PTR [rbx+0x28]
    0x26d77b1: mov    bl,0x1
    0x26d77b3: lea    rdx,[rsp+0x68]
    0x26d77b8: mov    edi,eax
    0x26d77ba: call   1e5a7f0 <GameCore::Unit::GreatPerson::GetActivationPlots(GameCore::GreatPersonIndividualTypes, GameCore::PlayerTypes, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x26d77bf: jmp    26d77c3
    0x26d77c1: xor    ebx,ebx
    0x26d77c3: mov    rdi,r12
    0x26d77c6: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d77cb: lea    rdi,[rsp+0x50]
    0x26d77d0: mov    rsi,rax
    0x26d77d3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d77d8: mov    rdi,r12
    0x26d77db: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26d77e0: mov    rdi,rax
    0x26d77e3: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x26d77e8: mov    r13d,eax
    0x26d77eb: test   bl,bl
    0x26d77ed: mov    QWORD PTR [rsp+0x48],rbp
    0x26d77f2: je     26d797c
    0x26d77f8: lea    rbx,[rsp+0x68]
    0x26d77fd: mov    rdi,rbx
    0x26d7800: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d7805: mov    rbp,rax
    0x26d7808: mov    rdi,rbx
    0x26d780b: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d7810: mov    QWORD PTR [rsp+0x40],rax
    0x26d7815: cmp    rbp,rax
    0x26d7818: mov    QWORD PTR [rsp+0x38],r14
    0x26d781d: je     26d7ba3
    0x26d7823: mov    rax,QWORD PTR [rsp+0x28]
    0x26d7828: lea    rax,[rax+0x34]
    0x26d782c: mov    QWORD PTR [rsp+0x20],rax
    0x26d7831: mov    DWORD PTR [rsp],0x0
    0x26d7838: xor    ebx,ebx
    0x26d783a: mov    DWORD PTR [rsp+0x4],0x0
    0x26d7842: mov    DWORD PTR [rsp+0x1c],r13d
    0x26d7847: nop    WORD PTR [rax+rax*1+0x0]
    0x26d7850: mov    edx,DWORD PTR [rbp+0x0]
    0x26d7853: mov    rdi,r14
    0x26d7856: mov    esi,r13d
    0x26d7859: call   1f6d170 <GameCore::Map::IInstance::GetPlotDistance(int, int) const@plt>
    0x26d785e: mov    r15d,eax
    0x26d7861: test   bl,0x1
    0x26d7864: jne    26d7878
    0x26d7866: mov    eax,DWORD PTR [rsp+0x4]
    0x26d786a: and    al,0x1
    0x26d786c: je     26d7878
    0x26d786e: cmp    r15d,DWORD PTR [rsp]
    0x26d7872: jge    26d7968
    0x26d7878: mov    rdi,QWORD PTR [rsp+0x48]
    0x26d787d: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d7882: mov    esi,DWORD PTR [rbp+0x0]
    0x26d7885: mov    rdi,rax
    0x26d7888: call   1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x26d788d: mov    r13d,eax
    0x26d7890: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d7895: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d789a: test   bl,0x1
    0x26d789d: jne    26d78b2
    0x26d789f: test   r13d,r13d
    0x26d78a2: jle    26d78b2
    0x26d78a4: test   al,al
    0x26d78a6: je     26d78b2
    0x26d78a8: mov    r13d,DWORD PTR [rsp+0x1c]
    0x26d78ad: jmp    26d7968
    0x26d78b2: lea    rdi,[rsp+0x80]
    0x26d78ba: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x26d78bf: mov    DWORD PTR [rsp+0x34],ebx
    0x26d78c3: mov    rax,QWORD PTR [r14]
    0x26d78c6: mov    esi,DWORD PTR [rbp+0x0]
    0x26d78c9: mov    rdi,r14
    0x26d78cc: call   QWORD PTR [rax+0x48]
    0x26d78cf: lea    rbx,[rsp+0x8]
    0x26d78d4: mov    rdi,rbx
    0x26d78d7: mov    rsi,rax
    0x26d78da: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d78df: mov    rdi,r12
    0x26d78e2: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d78e7: mov    r14,rax
    0x26d78ea: lea    rdi,[rsp+0x60]
    0x26d78ef: mov    rsi,rbx
    0x26d78f2: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d78f7: mov    rdi,r14
    0x26d78fa: lea    rsi,[rsp+0x60]
    0x26d78ff: lea    rdx,[rsp+0x80]
    0x26d7907: call   1eacfa0 <GameCore::Unit::GreatPerson::CanActivate(GameCore::PlotCoord, GameCore::Requirements::Results&) const@plt>
    0x26d790c: test   al,al
    0x26d790e: je     26d7933
    0x26d7910: test   r13d,r13d
    0x26d7913: setg   al
    0x26d7916: mov    DWORD PTR [rsp+0x34],eax
    0x26d791a: mov    rax,QWORD PTR [rsp+0x8]
    0x26d791f: mov    rcx,QWORD PTR [rsp+0x20]
    0x26d7924: mov    QWORD PTR [rcx],rax
    0x26d7927: mov    al,0x1
    0x26d7929: mov    DWORD PTR [rsp+0x4],eax
    0x26d792d: mov    DWORD PTR [rsp],r15d
    0x26d7931: jmp    26d795a
    0x26d7933: mov    eax,DWORD PTR [rsp+0x98]
    0x26d793a: cmp    eax,0xffffffff
    0x26d793d: jne    26d7947
    0x26d793f: mov    rax,QWORD PTR [rsp+0x28]
    0x26d7944: mov    eax,DWORD PTR [rax+0x40]
    0x26d7947: mov    rcx,QWORD PTR [rsp+0x28]
    0x26d794c: mov    DWORD PTR [rcx+0x40],eax
    0x26d794f: movzx  eax,BYTE PTR [rsp+0xad]
    0x26d7957: or     BYTE PTR [rcx+0x3c],al
    0x26d795a: mov    r13d,DWORD PTR [rsp+0x1c]
    0x26d795f: mov    r14,QWORD PTR [rsp+0x38]
    0x26d7964: mov    ebx,DWORD PTR [rsp+0x34]
    0x26d7968: add    rbp,0x4
    0x26d796c: cmp    QWORD PTR [rsp+0x40],rbp
    0x26d7971: jne    26d7850
    0x26d7977: jmp    26d7bb4
    0x26d797c: mov    rdi,rbp
    0x26d797f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26d7984: mov    rdi,rax
    0x26d7987: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x26d798c: mov    rbp,rax
    0x26d798f: mov    rdi,rbp
    0x26d7992: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x26d7997: mov    QWORD PTR [rsp+0x80],rax
    0x26d799f: mov    rdi,rbp
    0x26d79a2: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x26d79a7: mov    QWORD PTR [rsp+0x8],rax
    0x26d79ac: lea    rdi,[rsp+0x80]
    0x26d79b4: lea    rsi,[rsp+0x8]
    0x26d79b9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d79be: test   al,al
    0x26d79c0: je     26d7d41
    0x26d79c6: mov    DWORD PTR [rsp],0x0
    0x26d79cd: lea    rbp,[rsp+0x80]
    0x26d79d5: mov    DWORD PTR [rsp+0x4],0x0
    0x26d79dd: mov    QWORD PTR [rsp+0x38],r14
    0x26d79e2: mov    ebx,r15d
    0x26d79e5: mov    rdi,rbp
    0x26d79e8: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26d79ed: mov    r15,rax
    0x26d79f0: mov    rdi,r12
    0x26d79f3: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26d79f8: mov    r13d,eax
    0x26d79fb: call   1fb2320 <GameCore::Unit::Upgrade::Manager::Get()@plt>
    0x26d7a00: mov    rdi,rax
    0x26d7a03: mov    rsi,r12
    0x26d7a06: call   1f80ba0 <GameCore::Unit::Upgrade::Manager::GetUpgradeUnitType(GameCore::Unit::Instance const*) const@plt>
    0x26d7a0b: mov    ebp,eax
    0x26d7a0d: cmp    ebp,0xffffffff
    0x26d7a10: je     26d7a67
    0x26d7a12: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d7a17: mov    rdi,rax
    0x26d7a1a: mov    esi,ebp
    0x26d7a1c: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26d7a21: mov    rdi,rax
    0x26d7a24: call   1e2a040 <GameCore::Definition::Unit::GetStrategicResourceReference() const@plt>
    0x26d7a29: test   rax,rax
    0x26d7a2c: je     26d7a67
    0x26d7a2e: mov    rdi,rax
    0x26d7a31: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x26d7a36: mov    r14d,eax
    0x26d7a39: cmp    r14d,0xffffffff
    0x26d7a3d: je     26d7a67
    0x26d7a3f: mov    rdi,QWORD PTR [rsp+0x48]
    0x26d7a44: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d7a49: mov    ebp,eax
    0x26d7a4b: mov    rdi,r12
    0x26d7a4e: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26d7a53: mov    edi,ebp
    0x26d7a55: mov    esi,eax
    0x26d7a57: mov    edx,r14d
    0x26d7a5a: call   1e8edc0 <GameCore::Map::Resource::Manager::CanAccessResourceForUnitUpgrade(GameCore::PlayerTypes, GameCore::DomainTypes, GameCore::ResourceTypes)@plt>
    0x26d7a5f: test   al,al
    0x26d7a61: je     26d7b76
    0x26d7a67: mov    rdi,r15
    0x26d7a6a: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x26d7a6f: lea    rdi,[rsp+0x10]
    0x26d7a74: mov    rsi,rax
    0x26d7a77: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d7a7c: test   r13d,r13d
    0x26d7a7f: jne    26d7acd
    0x26d7a81: mov    rdi,r15
    0x26d7a84: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x26d7a89: mov    esi,0xffffffff
    0x26d7a8e: mov    rdi,rax
    0x26d7a91: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x26d7a96: test   al,al
    0x26d7a98: jne    26d7acd
    0x26d7a9a: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26d7a9f: mov    esi,0xcbecc739
    0x26d7aa4: mov    rdi,rax
    0x26d7aa7: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x26d7aac: test   rax,rax
    0x26d7aaf: je     26d7acd
    0x26d7ab1: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26d7ab6: mov    esi,0xcbecc739
    0x26d7abb: mov    rdi,rax
    0x26d7abe: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x26d7ac3: mov    rdi,rax
    0x26d7ac6: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x26d7acb: mov    ebx,eax
    0x26d7acd: mov    rdi,r15
    0x26d7ad0: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x26d7ad5: mov    r15d,ebx
    0x26d7ad8: xor    edx,edx
    0x26d7ada: mov    rdi,rax
    0x26d7add: mov    esi,r15d
    0x26d7ae0: call   1f3d9b0 <GameCore::City::Districts::GetDistrict(GameCore::DistrictTypes, bool) const@plt>
    0x26d7ae5: test   rax,rax
    0x26d7ae8: mov    r14,QWORD PTR [rsp+0x38]
    0x26d7aed: je     26d7aff
    0x26d7aef: mov    rdi,rax
    0x26d7af2: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26d7af7: mov    rax,QWORD PTR [rax]
    0x26d7afa: mov    QWORD PTR [rsp+0x10],rax
    0x26d7aff: mov    rdi,r14
    0x26d7b02: lea    rsi,[rsp+0x50]
    0x26d7b07: lea    rdx,[rsp+0x10]
    0x26d7b0c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26d7b11: mov    ebp,eax
    0x26d7b13: test   BYTE PTR [rsp+0x4],0x1
    0x26d7b18: je     26d7b1f
    0x26d7b1a: cmp    ebp,DWORD PTR [rsp]
    0x26d7b1d: jge    26d7b79
    0x26d7b1f: test   r13d,r13d
    0x26d7b22: jne    26d7b5d
    0x26d7b24: mov    rax,QWORD PTR [r14]
    0x26d7b27: mov    rdi,r14
    0x26d7b2a: lea    rsi,[rsp+0x10]
    0x26d7b2f: call   QWORD PTR [rax+0x78]
    0x26d7b32: mov    rdi,rax
    0x26d7b35: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x26d7b3a: test   al,al
    0x26d7b3c: jne    26d7b5d
    0x26d7b3e: mov    rax,QWORD PTR [r14]
    0x26d7b41: mov    rdi,r14
    0x26d7b44: lea    rsi,[rsp+0x10]
    0x26d7b49: call   QWORD PTR [rax+0x78]
    0x26d7b4c: mov    esi,0xffffffff
    0x26d7b51: mov    rdi,rax
    0x26d7b54: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x26d7b59: test   al,al
    0x26d7b5b: je     26d7b79
    0x26d7b5d: mov    rax,QWORD PTR [rsp+0x10]
    0x26d7b62: mov    rcx,QWORD PTR [rsp+0x28]
    0x26d7b67: mov    QWORD PTR [rcx+0x34],rax
    0x26d7b6b: mov    al,0x1
    0x26d7b6d: mov    DWORD PTR [rsp+0x4],eax
    0x26d7b71: mov    DWORD PTR [rsp],ebp
    0x26d7b74: jmp    26d7b79
    0x26d7b76: mov    r15d,ebx
    0x26d7b79: lea    rbp,[rsp+0x80]
    0x26d7b81: mov    rdi,rbp
    0x26d7b84: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26d7b89: mov    rdi,rbp
    0x26d7b8c: lea    rsi,[rsp+0x8]
    0x26d7b91: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d7b96: test   al,al
    0x26d7b98: jne    26d79e2
    0x26d7b9e: jmp    26d7d41
    0x26d7ba3: mov    DWORD PTR [rsp+0x4],0x0
    0x26d7bab: xor    ebx,ebx
    0x26d7bad: mov    DWORD PTR [rsp],0x0
    0x26d7bb4: mov    rdi,QWORD PTR [rsp+0x48]
    0x26d7bb9: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x26d7bbe: mov    rbp,rax
    0x26d7bc1: mov    rdi,rbp
    0x26d7bc4: call   1e8d250 <GameCore::Player::Districts::begin() const@plt>
    0x26d7bc9: mov    QWORD PTR [rsp+0x8],rax
    0x26d7bce: mov    rdi,rbp
    0x26d7bd1: call   1eeddf0 <GameCore::Player::Districts::end() const@plt>
    0x26d7bd6: mov    QWORD PTR [rsp+0x10],rax
    0x26d7bdb: lea    rdi,[rsp+0x8]
    0x26d7be0: lea    rsi,[rsp+0x10]
    0x26d7be5: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d7bea: test   al,al
    0x26d7bec: mov    rbp,QWORD PTR [rsp+0x28]
    0x26d7bf1: je     26d7d41
    0x26d7bf7: lea    rax,[rbp+0x34]
    0x26d7bfb: mov    QWORD PTR [rsp+0x20],rax
    0x26d7c00: lea    r15,[rsp+0x8]
    0x26d7c05: mov    rdi,r15
    0x26d7c08: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26d7c0d: mov    r14,rax
    0x26d7c10: mov    rdi,r14
    0x26d7c13: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26d7c18: mov    rdi,QWORD PTR [rsp+0x38]
    0x26d7c1d: lea    rsi,[rsp+0x50]
    0x26d7c22: mov    rdx,rax
    0x26d7c25: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26d7c2a: mov    r13d,eax
    0x26d7c2d: test   bl,0x1
    0x26d7c30: jne    26d7c44
    0x26d7c32: mov    eax,DWORD PTR [rsp+0x4]
    0x26d7c36: and    al,0x1
    0x26d7c38: je     26d7c44
    0x26d7c3a: cmp    r13d,DWORD PTR [rsp]
    0x26d7c3e: jge    26d7d24
    0x26d7c44: mov    r15d,ebx
    0x26d7c47: mov    rdi,QWORD PTR [rsp+0x48]
    0x26d7c4c: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x26d7c51: mov    rbx,rax
    0x26d7c54: mov    rdi,r14
    0x26d7c57: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26d7c5c: mov    rdi,rbx
    0x26d7c5f: mov    rsi,rax
    0x26d7c62: call   1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x26d7c67: mov    DWORD PTR [rsp+0x40],eax
    0x26d7c6b: mov    rdi,QWORD PTR [rsp+0x20]
    0x26d7c70: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d7c75: mov    ebx,r15d
    0x26d7c78: test   bl,0x1
    0x26d7c7b: jne    26d7c8c
    0x26d7c7d: cmp    DWORD PTR [rsp+0x40],0x0
    0x26d7c82: jle    26d7c8c
    0x26d7c84: test   al,al
    0x26d7c86: jne    26d7d1f
    0x26d7c8c: mov    r15,rbp
    0x26d7c8f: lea    rdi,[rsp+0x80]
    0x26d7c97: call   1eb2a40 <GameCore::Requirements::Results::Results()@plt>
    0x26d7c9c: mov    rdi,r12
    0x26d7c9f: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d7ca4: mov    rbp,rax
    0x26d7ca7: mov    rdi,r14
    0x26d7caa: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26d7caf: lea    rdi,[rsp+0x58]
    0x26d7cb4: mov    rsi,rax
    0x26d7cb7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26d7cbc: mov    rdi,rbp
    0x26d7cbf: lea    rsi,[rsp+0x58]
    0x26d7cc4: lea    rdx,[rsp+0x80]
    0x26d7ccc: call   1eacfa0 <GameCore::Unit::GreatPerson::CanActivate(GameCore::PlotCoord, GameCore::Requirements::Results&) const@plt>
    0x26d7cd1: test   al,al
    0x26d7cd3: je     26d7cff
    0x26d7cd5: mov    rdi,r14
    0x26d7cd8: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x26d7cdd: cmp    DWORD PTR [rsp+0x40],0x0
    0x26d7ce2: setg   bl
    0x26d7ce5: mov    rax,QWORD PTR [rax]
    0x26d7ce8: mov    rcx,QWORD PTR [rsp+0x20]
    0x26d7ced: mov    QWORD PTR [rcx],rax
    0x26d7cf0: mov    al,0x1
    0x26d7cf2: mov    DWORD PTR [rsp+0x4],eax
    0x26d7cf6: mov    DWORD PTR [rsp],r13d
    0x26d7cfa: mov    rbp,r15
    0x26d7cfd: jmp    26d7d1f
    0x26d7cff: mov    eax,DWORD PTR [rsp+0x98]
    0x26d7d06: cmp    eax,0xffffffff
    0x26d7d09: mov    rbp,r15
    0x26d7d0c: jne    26d7d11
    0x26d7d0e: mov    eax,DWORD PTR [rbp+0x40]
    0x26d7d11: mov    DWORD PTR [rbp+0x40],eax
    0x26d7d14: movzx  eax,BYTE PTR [rsp+0xad]
    0x26d7d1c: or     BYTE PTR [rbp+0x3c],al
    0x26d7d1f: lea    r15,[rsp+0x8]
    0x26d7d24: mov    rdi,r15
    0x26d7d27: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26d7d2c: mov    rdi,r15
    0x26d7d2f: lea    rsi,[rsp+0x10]
    0x26d7d34: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d7d39: test   al,al
    0x26d7d3b: jne    26d7c05
    0x26d7d41: lea    rdi,[rsp+0x68]
    0x26d7d46: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d7d4b: add    rsp,0xe8
    0x26d7d52: pop    rbx
    0x26d7d53: pop    r12
    0x26d7d55: pop    r13
    0x26d7d57: pop    r14
    0x26d7d59: pop    r15
    0x26d7d5b: pop    rbp
    0x26d7d5c: ret
    0x26d7d5d: jmp    26d7d8b
    0x26d7d5f: jmp    26d7d8b
    0x26d7d61: jmp    26d7d8b
    0x26d7d63: jmp    26d7d8b
    0x26d7d65: jmp    26d7d8b
    0x26d7d67: jmp    26d7d8b
    0x26d7d69: jmp    26d7d8b
    0x26d7d6b: jmp    26d7d8b
    0x26d7d6d: jmp    26d7d8b
    0x26d7d6f: jmp    26d7d8b
    0x26d7d71: jmp    26d7d8b
    0x26d7d73: jmp    26d7d8b
    0x26d7d75: jmp    26d7d8b
    0x26d7d77: jmp    26d7d8b
    0x26d7d79: jmp    26d7d8b
    0x26d7d7b: jmp    26d7d8b
    0x26d7d7d: jmp    26d7d8b
    0x26d7d7f: jmp    26d7d8b
    0x26d7d81: jmp    26d7d8b
    0x26d7d83: jmp    26d7d8b
    0x26d7d85: jmp    26d7d8b
    0x26d7d87: jmp    26d7d8b
    0x26d7d89: jmp    26d7d8b
    0x26d7d8b: mov    rbx,rax
    0x26d7d8e: lea    rdi,[rsp+0x68]
    0x26d7d93: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d7d98: mov    rdi,rbx
    0x26d7d9b: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto& grants = *context->grants;
    const auto& map = *grants.game.map;
    // State() would insert a missing roster from a worker.
    const auto roster = grants.players.find(int(m_ownerId));
    if (roster == grants.players.end()) return;
    const auto* unit = roster->second.FindByID(m_unitId);
    if (!unit || unit->operations.IsDelayedDeath() || !unit->GetLocation().IsValid()) return;
    if (unit->GetGreatPerson().person_class != -1) {
        // Manage Great Person needs activation plots, influence and CanActivate.
        xp2::unimplemented(0x26d7700);
    }

    const auto origin = PlotCoord::Copy(unit->GetLocation());
    const auto* components = grants.game.components;
    const auto* upgrades = components ? Unit::Upgrade::Manager::Get(*components) : nullptr;
    if (!upgrades) throw std::logic_error("nearest city search needs the unit upgrade manager");
    const auto& upgrade = *upgrades;
    const auto& world = upgrade.lifetime.world;
    const auto player = world.players.find(int(m_ownerId));
    if (player == world.players.end()) return;
    int district = int(m_goalDistrict);
    int bestDistance = 0;
    bool found = false;
    for (const auto& [id, city] : player->second.cities) {
        const int domain = unit->GetDefinition(grants)->domain;
        const int resource = upgrade.ResourceForUpgrade(unit);
        if (resource != -1 && !Map::Resource::Manager::CanAccessResourceForUnitUpgrade(
                upgrade.ignore_strategic, upgrade.training.resources, context->game->GetParameters(),
                DomainTypes(domain), ResourceTypes(resource))) continue;

        auto location = PlotCoord::Copy(city.GetLocation());
        const auto* districts = city.GetDistricts().production;
        if (domain == 0 && !world.IsCoastalLand(*map.GetPlot(location), -1) && districts) {
            // XP2 carries this choice into subsequent city iterations.
            const auto harbor = districts->player.GetDistrictIndex(static_cast<int>(0xcbecc739u));
            if (harbor != -1) district = harbor;
        }
        if (districts) {
            if (const auto* target = districts->GetDistrict(district, false))
                location = target->GetLocation(map);
        }
        const int distance = map.GetPlotDistance(origin, location);
        if (found && distance >= bestDistance) continue;
        if (domain == 0) {
            const auto* plot = map.GetPlot(location);
            if (!world.plots.at(plot->index).water && !world.IsCoastalLand(*plot, -1)) continue;
        }
        m_bestLocation = location;
        found = true;
        bestDistance = distance;
    }
}

// Linux XP2 RVA 0x26d8090
NearestCityJob::NearestCityJob(NearestCityJob&&) = default;

// Linux XP2 RVA 0x26d8130
NearestCityJob::NearestCityJob()
    : m_bestLocation(PlotCoord::Default()), m_needsGreatWorkBuilding(false), m_neededDistrict{-1} {}

} // namespace GameCore::AI::BehaviorTree
