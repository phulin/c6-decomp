#include "GameCore/Definition/Improvement_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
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

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cbb0
void Improvement_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cbe0
const char * Improvement_XP2::GetTypeName() const {
    return m_ImprovementType.c_str();
}

} // namespace GameCore::Definition
