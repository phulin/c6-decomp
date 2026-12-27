#pragma once

#include "Libraries.hpp"

struct HksObject;
namespace hks { class InternString; }
namespace hks { class StructProto; }
struct lua_State;

#include "HksObjectType.hpp"
#include "hks/StructSlotType.hpp"
#include "hksBool.hpp"
#include "hksByte.hpp"
#include "hksSize.hpp"
#include "hksUint32.hpp"
#include "hksUshort16.hpp"

namespace hks {

class StructSlot {
protected:
    hks::InternString * m_name;
    hksUshort16 m_protoIndex;
    hksByte m_type;
    hks::StructSlotType m_specialSlot;
    hksByte m_slotIndex;
    hksByte m_slotPosIndex;
public:
    hksSize getSlotOffset() const;
    hksSize getSlotTypeOffset() const;
    hksUshort16 getProtoIndex() const;
    void setProtoIndex(hksUshort16);
    const hks::StructProto * getProto(lua_State *) const;
    hksUint32 getSlotIndex() const;
    hksUint32 getSlotPosIndex() const;
    hksBool isSpecial() const;
    hks::StructSlotType getSlotType() const;
    HksObjectType getType() const;
    hks::InternString * getName() const;
    const char * getUserFriendlyName() const;
    hksBool checkAssignmentType(const HksObject *) const;
    StructSlot();
protected:
    StructSlot(hks::InternString *, hksUshort16, HksObjectType, hksUint32);
};

} // namespace hks
