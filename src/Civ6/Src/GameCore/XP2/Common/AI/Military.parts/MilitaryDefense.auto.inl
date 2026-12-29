#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
namespace GameCore::AI {
inline void MilitaryDefense::SetNeededDefenders(int num) {
    m_desiredNumUnits = num;
}
}
namespace GameCore::AI {
inline MilitaryDefense::MilitaryDefense()
    : m_player(nullptr), m_type(DefenseType::INVALID), m_subject(UINT32_MAX),
      m_desiredNumUnits(0), m_currentNumUnits(0) {}
}
namespace GameCore::AI {
inline MilitaryDefense::MilitaryDefense(MilitaryDefense&& other)
    : m_player(nullptr), m_type(DefenseType::INVALID), m_subject(UINT32_MAX),
      m_desiredNumUnits(0) {
    // XP2 leaves m_currentNumUnits unset before the swap in move assignment.
    *this = std::move(other);
}
}
namespace GameCore::AI {
inline void MilitaryDefense::Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion) {
    m_player = player;
    m_subject = chokepointRegion;
    m_type = DefenseType::CHOKE;
    m_desiredNumUnits = 1;
}
}
namespace GameCore::AI {
inline bool MilitaryDefense::IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const {
    return m_type == defType;
}
}
namespace GameCore::AI {
inline GameCore::IDType MilitaryDefense::GetId() const {
    return m_subject;
}
}
namespace GameCore::AI {
inline void MilitaryDefense::Initialize(const GameCore::City::Instance * city) {
    m_player = &Context::Globals::GetPlayer(city->GetOwner());
    m_subject = city->GetID();
    m_type = DefenseType::CITY;
    m_desiredNumUnits = 1;
}
}
namespace GameCore::AI {
inline MilitaryDefense& MilitaryDefense::operator=(MilitaryDefense&& other) {
    std::swap(m_player, other.m_player);
    std::swap(m_type, other.m_type);
    std::swap(m_subject, other.m_subject);
    std::swap(m_desiredNumUnits, other.m_desiredNumUnits);
    std::swap(m_currentNumUnits, other.m_currentNumUnits);
    std::swap(m_assignments, other.m_assignments);
    return *this;
}
}
namespace GameCore::AI {
inline MilitaryDefense::~MilitaryDefense() = default;
}
