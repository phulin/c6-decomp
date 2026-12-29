#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_District.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PotentialTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Team.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"

#include <cstdint>
#include <memory>
#include <tuple>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e9d40
GameCore::Game::Instance * Congress::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23e9d60
const GameCore::Game::Instance * Congress::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23e9c90
bool GameEffects::Objects::Congress::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e9a20
static const GameEffects::ModifierObjectTypeId Congress_TypeId = {0x4cc798de, 0x25c9, 0x41ea, {0x8a, 0xad, 0xaa, 0x5f, 0xc2, 0x5f, 0xdc, 0xf7}};
GameEffects::ModifierObjectTypeId Congress::GetTypeId() const {
    return Congress_TypeId;
}

// Linux XP2 RVA 0x23e9a40
std::string Congress::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_CONGRESS";
}

// Linux XP2 RVA 0x23e9a80
std::string Congress::GetName() const {
    return "World Congress";
}

// Linux XP2 RVA 0x23e9b50
std::string Congress::ToString() const {
    std::stringstream stream;
    stream << "World Congress";
    return stream.str();
}

// Linux XP2 RVA 0x23e9ac0
IModifierObjectInterface* Congress::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Congress::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23e9ca0
bool Congress::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Congress::GetTypeId()))
        return rhs.GetTypeId() < Congress::GetTypeId();
    return false;
}

// Linux XP2 RVA 0x23e9d10
bool Congress::operator==(const IModifierObject& rhs) const {
    return rhs.GetTypeId() == Congress::GetTypeId();
}

} // namespace GameEffects::Objects

static unsigned int Serialization_Congress_CurrentVersion = 1;

namespace Serialization {

// Linux XP2 RVA 0x23e9d80
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Congress>&) {
    saveTo << Serialization_Congress_CurrentVersion;
    return saveTo;
}

// Linux XP2 RVA 0x23e9da0
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Congress>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;
    writeTo = std::static_pointer_cast<GameEffects::Objects::Congress>(
        GameEffects::MakeCongressObject());
    return loadFrom;
}

} // namespace Serialization

namespace GameEffects::Objects {

Congress::~Congress() {}

} // namespace GameEffects::Objects

namespace GameEffects::Objects {

Congress::Congress() = default;

} // namespace GameEffects::Objects
