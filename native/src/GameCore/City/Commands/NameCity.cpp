#include "GameCore/City/Commands/NameCity.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281c320
GameCore::City::Commands::NameCity * NameCity::Create() { return new NameCity(); }

} // namespace GameCore::City::Commands
