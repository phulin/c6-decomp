#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/String/InternString.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/hksStruct.h"

void hks_obj_rawsetslot_assignment(lua_State*, hks::StructInst*, const HksObject*,
                                   unsigned, const char*, unsigned);
void hks_obj_rawsetslot_assignment_nogc(lua_State*, hks::StructInst*, const HksObject*,
                                        unsigned, const char*, unsigned);

void hks_obj_rawgetslot_outofline(lua_State*, const hks::StructInst*, hks::InternString*);
void hks_obj_rawsetslot_outofline(lua_State*, hks::StructInst*, hks::InternString*);

namespace hks {

// Three internal slots precede the script-visible fields. Each block starts
// with one word of type tags followed by seven words of values.
static __forceinline unsigned SlotPosition(unsigned slot) {
    const std::size_t block = slot / std::size_t(7);
    return static_cast<unsigned>(block * 8 + 1 + slot % std::size_t(7));
}

inline HksObjectType StructInst::getValueTypePosOffset(unsigned position) const {
    const auto* types = reinterpret_cast<const unsigned char*>(m_slotStorage + (position & ~std::size_t(7)));
    return static_cast<HksObjectType>(types[position & 7] & TYPE_MASK);
}

inline HksValue StructInst::getValuePosOffset(unsigned position) const {
    return m_slotStorage[position];
}

inline HksRegister StructInst::getPosOffset(unsigned position) const {
    HksRegister value;
    value.t = getValueTypePosOffset(position);
    value.v = getValuePosOffset(position);
    return value;
}

inline const char* InternString::getData() const { return m_data; }

static __forceinline void ReadNumber(const HksObject& value, double& number, bool& valid) {
    if ((value.t & TYPE_MASK) == TNUMBER) {
        number = value.v.number;
        valid = true;
    } else {
        valid = false;
    }
}

template<typename T>
static __forceinline int ReadSlot(lua_State* L, int index, int slot, T& result) {
    double number = 0;
    bool valid = false;
    const auto* instance = GetObject(L, index)->v.tstruct;
    const unsigned position = SlotPosition(slot + 3u);
    const auto& value = instance->getPosOffset(position);
    ReadNumber(value, number, valid);
    result = static_cast<T>(number);
    return valid;
}

static __forceinline int ReadSlot(lua_State* L, int index, int slot, const char*& result) {
    const auto* object = GetObject(L, index);
    const unsigned position = SlotPosition(static_cast<unsigned>(slot) + 3);
    const auto value = object->v.tstruct->getPosOffset(position);
    if ((value.t & TYPE_MASK) == TSTRING) {
        result = value.v.str->getData();
        return 1;
    }
    result = nullptr;
    return 0;
}

template<typename T>
static __forceinline void WriteSlot(lua_State* L, int index, const char* name, int slot, T number) {
    const auto* object = GetObject(L, index);
    const unsigned field = static_cast<unsigned>(slot) + 3;
    HksObject value;
    hks_obj_newnumber(static_cast<double>(number), &value);
    hks_obj_rawsetslot_assignment_nogc(L, object->v.tstruct, &value, field, name, SlotPosition(field));
}

template<typename T> struct _hks_rawsetslotv_translator;

template<> struct _hks_rawsetslotv_translator<const char*> {
    static void set(lua_State* L, StructInst* object, unsigned field, const char* name,
                    unsigned position, const char* text) {
        HksObject value;
        if (text) {
            const auto length = hkss_stringLength(text);
            value.v.str = L->m_global->m_stringTable.internHashed(L, text, length, HashString(text, length));
            value.t = TSTRING;
        } else {
            hks_obj_newnil(&value);
        }
        hks_obj_rawsetslot_assignment(L, object, &value, field, name, position);
    }
};

} // namespace hks

__declspec(dllexport) void hks_rawsetslotv(lua_State* L, int index, const char* name,
                                          int slot, const char* text) {
    const auto* object = GetObject(L, index);
    const unsigned field = static_cast<unsigned>(slot) + 3;
    hks::_hks_rawsetslotv_translator<const char*>::set(L, object->v.tstruct, field, name,
                                                      hks::SlotPosition(field), text);
}

