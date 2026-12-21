#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore {

// Linux XP2 RVA 0x2525e80
ImprovementInitializationParameters::ImprovementInitializationParameters(ImprovementTypes eType)
    : m_eType(eType), m_eBuilder{-1}, m_eDirection{-1}, m_bFromCityTransfer(false) {}

// Linux XP2 RVA 0x28bcf70
ImprovementInitializationParameters::ImprovementInitializationParameters()
    : m_eType{-1}, m_eBuilder{-1}, m_eDirection{-1}, m_bFromCityTransfer(false) {}

// Linux XP2 RVA 0x2a3ddc0
ImprovementInitializationParameters::ImprovementInitializationParameters(
    ImprovementTypes eType, PlayerTypes eBuilder, DirectionTypes eDirection, bool bFromCityTransfer)
    : m_eType(eType), m_eBuilder(eBuilder), m_eDirection(eDirection),
      m_bFromCityTransfer(bFromCityTransfer) {}

} // namespace GameCore
