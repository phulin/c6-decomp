#include "GameCore/City/Commands/Destroy.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x2819b20
GameCore::City::Commands::Destroy * Destroy::Create() { return new Destroy(); }

} // namespace GameCore::City::Commands
