#include "GameCore/Rules/Civilizations/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bd87b0
void GameCore::Rules::Civilizations::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Civilizations {

// Linux XP2 RVA 0x2bd8720
bool Instance::IsKindOf(uint type) const { return type == 0 || type == 0x2ea66215; }

// Linux XP2 RVA 0x2bd8740
bool Instance::IsFinalKindOf(uint type) const { return type == 0x2ea66215; }

// Linux XP2 RVA 0x2bd8810
uint Instance::GetID() const { return 0x2ea66215; }

} // namespace GameCore::Rules::Civilizations

// Linux XP2 RVA 0x2bd8790
void GameCore::Rules::Civilizations::Instance::Write(::Serialization::OStream &) {}
