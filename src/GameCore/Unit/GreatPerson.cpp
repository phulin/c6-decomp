#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <stdexcept>

namespace GameCore::Unit {

// Linux XP2 RVA 0x242a2c0
GreatPerson::GreatPerson(const GreatPerson&) = default;

// Linux XP2 RVA 0x242a300
GreatPerson::~GreatPerson() = default;

// Linux XP2 RVA 0x2c19550
GreatPerson::GreatPerson()
    : m_pUnit(nullptr), m_eIndividual(GreatPersonIndividualTypes(-1)),
      m_eClass(GreatPersonClassTypes(-1)), m_iActionCharges(0) {}

// Linux XP2 RVA 0x2c19570
void GreatPerson::Reset() {
    m_eIndividual = GreatPersonIndividualTypes(-1);
    m_eClass = GreatPersonClassTypes(-1);
    m_iActionCharges = 0;
}

// Linux XP2 RVA 0x2c19580
void GreatPerson::Initialize(Instance* unit) {
    m_pUnit = unit;
    Reset();
}

// Linux XP2 RVA 0x203b890
bool GreatPerson::IsGreatPerson() const {
    return m_eIndividual != GreatPersonIndividualTypes(-1) && m_eClass != GreatPersonClassTypes(-1);
}

// Linux XP2 RVA 0x242a2f0
GreatPersonIndividualTypes GreatPerson::GetIndividual() const { return m_eIndividual; }

// Linux XP2 RVA 0x2429d50
GreatPersonClassTypes GreatPerson::GetClass() const { return m_eClass; }

// Linux XP2 RVA 0x2803530
int GreatPerson::GetActionCharges() const { return m_iActionCharges; }

void GreatPerson::ReportChange() const {
    if (const auto* unit = m_pUnit.get(); unit && unit->roster && unit->roster->report_great_person)
        unit->roster->report_great_person(*unit);
}

// Linux XP2 RVA 0x2c195c0
void GreatPerson::ChangeActionCharges(int delta) {
    const int value = static_cast<int>(static_cast<unsigned>(m_iActionCharges) + delta);
    if (value < 0) return;
    m_iActionCharges = value;
    ReportChange();
}

// Linux XP2 RVA 0x2c19790
void GreatPerson::Set(GreatPersonIndividualTypes individual, GreatPersonClassTypes type, int charges) {
    m_eIndividual = individual;
    m_eClass = type;
    m_iActionCharges = charges;
    ReportChange();
}

// XP2 pending 0x2c196f0
void GreatPerson::GetPassiveNameText(String::Basic & sText) const {
    /* XP2 assembly
    0x2c196f0: push   r15
    0x2c196f2: push   r14
    0x2c196f4: push   rbx
    0x2c196f5: mov    rbx,rsi
    0x2c196f8: mov    r14,rdi
    0x2c196fb: lea    rsi,[rip+0x1e3650]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c19702: mov    rdi,rbx
    0x2c19705: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c1970a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c1970f: test   rax,rax
    0x2c19712: je     2c19736
    0x2c19714: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x2c19719: mov    r15,rax
    0x2c1971c: mov    rdi,r14
    0x2c1971f: call   1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    0x2c19724: mov    rdi,r15
    0x2c19727: mov    esi,eax
    0x2c19729: mov    rdx,rbx
    0x2c1972c: pop    rbx
    0x2c1972d: pop    r14
    0x2c1972f: pop    r15
    0x2c19731: jmp    1f17910 <GameCore::Game::GreatPeople::GetPassiveNameText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x2c19736: pop    rbx
    0x2c19737: pop    r14
    0x2c19739: pop    r15
    0x2c1973b: ret
    */
    xp2::unimplemented(0x2c196f0);
}

// XP2 pending 0x2c19740
void GreatPerson::GetPassiveEffectText(String::Basic & sText) const {
    /* XP2 assembly
    0x2c19740: push   r15
    0x2c19742: push   r14
    0x2c19744: push   rbx
    0x2c19745: mov    rbx,rsi
    0x2c19748: mov    r14,rdi
    0x2c1974b: lea    rsi,[rip+0x1e3600]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2c19752: mov    rdi,rbx
    0x2c19755: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c1975a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2c1975f: test   rax,rax
    0x2c19762: je     2c19786
    0x2c19764: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x2c19769: mov    r15,rax
    0x2c1976c: mov    rdi,r14
    0x2c1976f: call   1fb93b0 <GameCore::Unit::GreatPerson::GetIndividual() const@plt>
    0x2c19774: mov    rdi,r15
    0x2c19777: mov    esi,eax
    0x2c19779: mov    rdx,rbx
    0x2c1977c: pop    rbx
    0x2c1977d: pop    r14
    0x2c1977f: pop    r15
    0x2c19781: jmp    1f47c70 <GameCore::Game::GreatPeople::GetPassiveEffectText(GameCore::GreatPersonIndividualTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&) const@plt>
    0x2c19786: pop    rbx
    0x2c19787: pop    r14
    0x2c19789: pop    r15
    0x2c1978b: ret
    */
    xp2::unimplemented(0x2c19740);
}

// Linux XP2 RVA 0x2c1abf0
void GreatPerson::GetActivationPlots(const Simulation::GreatPeople::GreatActivation& game,
                                     ::Types::Vector<unsigned, ::Types::LinearAlloc::Default<1, 0>>& indices,
                                     int range) const {
    Movement::PlotList plots;
    GetActivationPlots(game, plots, range);
    indices.clear();
    for (const auto& plot : plots) indices.emplace_back(static_cast<unsigned>(plot.index));
}

// Linux XP2 RVA 0x2c1acb0
void GreatPerson::GetActivationPlots(const Simulation::GreatPeople::GreatActivation& game,
                                     Movement::PlotList& plots, int range) const {
    plots.clear();
    const auto& map = game.world.religions.map;
    const auto* visibility = game.world.grants.game.visibility;
    if (m_pUnit.IsNULL() || !visibility)
        throw std::logic_error("Great Person targeting requires a unit and player visibility");
    const auto& sight = visibility->GetVisibility(m_pUnit->GetOwner());
    const auto visit = [&](const Map::IInstance::Plot* plot) { VisitActivationPlot(game, sight, plot, plots); };
    if (range == -1) {
        const int count = static_cast<int>(map.GetPlotCount());
        for (int i = 0; i < count; ++i) visit(map.GetPlot(i));
    } else {
        const auto* center = m_pUnit->GetPlot(map);
        if (!center) throw std::logic_error("local Great Person targeting requires a placed unit");
        map.IterateNeighbors(center, static_cast<unsigned>(range), visit);
    }
}

// Linux XP2 RVA 0x2c1adb0
void GreatPerson::VisitActivationPlot(const Simulation::GreatPeople::GreatActivation& game,
                                      const Map::Player::Visibility::Instance& sight,
                                      const Map::IInstance::Plot* plot, Movement::PlotList& plots) const {
    if (!plot || !sight.IsRevealed(plot->GetLocation())) return;
    Simulation::GreatPeople::ActivationResults results;
    if (game.CanActivate(*m_pUnit, plot->GetLocation(), results))
        plots.emplace_back(plot->GetIndex(game.world.religions.map));
}

// XP2 pending 0x2c1b150
AutoVariableString GreatPerson::toString() const {
    /* XP2 assembly
    0x2c1b150: push   r14
    0x2c1b152: push   rbx
    0x2c1b153: push   rax
    0x2c1b154: mov    rbx,rsi
    0x2c1b157: mov    r14,rdi
    0x2c1b15a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c1b15f: mov    esi,0x200
    0x2c1b164: mov    rdi,r14
    0x2c1b167: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c1b16c: mov    edx,DWORD PTR [rbx+0x8]
    0x2c1b16f: mov    ecx,DWORD PTR [rbx+0xc]
    0x2c1b172: mov    r8d,DWORD PTR [rbx+0x10]
    0x2c1b176: lea    rsi,[rip+0x356889]        # 2f71a06 <typeinfo name for GameCore::Unit::GreatPerson::CanActivate(GameCore::Definition::GreatPersonIndividual const* const&, GameCore::PlayerTypes, bool, GameCore::PlotCoord, GameCore::Requirements::Results&)::$_6+0xa6>
    0x2c1b17d: xor    eax,eax
    0x2c1b17f: mov    rdi,r14
    0x2c1b182: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c1b187: mov    rax,r14
    0x2c1b18a: add    rsp,0x8
    0x2c1b18e: pop    rbx
    0x2c1b18f: pop    r14
    0x2c1b191: ret
    0x2c1b192: mov    rbx,rax
    0x2c1b195: mov    rdi,r14
    0x2c1b198: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c1b19d: mov    rdi,rbx
    0x2c1b1a0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2c1b150);
}

// Linux XP2 RVA 0x2c3bf40
GreatPerson& GreatPerson::operator=(GreatPerson&&) = default;

} // namespace GameCore::Unit