__declspec(dllexport) void hks_rawsetslotv(lua_State* L, int index, const char* name,
                                          int slot, const void* ptr) {
    const auto* object = GetObject(L, index);
    const unsigned field = static_cast<unsigned>(slot) + 3;
    HksObject value;
    hks_obj_newlightuserdata(const_cast<void*>(ptr), &value);
    hks_obj_rawsetslot_assignment_nogc(L, object->v.tstruct, &value, field, name, hks::SlotPosition(field));
}

// The two sets of exports share the same implementations. On Win64 the
// int and long overloads have distinct C++ names and identical layouts.
#define HKS_READ_SLOT(Type) \
    __declspec(dllexport) int hks_rawgetslotv(lua_State* L, int index, const char*, int slot, Type& value) { \
        return hks::ReadSlot(L, index, slot, value); \
    } \
    __declspec(dllexport) int hksi_hks_rawgetslotv(lua_State* L, int index, const char*, int slot, Type& value) { \
        return hks::ReadSlot(L, index, slot, value); \
    }

#define HKS_NUMBER_SLOT(Type) \
    HKS_READ_SLOT(Type) \
    __declspec(dllexport) void hks_rawsetslotv(lua_State* L, int index, const char* name, int slot, Type value) { \
        hks::WriteSlot(L, index, name, slot, value); \
    } \
    __declspec(dllexport) void hksi_hks_rawsetslotv(lua_State* L, int index, const char* name, int slot, Type value) { \
        hks::WriteSlot(L, index, name, slot, value); \
    }

HKS_READ_SLOT(const char*)
HKS_READ_SLOT(int)
HKS_NUMBER_SLOT(short)
HKS_NUMBER_SLOT(unsigned short)
HKS_NUMBER_SLOT(unsigned int)
HKS_NUMBER_SLOT(long)
HKS_NUMBER_SLOT(unsigned long)
HKS_NUMBER_SLOT(std::int64_t)
HKS_NUMBER_SLOT(std::uint64_t)
HKS_NUMBER_SLOT(float)
HKS_NUMBER_SLOT(double)

#undef HKS_NUMBER_SLOT
#undef HKS_READ_SLOT

__declspec(dllexport) void hks_rawsetslotv(lua_State* L, int index, const char* name,
                                          int slot, int value) {
    hks::WriteSlot(L, index, name, slot, value);
}

// Negative slot numbers use the field name instead of a storage offset.
static __forceinline hks::InternString* SlotName(lua_State* L, const char* name) {
    const auto length = hkss_stringLength(name);
    const auto& key = hks_obj_newlstringhashed(L, name, length, HashString(name, length));
    return key.v.str;
}

__declspec(dllexport) __forceinline void hksi_hks_rawgetslot(lua_State* L, int index, const char* name, int slot) {
    const auto* object = GetObject(L, index)->v.tstruct;
    if (slot >= 0) {
        const auto value = object->getPosOffset(hks::SlotPosition(slot + 3u));
        auto* const top = L->m_apistack.top;
        *top = value;
        L->m_apistack.top = top + 1;
    } else {
        hks_obj_rawgetslot_outofline(L, object, SlotName(L, name));
    }
}

__declspec(dllexport) void hks_rawgetslot(lua_State* L, int index, const char* name, int slot) {
    hksi_hks_rawgetslot(L, index, name, slot);
}

__declspec(dllexport) __forceinline void hksi_hks_rawsetslot(lua_State* L, int index, const char* name, int slot) {
    auto* object = GetObject(L, index)->v.tstruct;
    if (slot >= 0) {
        const unsigned field = slot + 3u;
        hks_obj_rawsetslot_assignment(L, object, L->m_apistack.top - 1, field, name, hks::SlotPosition(field));
    } else {
        hks_obj_rawsetslot_outofline(L, object, SlotName(L, name));
    }
    hksi_lua_pop(L, 1);
}

__declspec(dllexport) void hks_rawsetslot(lua_State* L, int index, const char* name, int slot) {
    hksi_hks_rawsetslot(L, index, name, slot);
}
