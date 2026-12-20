#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2be6310
void GameCore::Rules::Espionage::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Espionage {

// Linux XP2 RVA 0x2be6280
bool Instance::IsKindOf(uint type) const {
    return type == 0 || type == 0x34668093;
}

// Linux XP2 RVA 0x2be62a0
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0x34668093;
}

// Linux XP2 RVA 0x2be62f0
void Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bea510
uint Instance::GetID() const { return 0x34668093; }

} // namespace GameCore::Rules::Espionage

namespace GameCore::Rules::Espionage {

// Linux XP2 RVA 0x2be62b0
Instance::Instance() = default;

} // namespace GameCore::Rules::Espionage
