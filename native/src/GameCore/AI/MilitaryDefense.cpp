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
      m_desiredNumUnits(0), m_currentNumUnits(0) {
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
