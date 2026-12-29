#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include <EASTL/fixed_vector.h>
#include <cstring>

namespace Data {

namespace {
// A stream with names sets the top bit of the first word and the low bit. The
// member count follows. Other streams start with the count.
constexpr unsigned int HasOptions = 0x80000000;
constexpr unsigned int HasNames = 1;
} // namespace

// Linux Civ6 VA 0x3971330
void TypedVariantKeyedContainer::Unserialize(Serialization::IStream& stream, TypedVariantManager* value) {
    Clear(nullptr);
    if (value) SetManager(value);
    unsigned int header;
    stream >> header;
    unsigned int count;
    bool named = false;
    if (header & HasOptions) {
        named = (header & HasNames) != 0;
        stream >> count;
    } else {
        count = header;
    }
    eastl::fixed_vector<char, 512, true> name;
    for (unsigned int index = 0; index < count; ++index) {
        unsigned int key;
        stream >> key;
        if (named) {
            unsigned short length;
            stream >> length;
            if (length) {
                if (name.size() <= length) name.resize(length + 1);
                stream.Read(Serialization::IStream::ReadRequest(length, 16), name.data(), length);
                name.data()[length] = 0;
                TypedVariantManager* owner = GetManager();
                owner->RegisterKey(name.data());
            }
        }
        TypedVariant* variant = SetVariant(key, false);
        variant->Unserialize(stream, GetManager());
    }
}

// Linux Civ6 VA 0x3971510
void TypedVariantKeyedContainer::SerializeHeader(Serialization::OStream& stream,
                                                 VariantSerializationOptions options) const {
    unsigned int header = 0;
    if ((static_cast<unsigned int>(options) & HasNames) && GetManager()) header = HasNames;
    const unsigned int count = GetSize();
    if (count && header) {
        header |= HasOptions;
        stream << header;
    }
    stream << count;
}

// Linux Civ6 VA 0x3971580
void TypedVariantKeyedContainer::SerializeMember(Serialization::OStream& stream, unsigned int key,
                                                 const TypedVariant& value, VariantSerializationOptions options) const {
    stream << key;
    if ((static_cast<unsigned int>(options) & HasNames) && GetManager()) {
        const char* name = nullptr;
        GetManager()->FindKey(key, nullptr, &name);
        if (name) {
            const unsigned short length = static_cast<unsigned short>(std::strlen(name));
            stream << length;
            if (length) stream.Write(name, length);
        } else {
            const unsigned short length = 0;
            stream << length;
        }
    }
    value.Serialize(stream, options);
}

} // namespace Data
