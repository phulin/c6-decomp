#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Entry.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27f0b30
Treasury::Treasury(GameCore::Cache::Player::Instance* pkPlayer)
    : m_pkPlayer(pkPlayer), m_GoldYield(true, {}, {}), m_TotalMaintenance(true, {}, {}) {}

// Linux XP2 RVA 0x27f0bf0
Treasury::~Treasury() = default;

// XP2 pending 0x27f0c10
void Treasury::Initialize(const GameCore::Player::Treasury * pkTreasury, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27f0c10: xor    edx,edx
    0x27f0c12: xor    ecx,ecx
    0x27f0c14: jmp    1e95fe0 <GameCore::Cache::Player::Treasury::Update(GameCore::Player::Treasury const*, bool, bool)@plt>
    */
    xp2::unimplemented(0x27f0c10);
}

// XP2 pending 0x27f0c20
void Treasury::Update(const GameCore::Player::Treasury * pkTreasury, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27f0c20: push   r15
    0x27f0c22: push   r14
    0x27f0c24: push   rbx
    0x27f0c25: sub    rsp,0x140
    0x27f0c2c: mov    r14,rsi
    0x27f0c2f: mov    r15,rdi
    0x27f0c32: test   ecx,ecx
    0x27f0c34: je     27f0d09
    0x27f0c3a: lea    rdi,[rsp+0x80]
    0x27f0c42: mov    edx,0x1
    0x27f0c47: mov    rsi,r14
    0x27f0c4a: call   1e14de0 <GameCore::Player::Treasury::CalculateGoldYield(bool) const@plt>
    0x27f0c4f: lea    rsi,[r15+0x8]
    0x27f0c53: lea    rdi,[rsp+0x68]
    0x27f0c58: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27f0c5d: lea    rdi,[rsp+0x50]
    0x27f0c62: lea    rsi,[rsp+0x80]
    0x27f0c6a: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27f0c6f: lea    rdi,[rsp+0xe0]
    0x27f0c77: mov    edx,0x1
    0x27f0c7c: mov    rsi,r14
    0x27f0c7f: call   1f04650 <GameCore::Player::Treasury::CalculateTotalMaintenance(bool) const@plt>
    0x27f0c84: lea    rsi,[r15+0x68]
    0x27f0c88: lea    rdi,[rsp+0x38]
    0x27f0c8d: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27f0c92: lea    rdi,[rsp+0x20]
    0x27f0c97: lea    rsi,[rsp+0xe0]
    0x27f0c9f: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27f0ca4: mov    rdi,rsp
    0x27f0ca7: call   1ed1970 <GameCore::PlayerTreasury::Reflection::Variants1::Variants1()@plt>
    0x27f0cac: xorps  xmm0,xmm0
    0x27f0caf: movaps XMMWORD PTR [rsp],xmm0
    0x27f0cb3: mov    QWORD PTR [rsp+0x10],0x0
    0x27f0cbc: mov    rsi,rsp
    0x27f0cbf: mov    rdi,r14
    0x27f0cc2: call   1f45f80 <GameCore::Cache::Player::Treasury::Fill(GameCore::Player::Treasury const*, GameCore::PlayerTreasury::Reflection::Variants1*)@plt>
    0x27f0cc7: lea    rdi,[rsp+0x20]
    0x27f0ccc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27f0cd1: lea    rdi,[rsp+0x38]
    0x27f0cd6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27f0cdb: lea    rdi,[rsp+0xe0]
    0x27f0ce3: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f0ce8: lea    rdi,[rsp+0x50]
    0x27f0ced: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27f0cf2: lea    rdi,[rsp+0x68]
    0x27f0cf7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27f0cfc: lea    rdi,[rsp+0x80]
    0x27f0d04: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f0d09: lea    rsi,[r15+0xc8]
    0x27f0d10: mov    rdi,r14
    0x27f0d13: call   1f45f80 <GameCore::Cache::Player::Treasury::Fill(GameCore::Player::Treasury const*, GameCore::PlayerTreasury::Reflection::Variants1*)@plt>
    0x27f0d18: lea    rbx,[rsp+0x80]
    0x27f0d20: mov    edx,0x1
    0x27f0d25: mov    rdi,rbx
    0x27f0d28: mov    rsi,r14
    0x27f0d2b: call   1e14de0 <GameCore::Player::Treasury::CalculateGoldYield(bool) const@plt>
    0x27f0d30: lea    rdi,[r15+0x8]
    0x27f0d34: mov    rsi,rbx
    0x27f0d37: call   1e98aa0 <GameAttribute::operator=(GameAttribute&&)@plt>
    0x27f0d3c: lea    rdi,[rsp+0x80]
    0x27f0d44: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f0d49: lea    rbx,[rsp+0x80]
    0x27f0d51: mov    edx,0x1
    0x27f0d56: mov    rdi,rbx
    0x27f0d59: mov    rsi,r14
    0x27f0d5c: call   1f04650 <GameCore::Player::Treasury::CalculateTotalMaintenance(bool) const@plt>
    0x27f0d61: add    r15,0x68
    0x27f0d65: mov    rdi,r15
    0x27f0d68: mov    rsi,rbx
    0x27f0d6b: call   1e98aa0 <GameAttribute::operator=(GameAttribute&&)@plt>
    0x27f0d70: lea    rdi,[rsp+0x80]
    0x27f0d78: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f0d7d: add    rsp,0x140
    0x27f0d84: pop    rbx
    0x27f0d85: pop    r14
    0x27f0d87: pop    r15
    0x27f0d89: ret
    0x27f0d8a: mov    rbx,rax
    0x27f0d8d: jmp    27f0daf
    0x27f0d8f: mov    rbx,rax
    0x27f0d92: jmp    27f0db9
    0x27f0d94: mov    rbx,rax
    0x27f0d97: jmp    27f0dc6
    0x27f0d99: mov    rbx,rax
    0x27f0d9c: jmp    27f0dd0
    0x27f0d9e: jmp    27f0ddc
    0x27f0da0: jmp    27f0ddc
    0x27f0da2: mov    rbx,rax
    0x27f0da5: lea    rdi,[rsp+0x20]
    0x27f0daa: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27f0daf: lea    rdi,[rsp+0x38]
    0x27f0db4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27f0db9: lea    rdi,[rsp+0xe0]
    0x27f0dc1: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f0dc6: lea    rdi,[rsp+0x50]
    0x27f0dcb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27f0dd0: lea    rdi,[rsp+0x68]
    0x27f0dd5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27f0dda: jmp    27f0ddf
    0x27f0ddc: mov    rbx,rax
    0x27f0ddf: lea    rdi,[rsp+0x80]
    0x27f0de7: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27f0dec: mov    rdi,rbx
    0x27f0def: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x27f0c20);
}

