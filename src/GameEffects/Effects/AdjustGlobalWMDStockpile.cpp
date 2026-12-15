#include "GameCore/Player/WMDs.hpp"
#include "GameEffects/Effects/AdjustGlobalWMDStockpile.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x25f3080
AdjustGlobalWMDStockpile::AdjustGlobalWMDStockpile() = default;

// Linux XP2 RVA 0x23d0560
const char* AdjustGlobalWMDStockpile::GetTypeName() { return "EFFECT_ADJUST_GLOBAL_WMD_STOCKPILE"; }

// Linux XP2 RVA 0x23d0570
void AdjustGlobalWMDStockpile::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustGlobalWMDStockpile");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting the number of WMDs for players in the game, primarily as a result of a World Congress resolution. If TargetOnly is set to true, effect only applies to the target player. If false, effect applies to all players based on the number of WMDs the target player has.");
    info.Argument("TargetOnly")
        .Description("A boolean value indicating if the effect only pertains to the target player.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("Amount")
        .Description("If TargetOnly == true, this is the value to set the target player's WMD count(s) to.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23d0610
bool AdjustGlobalWMDStockpile::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bTargetOnly = args.GetBooleanValue("TargetOnly", false);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d06c0
bool AdjustGlobalWMDStockpile::Apply(PlayerReference object) {
    /* XP2 assembly
    0x23d06c0: push   rbp
    0x23d06c1: push   r15
    0x23d06c3: push   r14
    0x23d06c5: push   r13
    0x23d06c7: push   r12
    0x23d06c9: push   rbx
    0x23d06ca: sub    rsp,0x58
    0x23d06ce: mov    rbp,rsi
    0x23d06d1: mov    r14,rdi
    0x23d06d4: mov    rdi,rbp
    0x23d06d7: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x23d06dc: mov    r13,rax
    0x23d06df: cmp    BYTE PTR [r14+0x8],0x0
    0x23d06e4: je     23d0768
    0x23d06ea: lea    rbx,[rsp+0x40]
    0x23d06ef: mov    rdi,rbx
    0x23d06f2: mov    rsi,r13
    0x23d06f5: call   1f7bf60 <GameCore::Player::WMDs::GetWMDs() const@plt>
    0x23d06fa: mov    rdi,rbx
    0x23d06fd: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x23d0702: test   eax,eax
    0x23d0704: je     23d0759
    0x23d0706: xor    ebx,ebx
    0x23d0708: lea    r12,[rsp+0x10]
    0x23d070d: nop    DWORD PTR [rax]
    0x23d0710: mov    edx,DWORD PTR [r14+0xc]
    0x23d0714: mov    rdi,r13
    0x23d0717: mov    esi,ebx
    0x23d0719: call   1e5cff0 <GameCore::Player::WMDs::SetWeaponCount(GameCore::WMDTypes, int)@plt>
    0x23d071e: mov    rdi,rbp
    0x23d0721: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23d0726: mov    r15d,eax
    0x23d0729: mov    esi,0xcbdbd67b
    0x23d072e: lea    rdi,[rsp+0x38]
    0x23d0733: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x23d0738: mov    rdx,QWORD PTR [rsp+0x38]
    0x23d073d: mov    rdi,r12
    0x23d0740: mov    esi,r15d
    0x23d0743: call   1e70930 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type)@plt>
    0x23d0748: add    ebx,0x1
    0x23d074b: lea    rdi,[rsp+0x40]
    0x23d0750: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x23d0755: cmp    ebx,eax
    0x23d0757: jb     23d0710
    0x23d0759: lea    rdi,[rsp+0x40]
    0x23d075e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x23d0763: jmp    23d08ac
    0x23d0768: mov    QWORD PTR [rsp+0x8],rbp
    0x23d076d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x23d0772: mov    rdi,rax
    0x23d0775: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23d077a: mov    rbp,rax
    0x23d077d: mov    rdi,rbp
    0x23d0780: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23d0785: mov    rbx,rax
    0x23d0788: mov    rdi,rbp
    0x23d078b: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23d0790: mov    QWORD PTR [rsp+0x18],rax
    0x23d0795: cmp    rbx,rax
    0x23d0798: je     23d08ac
    0x23d079e: lea    rbp,[rsp+0x40]
    0x23d07a3: mov    QWORD PTR [rsp+0x20],rbx
    0x23d07a8: mov    rdi,QWORD PTR [rbx]
    0x23d07ab: call   1fa30d0 <GameCore::Player::Instance::EditWMDs()@plt>
    0x23d07b0: mov    r14,rax
    0x23d07b3: mov    rdi,rbp
    0x23d07b6: mov    rsi,r14
    0x23d07b9: call   1f7bf60 <GameCore::Player::WMDs::GetWMDs() const@plt>
    0x23d07be: mov    rdi,rbp
    0x23d07c1: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x23d07c6: test   eax,eax
    0x23d07c8: je     23d0890
    0x23d07ce: xor    r12d,r12d
    0x23d07d1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23d07e0: mov    rdi,r13
    0x23d07e3: mov    esi,r12d
    0x23d07e6: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x23d07eb: mov    ebx,eax
    0x23d07ed: mov    rdi,r14
    0x23d07f0: mov    esi,r12d
    0x23d07f3: call   1f226d0 <GameCore::Player::WMDs::GetWeaponCount(GameCore::WMDTypes) const@plt>
    0x23d07f8: mov    r15d,eax
    0x23d07fb: mov    rdi,r14
    0x23d07fe: mov    esi,r12d
    0x23d0801: mov    edx,ebx
    0x23d0803: call   1e5cff0 <GameCore::Player::WMDs::SetWeaponCount(GameCore::WMDTypes, int)@plt>
    0x23d0808: cmp    r15d,ebx
    0x23d080b: jle    23d0840
    0x23d080d: mov    rdi,QWORD PTR [rsp+0x8]
    0x23d0812: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23d0817: mov    ebx,eax
    0x23d0819: mov    esi,0xacf669bf
    0x23d081e: lea    rdi,[rsp+0x30]
    0x23d0823: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x23d0828: mov    rdx,QWORD PTR [rsp+0x30]
    0x23d082d: lea    rdi,[rsp+0x10]
    0x23d0832: mov    esi,ebx
    0x23d0834: call   1e70930 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type)@plt>
    0x23d0839: jmp    23d086e
    0x23d083b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23d0840: jge    23d086e
    0x23d0842: mov    rdi,QWORD PTR [rsp+0x8]
    0x23d0847: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23d084c: mov    ebx,eax
    0x23d084e: mov    esi,0x2e06a051
    0x23d0853: lea    rdi,[rsp+0x28]
    0x23d0858: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x23d085d: mov    rdx,QWORD PTR [rsp+0x28]
    0x23d0862: lea    rdi,[rsp+0x10]
    0x23d0867: mov    esi,ebx
    0x23d0869: call   1e70930 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type)@plt>
    0x23d086e: add    r12d,0x1
    0x23d0872: mov    rdi,rbp
    0x23d0875: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x23d087a: cmp    r12d,eax
    0x23d087d: jb     23d07e0
    0x23d0883: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23d0890: mov    rdi,rbp
    0x23d0893: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x23d0898: mov    rbx,QWORD PTR [rsp+0x20]
    0x23d089d: add    rbx,0x8
    0x23d08a1: cmp    rbx,QWORD PTR [rsp+0x18]
    0x23d08a6: jne    23d07a3
    0x23d08ac: mov    al,0x1
    0x23d08ae: add    rsp,0x58
    0x23d08b2: pop    rbx
    0x23d08b3: pop    r12
    0x23d08b5: pop    r13
    0x23d08b7: pop    r14
    0x23d08b9: pop    r15
    0x23d08bb: pop    rbp
    0x23d08bc: ret
    0x23d08bd: jmp    23d08c1
    0x23d08bf: jmp    23d08c1
    0x23d08c1: mov    rbx,rax
    0x23d08c4: lea    rdi,[rsp+0x40]
    0x23d08c9: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x23d08ce: mov    rdi,rbx
    0x23d08d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto& target = object->EditWMDs();
    if (m_bTargetOnly) {
        const auto counts = target.GetWMDs();
        for (unsigned i = 0; i < counts.size(); ++i)
            target.SetWeaponCount(GameCore::WMDTypes(i), m_iAmount);
    } else {
        for (const auto id : object->game->GetAliveMajors()) {
            auto& inventory = object->game->GetPlayer(id)->EditWMDs();
            const auto counts = inventory.GetWMDs();
            for (unsigned i = 0; i < counts.size(); ++i) {
                const auto type = GameCore::WMDTypes(i);
                const int value = target.GetWeaponCount(type);
                inventory.SetWeaponCount(type, value);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x23d08e0
bool AdjustGlobalWMDStockpile::Remove(PlayerReference) {
    return false;
}

} // namespace GameEffects::Effects
