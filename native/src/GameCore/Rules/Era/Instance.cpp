#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2be6180
void GameCore::Rules::Era::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Era {

// Linux XP2 RVA 0x2be60f0
bool Instance::IsKindOf(uint type) const { return type == 0 || type == 0xffb92716; }

// Linux XP2 RVA 0x2be6110
bool Instance::IsFinalKindOf(uint type) const { return type == 0xffb92716; }

// Linux XP2 RVA 0x2be61e0
uint Instance::GetID() const { return 0xffb92716; }

} // namespace GameCore::Rules::Era

// Linux XP2 RVA 0x2be6160
void GameCore::Rules::Era::Instance::Write(::Serialization::OStream &) {}