// Linux XP2 RVA 0x27f0e00
void Treasury::Uninitialize() {}

// Linux XP2 RVA 0x27f0e10
void Treasury::Fill(const GameCore::Player::Treasury * pkTreasury, GameCore::PlayerTreasury::Reflection::Variants1 * pkBuffer, const Simulation::TreasuryInputs& inputs) {
    /* XP2 assembly
    0x27f0e10: push   r15
    0x27f0e12: push   r14
    0x27f0e14: push   rbx
    0x27f0e15: sub    rsp,0x10
    0x27f0e19: mov    r14,rsi
    0x27f0e1c: mov    rbx,rdi
    0x27f0e1f: lea    r15,[rsp+0x8]
    0x27f0e24: mov    rdi,r15
    0x27f0e27: mov    rsi,rbx
    0x27f0e2a: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x27f0e2f: mov    rdi,r14
    0x27f0e32: mov    rsi,r15
    0x27f0e35: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27f0e3a: mov    rdi,rbx
    0x27f0e3d: call   1fb9330 <GameCore::Player::Treasury::GetBuildingMaintenance() const@plt>
    0x27f0e42: mov    DWORD PTR [r14+0x4],eax
    0x27f0e46: mov    rdi,rbx
    0x27f0e49: call   1fb8bf8 <GameCore::Player::Treasury::GetDistrictMaintenance() const@plt>
    0x27f0e4e: mov    DWORD PTR [r14+0x8],eax
    0x27f0e52: mov    rdi,rbx
    0x27f0e55: call   1fb8b10 <GameCore::Player::Treasury::GetUnitMaintenance() const@plt>
    0x27f0e5a: mov    DWORD PTR [r14+0xc],eax
    0x27f0e5e: mov    rdi,rbx
    0x27f0e61: call   1f9a7d0 <GameCore::Player::Treasury::GetMaintDiscountPerUnit() const@plt>
    0x27f0e66: mov    DWORD PTR [r14+0x10],eax
    0x27f0e6a: mov    rdi,rbx
    0x27f0e6d: call   1fb8b20 <GameCore::Player::Treasury::GetWMDMaintenance() const@plt>
    0x27f0e72: mov    DWORD PTR [r14+0x14],eax
    0x27f0e76: add    rsp,0x10
    0x27f0e7a: pop    rbx
    0x27f0e7b: pop    r14
    0x27f0e7d: pop    r15
    0x27f0e7f: ret
    */
    pkBuffer->m_xGoldBalance.SetRaw(pkTreasury->GetGoldBalance());
    const auto& game = City::EventStream::GetOwners().live.game;
    const auto* upkeep = game.players.at(pkTreasury->GetPlayer()).active_upkeep();
    const auto* scoring = upkeep ? upkeep->scoring : nullptr;
    pkBuffer->m_iBuildingMaintenance = 0;
    pkBuffer->m_iDistrictMaintenance = 0;
    if (!inputs.cities.empty()) {
        const auto& city = inputs.cities.front();
        if (inputs.stats)
            pkBuffer->m_iBuildingMaintenance = pkTreasury->GetBuildingMaintenance(city.buildings, *inputs.stats, inputs.cities);
        if (scoring) {
            std::vector<int> costs;
            for (const auto& district : city.districts) costs.push_back(district.cost);
            pkBuffer->m_iDistrictMaintenance = pkTreasury->GetDistrictMaintenance(costs, scoring->player);
        }
    }
    pkBuffer->m_iUnitMaintenance = pkTreasury->GetUnitMaintenance(inputs.units, inputs.stats);
    pkBuffer->m_iUnitMaintenanceDiscountPerUnit = pkTreasury->GetMaintDiscountPerUnit();
    pkBuffer->m_iWMDMaintenance = pkTreasury->GetWMDMaintenance(inputs.wmds);
}

