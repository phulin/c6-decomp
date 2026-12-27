#include "GameCore/Cache/Player/InstanceValues.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "au/GameCore/Cache/Player/InstanceValues.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e2060
InstanceValues::InstanceValues(GameCore::Cache::Player::Instance * parent)
    : m_kCities(parent),
      m_kDistricts(parent),
      m_kTechs(parent),
      m_kUnits(parent),
      m_kCulture(parent),
      m_kDiplomacy(parent),
      m_kReligion(parent),
      m_kResources(parent),
      m_kTrade(parent),
      m_kTreasury(parent),
      m_kWMDs(parent),
      m_kImprovements(parent),
      m_kStats(parent),
      m_kGreatPeoplePoints(parent),
      m_kInfluence(parent),
      m_kDiplomaticAI(parent),
      m_kGrandStrategicAI(parent),
      m_kInfluenceMap(parent),
      m_kGovernors(parent) {}

} // namespace GameCore::Cache::Player
