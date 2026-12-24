#include "GameCore/Context/Globals.hpp"
#include "GameCore/AI/MilitaryDefense.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Types/Vector.inl"

#include <utility>

namespace GameCore::AI {

// Linux XP2 RVA 0x214fe20
MilitaryDefense::Assignment::Assignment() : AssignedUnit(UINT32_MAX) {}

// Linux XP2 RVA 0x214f290
void MilitaryDefense::SetNeededDefenders(int num) {
    m_desiredNumUnits = num;
}

// Linux XP2 RVA 0x2146480
MilitaryDefense::MilitaryDefense()
    : m_player(nullptr), m_type(DefenseType::INVALID), m_subject(UINT32_MAX),
      m_desiredNumUnits(0), m_currentNumUnits(0) {}

// Linux XP2 RVA 0x21464e0
MilitaryDefense::MilitaryDefense(MilitaryDefense&& other)
    : m_player(nullptr), m_type(DefenseType::INVALID), m_subject(UINT32_MAX),
      m_desiredNumUnits(0) {
    // XP2 leaves m_currentNumUnits unset before the swap in move assignment.
    *this = std::move(other);
}

// Linux XP2 RVA 0x2146560
MilitaryDefense& MilitaryDefense::operator=(MilitaryDefense&& other) {
    std::swap(m_player, other.m_player);
    std::swap(m_type, other.m_type);
    std::swap(m_subject, other.m_subject);
    std::swap(m_desiredNumUnits, other.m_desiredNumUnits);
    std::swap(m_currentNumUnits, other.m_currentNumUnits);
    std::swap(m_assignments, other.m_assignments);
    return *this;
}

// Linux XP2 RVA 0x2146610
// Linux XP2 RVA 0x2146640
MilitaryDefense::~MilitaryDefense() = default;

// Linux XP2 RVA 0x21466a0
void MilitaryDefense::Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion) {
    m_player = player;
    m_subject = chokepointRegion;
    m_type = DefenseType::CHOKE;
    m_desiredNumUnits = 1;
}

// Linux XP2 RVA 0x2159a50
bool MilitaryDefense::IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const {
    return m_type == defType;
}

// Linux XP2 RVA 0x2159a60
GameCore::IDType MilitaryDefense::GetId() const {
    return m_subject;
}

// Linux XP2 RVA 0x2146660
void MilitaryDefense::Initialize(const GameCore::City::Instance * city) {
    m_player = &Context::Globals::GetPlayer(city->GetOwner());
    m_subject = city->GetID();
    m_type = DefenseType::CITY;
    m_desiredNumUnits = 1;
}

} // namespace GameCore::AI

#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21466c0
void MilitaryDefense::Execute(const uint threadId) {
    m_currentNumUnits = 0;

    if (m_type == DefenseType::CITY) {
        const GameCore::City::Instance * city = m_player->GetCities().Find(m_subject);
        if (city == nullptr) {
            return;
        }

        if (m_assignments.size() != m_desiredNumUnits) {
            m_assignments.resize(m_desiredNumUnits);
        }

        for (Assignment & assignment : m_assignments) {
            if (!assignment.Location.IsValid()) {
                assignment.Location = city->GetLocation();
            }

            if (assignment.AssignedUnit != UINT32_MAX) {
                const GameCore::Unit::Instance * unit =
                    m_player->GetUnits().Find(assignment.AssignedUnit);
                if (unit == nullptr) {
                    assignment.Location = city->GetLocation();
                } else {
                    ++m_currentNumUnits;
                    Context::Globals::GetMap()->GetPlotDistance(unit->GetLocation(), city->GetLocation());
                }
            }
        }
        return;
    }

    if (m_type != DefenseType::CHOKE) {
        return;
    }

    bool unitsInPosition = true;
    for (Assignment & assignment : m_assignments) {
        const GameCore::Unit::Instance * unit =
            m_player->GetUnits().Find(assignment.AssignedUnit);
        if (unit == nullptr) {
            return;
        }

        unitsInPosition = !(unit->GetLocation() != assignment.Location);
        if (!unitsInPosition) {
            ++m_currentNumUnits;
            return;
        }
    }

    const GameCore::Map::Instance *const map = Context::Globals::GetMap();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        Context::Globals::GetPlayerVisibility(m_player->GetID());
    for (int i = 0; i < map->GetPlotCount(); ++i) {
        const GameCore::Map::Plot::Instance * plot = map->GetPlotUnchecked(i);
        if (plot->GetRegion() == nullptr) {
            continue;
        }
        if (plot->GetRegion()->GetID() != m_subject) {
            continue;
        }
        if (visibility.IsVisible(i)) {
            continue;
        }

        ++m_desiredNumUnits;
        Assignment & assignment = m_assignments.emplace_back();
        assignment.Location = plot->GetLocation();
        return;
    }
}

} // namespace GameCore::AI
