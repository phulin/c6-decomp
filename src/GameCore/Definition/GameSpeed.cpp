#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/GameSpeed.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameCore/Definition/GameSpeed.cpp.h"

namespace GameCore::Definition {







// Linux XP2 RVA 0x227c100
// Linux XP2 RVA 0x227c150
GameSpeed::~GameSpeed() = default;



























// Linux XP2 RVA 0x21f9a50
void GameSpeed::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f9ab0
void GameSpeed::SetGameSpeedType(const char * gameSpeedType) {
    if (gameSpeedType) m_GameSpeedType = gameSpeedType;
    else m_GameSpeedType.Empty();
    m_GameSpeedTypeHash = gameSpeedType ? GameCore::Utilities::MakeHash(gameSpeedType) : 0;
}



// Linux XP2 RVA 0x21f9af0
void GameSpeed::SetName(const char * name) {
    if (name) m_Name = ::String::Basic(name);
    else m_Name.Clear();
}









} // namespace GameCore::Definition
