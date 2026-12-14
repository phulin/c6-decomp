#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Rules/IInstance.hpp"
#include "xp2/GameCore/Rules/Players/Shared/Instance.hpp"

namespace xp2::GameCore::Rules::Players {

class Instance : public GameCore::Rules::Players::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bf1380
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf13a0
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2bf13b0
    Instance();
    // XP2 declaration 0x2bf13e0
    virtual void Read(Serialization::IStream & stream);
    // XP2 declaration 0x2bf13f0
    virtual void Write(Serialization::OStream & stream);
    // XP2 declaration 0x2bf1420
    virtual void Uninitialize();
    // XP2 declaration 0x2bf18f0
    // DWARF: Localization::String GetWarmongerLevel(int iWarmongerPoints);
    xp2::Type<"Localization::String"> GetWarmongerLevel(int iWarmongerPoints);
    // XP2 declaration 0x2bf2000
    virtual ~Instance();
private:
    unsigned int m_uiLastReadVersion;  // 0x8
};

} // namespace xp2::GameCore::Rules::Players