// Linux XP2 RVA 0x27f0e80
void Treasury::Update(const GameCore::Cache::PlayerTreasury::EventStream::Entry& kEventData, bool) {
    m_Variants = kEventData.m_kVariants;
    m_GoldYield = kEventData.m_GoldYield;
    m_TotalMaintenance = kEventData.m_TotalMaintenance;
}

// Linux XP2 RVA 0x27f0ed0
FixedPointT<8> Treasury::GetGoldYield() const {
    return m_GoldYield.Value();
}

// XP2 pending 0x27f0ef0
std::string Treasury::GetGoldYieldToolTip() const {
    /* XP2 assembly
    0x27f0ef0: push   rbx
    0x27f0ef1: mov    rbx,rdi
    0x27f0ef4: add    rsi,0x8
    0x27f0ef8: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27f0efd: mov    rax,rbx
    0x27f0f00: pop    rbx
    0x27f0f01: ret
    */
    xp2::unimplemented(0x27f0ef0);
}

// Linux XP2 RVA 0x27f0f10
FixedPointT<8> Treasury::GetGoldBalance() const {
    return m_Variants.m_xGoldBalance;
}

// Linux XP2 RVA 0x27f0f30
int Treasury::GetTotalMaintenance() const {
    return m_TotalMaintenance.Value().AsInt();
}

// XP2 pending 0x27f0f60
std::string Treasury::GetTotalMaintenanceToolTip() const {
    /* XP2 assembly
    0x27f0f60: push   rbx
    0x27f0f61: mov    rbx,rdi
    0x27f0f64: add    rsi,0x68
    0x27f0f68: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27f0f6d: mov    rax,rbx
    0x27f0f70: pop    rbx
    0x27f0f71: ret
    */
    xp2::unimplemented(0x27f0f60);
}

// Linux XP2 RVA 0x27f0f80
int Treasury::GetBuildingMaintenance() const {
    return m_Variants.m_iBuildingMaintenance;
}

// Linux XP2 RVA 0x27f0f90
int Treasury::GetDistrictMaintenance() const {
    return m_Variants.m_iDistrictMaintenance;
}

