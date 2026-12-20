#include "GameEffects/Requirements/CultureBombed.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2378170
const char * CultureBombed::GetTypeName() { return "REQUIREMENT_CULTURE_BOMBED"; }

// Linux XP2 RVA 0x2378180
void CultureBombed::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2378240
// Linux XP2 RVA 0x23782a0
CultureBombed::~CultureBombed() {
    m_OnCultureBombedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
