#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/Map/Player/Visibility/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Player_Visibility_Instance = 6;

// Linux XP2 RVA 0x2bba130
OStream& operator<<(OStream& stream, const GameCore::Map::Player::Visibility::Instance& value) {
    stream << CurrentVersion_Map_Player_Visibility_Instance;
    EnumToStream(stream, value.m_ePlayer);
#ifndef _WIN32
    stream << value.m_uiCachedNumRevealedHexes;
    stream << value.m_bCachedNumRevealedHexesOld;
#else
    stream << const_cast<GameCore::Map::Player::Visibility::Instance &>(value).GetNumRevealedHexes();
    stream << false;
#endif
    WriteArray(stream, &value.m_pbPlayerRevealed.get().front(), value.m_pbPlayerRevealed.get().size());
    stream << value.m_aExplicitLayers;
    stream << value.m_aOutgoingVisibility;
    stream << value.m_aOutgoingVisibilityBlockers;
    return stream;
}

// Linux XP2 RVA 0x2bba1e0
IStream& operator>>(IStream& stream, GameCore::Map::Player::Visibility::Instance& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_ePlayer);
#ifndef _WIN32
    ReadVersioned(stream, value.m_uiCachedNumRevealedHexes.edit(), version, 3, 0);
    ReadVersioned(stream, value.m_bCachedNumRevealedHexesOld.edit(), version, 3, false);
#else
    uint numRevealedHexes;
    ReadVersioned(stream, numRevealedHexes, version, 3, 0);
    bool numRevealedHexesOld;
    ReadVersioned(stream, numRevealedHexesOld, version, 3, false);
#endif
    ReadArray(stream, &value.m_pbPlayerRevealed.edit().front(), value.m_pbPlayerRevealed.edit().size());

    if (version >= 2) {
        stream >> value.m_aExplicitLayers;
        auto& aCombinedLayer = value.m_aCombinedLayers.edit();
        aCombinedLayer.clear();
        const auto& explicitLayers = value.m_aExplicitLayers.get();
        for (auto iter = explicitLayers.begin(); iter != explicitLayers.end(); ++iter) {
            const auto& kLayer = *iter;
            aCombinedLayer.push_back(GameCore::Map::Player::Visibility::Instance::Layer(
                kLayer.m_id, aCombinedLayer.size()));
        }
        value.Validate();
        value.InitializeVisibilityLayer();
    } else {
        uint layerCount;
        stream >> layerCount;
        for (uint i = 0; i < layerCount; ++i) {
            uint layerID;
            stream >> layerID;
            value.AddLayer(GameCore::Map::Player::Visibility::EXPLICIT, layerID).ReadCountData(stream);
        }
    }

    if (version == 4) {
        GameCore::Map::Player::Visibility::SharedVisibilityPlayerList importTemp;
        stream >> importTemp;
        for (GameCore::PlayerTypes& ePlayer : importTemp) {
            GameCore::Map::Player::Visibility::PlayerTypeCount newCount;
            newCount.ePlayer = ePlayer;
            newCount.uCount = 1;
            value.m_aOutgoingVisibility.edit().push_back(newCount);
        }
    } else if (version >= 5) {
        stream >> value.m_aOutgoingVisibility.edit();
    }

    if (version >= 6) {
        stream >> value.m_aOutgoingVisibilityBlockers.edit();
    }
    return stream;
}

} // namespace Serialization
