#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f6a0
bool SetEmbassy::IsValid() const { return true; }

// Linux XP2 RVA 0x290f3b0
SetEmbassy::SetEmbassy(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290f7c0
void SetEmbassy::Register() {
    Manager::RegisterName("SET_EMBASSY");
    Manager::Register(Types::Type::SET_EMBASSY, &SetEmbassy::Create);
}

} // namespace GameCore::Diplomacy::Action
