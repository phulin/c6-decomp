#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player { class Goody_Hut; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Goody_Hut &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Goody_Hut &);
}

namespace GameCore::Player {

class Goody_Hut {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Goody_Hut &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Goody_Hut &);
    FAutoArchiveClassContainer<GameCore::Player::Goody_Hut> m_syncArchive;
    GameCore::Player::Instance * m_pkParent;
    bool m_applyingGoody;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Goody_Hut> m_aiPlayerGoodies;
public:
    // XP2 declaration 0x2b061d0
    Goody_Hut(GameCore::Player::Instance * pkParent);
    // XP2 declaration 0x2b06290
    ~Goody_Hut();
    // XP2 declaration 0x2b062b0
    void Initialize(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2b06380
    void Uninitialize();
    // XP2 declaration 0x2b06320
    void Reset();
    // XP2 declaration 0x2b06db0
    void ApplyGoodyHut(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::ImprovementTypes goodyHutType);
private:
    // XP2 declaration 0x2b06390
    GameCore::Definition::GoodyHutSubTypeReference GetNewType(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot, GameCore::ImprovementTypes goodyHutType);
    // XP2 declaration 0x2b068e0
    bool IsValid(const GameCore::Definition::GoodyHutSubTypeReference & kSubType, GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot);
};

} // namespace GameCore::Player
