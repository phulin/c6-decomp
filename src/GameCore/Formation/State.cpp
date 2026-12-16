#include "GameCore/Formation/State.hpp"

#include "GameEffects/Validation.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"

namespace GameCore::Formation {

// Linux XP2 RVA 0x293b6f0
Instance::Instance(Simulation::ArchiveSync* sync) : m_syncArchive(*this, "Formation", sync) {
    m_syncArchive.Register("m_id", &id);
    m_syncArchive.Register("m_kLocation", &location);
    m_syncArchive.Register("m_eOwner", &owner);
    m_syncArchive.Register("m_xMovesRemaining", &remaining_q8);
    m_syncArchive.Register("m_eDomain", &domain);
    m_syncArchive.Register("m_bIsEmbarked", &embarked);
    m_syncArchive.Register("m_bCanEmbark", &can_embark);
    m_syncArchive.Register("m_bCanAttack", &can_attack);
    m_syncArchive.Register("m_bIsRangedCombat", &includes_ranged);
    m_syncArchive.Register("m_bCanCapture", &can_capture);
    m_syncArchive.Register("m_bHasMoved", &has_moved);
    m_syncArchive.Register("m_bHasMovedIntoZOC", &moved_into_zoc);
    m_syncArchive.Register("m_bIgnoresZOC", &ignores_zoc);
    m_syncArchive.Register("m_bEvaluatingOperation", &evaluating);
    m_syncArchive.Register("m_kLastPath", &cache);
    m_syncArchive.Register("m_kLastPathCacheLocation", &cache.location);
    m_syncArchive.Register("m_kUnitIDList", &members);
    m_syncArchive.getHeader().SetPriority(0);
}

Instance::Instance(std::vector<Simulation::Movement::Id> initial) : Instance() {
    members = std::move(initial);
}

Instance::Instance(const Instance& other) : Instance() {
    *this = other;
}

Instance& Instance::operator=(const Instance& other) {
    if (this != &other) {
        // A value copy never transfers the owning roster or borrows archive fields.
        members = other.members;
        remaining_q8 = other.remaining_q8;
        has_moved = other.has_moved;
        moved_into_zoc = other.moved_into_zoc;
        domain = other.domain;
        embarked = other.embarked;
        can_embark = other.can_embark;
        can_attack = other.can_attack;
        ignores_zoc = other.ignores_zoc;
        includes_ranged = other.includes_ranged;
        can_capture = other.can_capture;
        cache = other.cache;
        evaluating = other.evaluating;
        id = other.id;
        owner = other.owner;
        location = other.location;
        m_syncArchive.SetID(other.m_syncArchive.GetID());
    }
    return *this;
}

// Linux XP2 RVA 0x293bdf0
Instance::~Instance() {
    if (!m_syncArchive.variables.empty()) m_syncArchive.variables.back().dirty = true;
    if (!roster) return;
    for (auto member : members) {
        auto* unit = roster->units.Native().Find(member);
        if (!unit) continue;
        auto& moving = roster->movement.units;
        if (auto it = moving.find(unit->GetID()); it != moving.end())
            Simulation::Initialization::AssignFormation(*unit, it->second, std::nullopt);
    }
}

} // namespace GameCore::Formation
