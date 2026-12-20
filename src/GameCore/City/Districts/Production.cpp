#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::City {

Districts::Districts(GameCore::Player::Districts& owner, GameCore::Map::Improvement::Yields& map,
                     std::vector<Simulation::DistrictWork*> rows, Id location, Id repair)
    : roster(&owner), rules(&map), districts(std::move(rows)), center(location), repair_percent(repair) {}

GameCore::Player::Districts& Districts::Roster() const {
    if (roster) return *roster;
    if (production) return production->Roster();
    throw std::logic_error("missing district production roster");
}

GameCore::Map::Improvement::Yields& Districts::Yields() const {
    if (rules) return *rules;
    if (production) return production->Yields();
    throw std::logic_error("missing district yield rules");
}

// Linux XP2 RVA 0x2884c70
Districts::Districts(Districts* const& binding) : production(binding) {}

// Linux XP2 RVA 0x2884cb0
Districts::~Districts() { DestroyAll(); }

void Districts::SetExtraDistricts(Id count) {
    extra_districts = count;
    if (production) production->extra_districts = count;
}

// Linux XP2 RVA 0x28b0180
Districts& Districts::operator=(Districts&& other) {
    if (this == &other) return *this;
    parent = other.parent;
    // The host placement and queue binding belong to the destination city.
    ids = std::move(other.ids);
    SetExtraDistricts(other.GetExtraDistricts());
    return *this;
}

// XP2 pending 0x2885490
AutoVariableString Districts::toString() const {
    /* XP2 assembly
    0x2885490: push   r14
    0x2885492: push   rbx
    0x2885493: push   rax
    0x2885494: mov    rbx,rsi
    0x2885497: mov    r14,rdi
    0x288549a: lea    rsi,[rip+0x69d06b]        # 2f2250c <typeinfo name for GameCore::City::Districts::GetMatchOccupiedByEnemy() const::$_2+0x3c>
    0x28854a1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x28854a6: add    rbx,0x8
    0x28854aa: mov    rdi,r14
    0x28854ad: mov    rsi,rbx
    0x28854b0: call   1dfff20 <AutoVariableString& operator<< <unsigned int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28854b5: mov    rax,r14
    0x28854b8: add    rsp,0x8
    0x28854bc: pop    rbx
    0x28854bd: pop    r14
    0x28854bf: ret
    0x28854c0: mov    rbx,rax
    0x28854c3: mov    rdi,r14
    0x28854c6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28854cb: mov    rdi,rbx
    0x28854ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2885490);
}


} // namespace GameCore::City
