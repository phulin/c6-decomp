#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"

#include "c6/modifiers/events/effect_owners.hpp"
#include "c6/religion/combat_strength.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a98f0
const char* AdjustUnitStrengthFromCulturalIdentity::GetTypeName() { return "EFFECT_ADJUST_UNIT_STRENGTH_FROM_CITY_CULTURAL_IDENTITY"; }

// Linux XP2 RVA 0x23a9900
void AdjustUnitStrengthFromCulturalIdentity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a9910
bool AdjustUnitStrengthFromCulturalIdentity::Initialize(const Definition& def) {
    c6::modifiers::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    m_ModifierId = def->GetId();
    m_iMaxAmount = args.GetNumericValue("Amount", 0) >> 8;
    m_iThresholdPercent = args.GetNumericValue("ThresholdPercent", 100 * 256) >> 8;
    m_iCalculatedAmount = 0;
    return true;
}

bool AdjustUnitStrengthFromCulturalIdentity::Adjust(const Object& subject, bool removing) const {
    const auto* owner = dynamic_cast<const c6::modifiers::events::PlayerInterface*>(context.get());
    auto* proposal = dynamic_cast<c6::combat::ProposalObject*>(subject.get());
    if (!owner || !proposal) return true;
    const auto* objects = proposal->Objects();
    const auto* location = proposal->GetPlot();
    Id amount = 0;
    if (objects && location) {
        const auto& plot = objects->plots.plots.at(location->index);
        if (plot.GetOwner() != -1) {
            const auto* city = objects->FindCity(c6::teleport_operations::GetOwningCity(plot));
            if (city) {
                const Id percent = city->GetCulturalIdentity().GetAccumulatedIdentityPercent(owner->GetPlayerId()) >> 8;
                if (m_iThresholdPercent > 0) {
                    const auto capped = std::min(percent, m_iThresholdPercent);
                    amount = Id(std::uint32_t(capped) * std::uint32_t(m_iMaxAmount)) / m_iThresholdPercent;
                    if (removing) amount = Id(0u - std::uint32_t(amount));
                }
            }
        }
    }
    if (const auto* player = owner->GetPlayer())
        proposal->EditCombat().AdjustPlayerStrengthModifier(player->GetID(), amount);
    return true;
}

// Linux XP2 RVA 0x23a9a60
bool AdjustUnitStrengthFromCulturalIdentity::Apply(const Object& subject) {
    return Adjust(subject, false);
}

// Linux XP2 RVA 0x23a9b80
bool AdjustUnitStrengthFromCulturalIdentity::Remove(const Object& subject) {
    return Adjust(subject, true);
}

// XP2 pending 0x23a9ca0
void AdjustUnitStrengthFromCulturalIdentity::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23a9ca0: push   rbx
    0x23a9ca1: mov    rbx,rsi
    0x23a9ca4: mov    esi,DWORD PTR [rdi+0x40]
    0x23a9ca7: mov    rdi,rbx
    0x23a9caa: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23a9caf: mov    rdi,rbx
    0x23a9cb2: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23a9cb7: lea    rdx,[rip+0xaf1596]        # 2e9b254 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b24>
    0x23a9cbe: mov    rdi,rbx
    0x23a9cc1: mov    esi,eax
    0x23a9cc3: pop    rbx
    0x23a9cc4: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    xp2::unimplemented(0x23a9ca0);
}

// XP2 pending 0x2436610
// XP2 pending 0x2436640
void AdjustUnitStrengthFromCulturalIdentity::Destruct() {
    /* XP2 assembly
    0x2436610: push   rbx
    0x2436611: mov    rbx,rdi
    0x2436614: mov    rax,QWORD PTR [rip+0x16d7e7d]        # 3b0e498 <vtable for GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity+0xba5d0>
    0x243661b: add    rax,0x10
    0x243661f: mov    QWORD PTR [rbx],rax
    0x2436622: lea    rdi,[rbx+0x28]
    0x2436626: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243662b: lea    rdi,[rbx+0x10]
    0x243662f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2436634: mov    rdi,rbx
    0x2436637: pop    rbx
    0x2436638: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436640: push   rbx
    0x2436641: mov    rbx,rdi
    0x2436644: call   1f8cd60 <GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity::~AdjustUnitStrengthFromCulturalIdentity()@plt>
    0x2436649: mov    rdi,rbx
    0x243664c: pop    rbx
    0x243664d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436610);
}

// XP2 pending 0x25968e0
void AdjustUnitStrengthFromCulturalIdentity::Construct() {
    /* XP2 assembly
    0x25968e0: push   rbx
    0x25968e1: mov    rbx,rdi
    0x25968e4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25968e9: mov    rax,QWORD PTR [rip+0x1577ba8]        # 3b0e498 <vtable for GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity+0xba5d0>
    0x25968f0: add    rax,0x10
    0x25968f4: mov    QWORD PTR [rbx],rax
    0x25968f7: xorps  xmm0,xmm0
    0x25968fa: movups XMMWORD PTR [rbx+0x20],xmm0
    0x25968fe: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2596902: mov    QWORD PTR [rbx+0x30],0x0
    0x259690a: pop    rbx
    0x259690b: ret
    */
    xp2::unimplemented(0x25968e0);
}

} // namespace GameEffects::Effects
