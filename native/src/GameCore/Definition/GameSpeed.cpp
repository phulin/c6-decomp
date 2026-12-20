#include "GameCore/Definition/GameSpeed.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e3cd0
const char * GameSpeed::GetGameSpeedType() const {
    return m_GameSpeedType.c_str();
}

// Linux XP2 RVA 0x231c0e0
void GameSpeed::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c110
const char * GameSpeed::GetTypeName() const {
    return m_GameSpeedType.c_str();
}

} // namespace GameCore::Definition
