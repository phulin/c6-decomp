#include "GameCore/Cache/Player/InstanceValues.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e2060
InstanceValues::InstanceValues(Instance* parent)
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

// Implicit special members.
// Linux XP2 RVA 0x27e33e0
InstanceValues::~InstanceValues() = default;

} // namespace GameCore::Cache::Player
