#include "GameCore/City/Commands/RangeAttack.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281ddd0
GameCore::City::Commands::RangeAttack * RangeAttack::Create() { return new RangeAttack(); }

} // namespace GameCore::City::Commands
