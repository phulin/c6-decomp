#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/TurnVisibility.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_TurnVisibility = 3;

// Linux XP2 RVA 0x29b0fb0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::TurnVisibility& value) {
    stream << CurrentVersion_Game_Gossip_TurnVisibility;
    stream << value.GetTurn();
    stream << value.GetViewingPlayer();
    stream << value.GetViewedPlayer();
    stream << static_cast<int>(value.GetVisibility());
    stream << value.GetSource();
    stream << value.GetSourceNameIndex();
    return stream;
}

// Linux XP2 RVA 0x29b1070
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::TurnVisibility& value) {
    int version;
    stream >> version;
    const int sources = GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions().GetCount();
    int field;
    stream >> field;
    value.SetTurn(field);
    stream >> field;
    value.SetViewingPlayer(static_cast<GameCore::PlayerTypes>(field));
    stream >> field;
    value.SetViewedPlayer(static_cast<GameCore::PlayerTypes>(field));
    stream >> field;
    value.SetVisibility(static_cast<GameCore::DiplomaticVisibilityTypes>(field));
    if (version < 2) {
        stream >> field;
        if (field < sources) value.SetSource(static_cast<GameCore::DiplomaticVisibilitySources>(field));
    } else {
        GameCore::DiplomaticVisibilitySources source;
        stream >> source;
        value.SetSource(source);
    }
    stream >> field;
    value.SetSourceNameIndex(field);
    return stream;
}

} // namespace Serialization