// Linux XP2 RVA 0x27f0fa0
int Treasury::GetUnitMaintenance() const {
    return m_Variants.m_iUnitMaintenance;
}

// Linux XP2 RVA 0x27f0fb0
int Treasury::GetMaintDiscountPerUnit() const {
    return m_Variants.m_iUnitMaintenanceDiscountPerUnit;
}

// Linux XP2 RVA 0x27f0fc0
int Treasury::GetWMDMaintenance() const {
    return m_Variants.m_iWMDMaintenance;
}

// XP2 pending 0x27f0fd0
bool Treasury::CanAfford(unsigned int uiCityID, unsigned int eProductionHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    /* XP2 assembly
    0x27f0fd0: push   rbp
    0x27f0fd1: push   r15
    0x27f0fd3: push   r14
    0x27f0fd5: push   rbx
    0x27f0fd6: push   rax
    0x27f0fd7: mov    r15d,ecx
    0x27f0fda: mov    r14d,esi
    0x27f0fdd: mov    rbx,rdi
    0x27f0fe0: mov    rdi,rsp
    0x27f0fe3: mov    esi,edx
    0x27f0fe5: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27f0fea: mov    edi,DWORD PTR [rsp]
    0x27f0fed: call   1f45e20 <GameCore::BuildingTypes GameCore::Types::GetIndexT<GameCore::BuildingTypes>(GameCore::HashID)@plt>
    0x27f0ff2: mov    ebp,eax
    0x27f0ff4: cmp    ebp,0xffffffff
    0x27f0ff7: je     27f101f
    0x27f0ff9: mov    rdi,QWORD PTR [rbx]
    0x27f0ffc: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27f1001: mov    edi,eax
    0x27f1003: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27f1008: mov    rdi,rax
    0x27f100b: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x27f1010: mov    rdi,rax
    0x27f1013: mov    esi,r14d
    0x27f1016: mov    edx,ebp
    0x27f1018: call   1ed1730 <GameCore::Player::Treasury::CanAffordBuilding(unsigned int, GameCore::BuildingTypes) const@plt>
    0x27f101d: jmp    27f108a
    0x27f101f: mov    edi,DWORD PTR [rsp]
    0x27f1022: call   1ec9f00 <GameCore::UnitTypes GameCore::Types::GetIndexT<GameCore::UnitTypes>(GameCore::HashID)@plt>
    0x27f1027: mov    ebp,eax
    0x27f1029: cmp    ebp,0xffffffff
    0x27f102c: je     27f1057
    0x27f102e: mov    rdi,QWORD PTR [rbx]
    0x27f1031: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27f1036: mov    edi,eax
    0x27f1038: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27f103d: mov    rdi,rax
    0x27f1040: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x27f1045: mov    rdi,rax
    0x27f1048: mov    esi,r14d
    0x27f104b: mov    edx,ebp
    0x27f104d: mov    ecx,r15d
    0x27f1050: call   1e3d290 <GameCore::Player::Treasury::CanAffordUnit(unsigned int, GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x27f1055: jmp    27f108a
    0x27f1057: mov    edi,DWORD PTR [rsp]
    0x27f105a: call   1f3f850 <GameCore::DistrictTypes GameCore::Types::GetIndexT<GameCore::DistrictTypes>(GameCore::HashID)@plt>
    0x27f105f: mov    ebp,eax
    0x27f1061: cmp    ebp,0xffffffff
    0x27f1064: je     27f1095
    0x27f1066: mov    rdi,QWORD PTR [rbx]
    0x27f1069: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27f106e: mov    edi,eax
    0x27f1070: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27f1075: mov    rdi,rax
    0x27f1078: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x27f107d: mov    rdi,rax
    0x27f1080: mov    esi,r14d
    0x27f1083: mov    edx,ebp
    0x27f1085: call   1e642b0 <GameCore::Player::Treasury::CanAffordDistrict(unsigned int, GameCore::DistrictTypes) const@plt>
    0x27f108a: add    rsp,0x8
    0x27f108e: pop    rbx
    0x27f108f: pop    r14
    0x27f1091: pop    r15
    0x27f1093: pop    rbp
    0x27f1094: ret
    0x27f1095: xor    eax,eax
    0x27f1097: jmp    27f108a
    */
    xp2::unimplemented(0x27f0fd0);
}

} // namespace GameCore::Cache::Player
