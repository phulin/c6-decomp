#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2bd88b0
bool Instance::IsKindOf(uint type) const {
    return type == 0 || type == 0x8256dbe1;
}

// Linux XP2 RVA 0x2bd88d0
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0x8256dbe1;
}

// Linux XP2 RVA 0x2bd8920
void Instance::Write(::Serialization::OStream &) {}

} // namespace GameCore::Rules::Combat

// Linux XP2 RVA 0x2bd8940
void GameCore::Rules::Combat::Instance::InitializePostLoad() {}
