#include "GameCore/Rules/Techs/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bf23e0
void GameCore::Rules::Techs::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Techs {

// Linux XP2 RVA 0x2bf2350
bool Instance::IsKindOf(uint type) const { return type == 0 || type == GetID(); }

// Linux XP2 RVA 0x2bf2370
bool Instance::IsFinalKindOf(uint type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bf2440
uint Instance::GetID() const { return 0xe09a3f3c; }

} // namespace GameCore::Rules::Techs

// Linux XP2 RVA 0x2bf23c0
void GameCore::Rules::Techs::Instance::Write(::Serialization::OStream &) {}
