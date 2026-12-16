#include "GameCore/Player/Formations.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b04dd0
Formations::Formations(std::int32_t player) : owner(player) {}

Formations::Formations(Simulation::Initialization::GrantPlayer& player)
    : owner(-1), roster(&player) {}

Formations::Formations(const Formations& other) : owner(other.owner) {
    const auto& source = other.GetList();
    m_kFormations.Reserve(source.Capacity());
    for (unsigned i = 0; i < source.Capacity(); ++i)
        if (const auto* group = source.GetAtIndex(i)) m_kFormations.AddAt(i, *group);
    m_kFormations.Generation() = source.Generation();
    m_kFormations.RestoreFreeIndices(source.FreeIndices());
}

// Linux XP2 RVA 0x2b04de0
Formations::~Formations() = default;

// Linux XP2 RVA 0x2b04e00
void Formations::Initialize(std::int32_t player) { owner = player; }

// Linux XP2 RVA 0x2b04df0
void Formations::Reset() { m_kFormations.Clear(); }

// Linux XP2 RVA 0x2b04e10
void Formations::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2b04ed0
GameCore::Formation::Instance* Formations::CreateAt(unsigned id) {
    auto* group = m_kFormations.AddAt(id);
    group->roster = roster;
    return group;
}

// Linux XP2 RVA 0x2b04ee0
void Formations::Destroy(GameCore::Formation::Instance* group) {
    if (group) m_kFormations.Remove(group->GetID());
}

// Linux XP2 RVA 0x2b04f10
GameCore::Formation::Instance* Formations::Find(unsigned id) const { return m_kFormations.Find(id); }

// Linux XP2 RVA 0x2ba1850
Formations::FormationList::iterator Formations::Begin() { return m_kFormations.begin(); }

// Linux XP2 RVA 0x2ba1840
Formations::FormationList::iterator Formations::End() { return m_kFormations.end(); }

const Formations::FormationList& Formations::GetList() const { return m_kFormations; }
Formations::FormationList& Formations::EditList() { return m_kFormations; }
unsigned Formations::size() const { return m_kFormations.size(); }
bool Formations::empty() const { return m_kFormations.empty(); }

bool Formations::contains(unsigned id) const {
    const auto* group = Find(id);
    return group && group->GetID() == id;
}

const GameCore::Formation::Instance& Formations::at(unsigned id) const {
    const auto* group = Find(id);
    if (!group || group->GetID() != id) throw std::out_of_range("unknown formation ID");
    return *group;
}

GameCore::Formation::Instance& Formations::at(unsigned id) {
    return const_cast<GameCore::Formation::Instance&>(std::as_const(*this).at(id));
}

GameCore::Formation::Instance& Formations::operator[](unsigned id) {
    auto& group = *CreateAt(id);
    if (group.id == UINT32_MAX) group.id = id;
    return at(id);
}

} // namespace GameCore::Player
