#include "GameCore/City/Commands/XP1/Purchase.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::City::Commands::XP1 {

// Linux XP2 RVA 0x2820690
GameCore::City::Commands::XP1::Purchase * Purchase::Create() { return new Purchase(); }

// Linux XP2 RVA 0x2820700
Purchase::Purchase() = default;

} // namespace GameCore::City::Commands::XP1
