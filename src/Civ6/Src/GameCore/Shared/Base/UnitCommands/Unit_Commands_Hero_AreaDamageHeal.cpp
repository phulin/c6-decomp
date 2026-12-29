#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_AreaDamageHeal.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameCore/Unit/Commands/HeroAreaDamageHeal.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d83d40
void HeroAreaDamageHeal::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto& diplomacy = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy();
    pkUnit->GetLocationLayer();
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return;

    const auto& units = map->GetUnits();
    for (int direction = 0; direction < 6; ++direction) {
        const GameCore::PlotCoord adjacent = map->GetAdjacentPlotLocation(
            location, static_cast<GameCore::DirectionTypes>(direction));
        if (!adjacent.IsValid()) continue;

        int layer = 0;
        if (units.GetLayerCount() > 0) do {
            const auto& occupants = units.GetUnitsByIndex(adjacent, layer);
            for (auto unit = occupants.begin(), end = occupants.end(); unit != end; ++unit) {
                const GameCore::Player::ComponentID id(*unit);
                if (id == pkUnit->GetComponentID()) continue;

                if (id.GetOwner() == pkUnit->GetOwner()) {
                    auto* target = GameCore::Unit::CManager::EditUnit(id);
                    if (!target) continue;

                    GameCore::Unit::Manager::Edit().ChangeDamage(
                        target, -m_iStrength, static_cast<GameCore::PlayerTypes>(-1));
                    GameCore::Reporting::Event::Send(
                        0xef523425u, target->GetComponentID(),
                        target->GetLocation(), target->GetX(), target->GetY());
                } else if (diplomacy.IsAtWarWith(id.GetOwner())) {
                    auto* target = GameCore::Unit::CManager::EditUnit(id);
                    if (!target) continue;

                    GameCore::Unit::Manager::Edit().ChangeDamage(
                        target, m_iStrength, static_cast<GameCore::PlayerTypes>(-1));
                    GameCore::Reporting::Event::Send(
                        0xb085ed8du, target->GetComponentID(),
                        target->GetLocation(), target->GetX(), target->GetY());
                }
            }
            ++layer;
        } while (layer < units.GetLayerCount());
    }

    GameCore::Reporting::Event::Send(
        0x81748a58u, pkUnit->GetComponentID(),
        pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void HeroAreaDamageHeal::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

Localization::String HeroAreaDamageHeal::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << m_iStrength;
    return text;
}

} // namespace GameCore::Unit::Commands
