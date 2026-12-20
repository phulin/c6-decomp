#include "GameCore/City/Commands/ManageCitizen.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/NameCity.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Commands/WMDStrike.hpp"
#include "GameCore/City/Commands/XP2/Purchase.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x281a7c0
GameCore::City::Commands::ManageCitizen * ManageCitizen::Create() { return new ManageCitizen(); }

} // namespace GameCore::City::Commands
