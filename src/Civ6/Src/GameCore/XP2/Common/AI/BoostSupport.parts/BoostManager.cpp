#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/AI/BoostManager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x1fc9580
OStream& operator<<(OStream& stream, const GameCore::AI::BoostManager& value) {
    const int version = 1;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_allowedActiveBoosts;
    stream << value.m_managedBoosts.size();
    for (const auto& boost : value.m_managedBoosts) {
        stream << boost.BehaviorTreeControlId;
        stream << boost.BoostUniquenessHash;
    }
    return stream;
}

// Linux XP2 RVA 0x1fc9630
IStream& operator>>(IStream& stream, GameCore::AI::BoostManager& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_player = &GameCore::Player::Manager::GetInstance().GetPlayer(player);
    stream >> value.m_allowedActiveBoosts;
    unsigned int count;
    stream >> count;
    value.m_managedBoosts.reserve(count);
    for (unsigned int i = 0; i < count; ++i) {
        value.m_managedBoosts.push_back();
        stream >> value.m_managedBoosts.back().BehaviorTreeControlId;
        stream >> value.m_managedBoosts.back().BoostUniquenessHash;
    }
    value.Initialize(value.m_player, value.m_allowedActiveBoosts);
    return stream;
}

} // namespace Serialization
