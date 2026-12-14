#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IUnitExperience1.hpp"

namespace GameCore::Exports {

class UnitExperience : public GameCore::Interfaces::IUnitExperience1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    UnitExperience(GameCore::Unit::Experience * pkExperience);
    ~UnitExperience();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c94010
    virtual void FillCache(GameCore::UnitExperience::Reflection::Constants1 * pkBuffer);
    // XP2 declaration 0x2c94020
    void FillCache(GameCore::UnitExperience::Reflection::Variants1 * pkBuffer) override;
    // XP2 declaration 0x2c94030
    unsigned int GetPromotionListSize() override;
    // XP2 declaration 0x2c94040
    void GetPromotionList(bool * pkBuffer, unsigned int uiBufferSize) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Unit::Experience * m_pkExperience;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
