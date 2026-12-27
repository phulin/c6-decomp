#include "Types/VectorLifetime.inl"
#include "GameCore/AI/GreatWorkCollectionAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x202af40
GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis()
    : m_building(static_cast<decltype(m_building)>(-1)), m_collectionType(static_cast<decltype(m_collectionType)>(-1)), m_collectionComplete(false), m_moveToBuilding(static_cast<decltype(m_moveToBuilding)>(-1)),
      m_neededGreatWork(static_cast<decltype(m_neededGreatWork)>(-1)), m_destinationSlot(-1), m_isInvalid(false) {}

} // namespace GameCore::AI
