#include "GameCore/Rules/Religions/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bf2250
void GameCore::Rules::Religions::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Religions {

// Linux XP2 RVA 0x2bf21c0
bool Instance::IsKindOf(uint type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bf21e0
bool Instance::IsFinalKindOf(uint type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bf22b0
uint Instance::GetID() const { return 0x64423157; }

} // namespace GameCore::Rules::Religions

// Linux XP2 RVA 0x2bf2230
void GameCore::Rules::Religions::Instance::Write(::Serialization::OStream &) {}
