#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bf1410
void GameCore::Rules::Players::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Players {

// Linux XP2 RVA 0x2bf13b0
Instance::Instance() = default;

} // namespace GameCore::Rules::Players

// Linux XP2 RVA 0x2bf13f0
void GameCore::Rules::Players::Instance::Write(::Serialization::OStream &) {}
