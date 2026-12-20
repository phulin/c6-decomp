#include "GameCore/Player/Units.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba5580
GameCore::Unit::Instance * Units::Find(GameCore::IDType id) const { return m_kUnits.Find(id); }

} // namespace GameCore::Player
