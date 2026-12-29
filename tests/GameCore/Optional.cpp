#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"

#include <cassert>
#include <cstring>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
using GameCore::Optional;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Payload {
    static inline int live = 0;
    static inline int moves = 0;
    static inline bool fail = false;
    int value = -1;

    Payload() { ++live; }
    Payload(const Payload& rhs) : value(rhs.value) { ++live; }
    Payload& operator=(Payload&& rhs) {
        ++moves;
        if (fail) throw std::runtime_error("move");
        value = std::exchange(rhs.value, -2);
        return *this;
    }
    ~Payload() { --live; }
};

void optional_values() {
    static_assert(sizeof(Optional<bool>) == 2);
    static_assert(sizeof(Optional<int>) == 8);
    static_assert(sizeof(Optional<std::pair<int, int*>>) == 24);
    Optional<int> number;
    check(!number && !number.IsValid(), "invalid by default");
    number.Get() = 38;
    const auto invalid = number;
    check(!invalid && invalid.Get() == 38, "copy both fields even when invalid");
    number.Assign(-7);
    check(number && number.Get() == -7, "assign int");
    auto copy = number;
    check(&(copy = invalid) == &copy && !copy && copy.Get() == 38, "copy assignment");
    check(&(copy = std::move(number)) == &copy && copy && copy.Get() == -7 &&
          !number && number.Get() == 0, "move then clear");
    auto& alias = copy;
    copy = std::move(alias);
    check(copy.IsValid() && copy.Get() == -7, "self move");
    Optional<bool> flag(false);
    check(flag && !flag.Get(), "false is valid");
    Optional<float> decimal(1.25f);
    check(decimal.IsValid() && decimal.Get() == 1.25f, "float copy");
    Optional<std::pair<int, int*>> pair(nullptr);
    check(!pair.IsValid() && pair.Get() == std::pair<int, int*>{}, "default pair payload");

    Optional<std::string> text;
    text = std::string(80, 'x');
    text.Clear();
    check(!text && text.Get().empty(), "release string on clear");
    {
        Payload data;
        data.value = 22;
        Optional<Payload> source(data);
        Optional<Payload> moved(std::move(source));
        check(moved.Get().value == 22 && !source && source.Get().value == -1 &&
              Payload::moves == 2 && Payload::live == 3, "move assigns then resets live payload");
        Payload::fail = true;
        bool threw = false;
        try { Optional<Payload> failure(std::move(moved)); }
        catch (const std::runtime_error&) { threw = true; }
        check(threw && moved.IsValid() && Payload::live == 3, "unwind destination only");
        threw = false;
        try { moved.Clear(); }
        catch (const std::runtime_error&) { threw = true; }
        check(threw && !moved && Payload::live == 3, "invalidate before reset and clean temporary");
    }
    check(Payload::live == 0, "destroy invalid payload");
}

void optional_strings() {
    using String::Basic;
    static_assert(sizeof(Basic) == 8 && sizeof(Optional<Basic>) == 16);
    static_assert(sizeof(String::Details::BasicStringHeader) == 8);
    Optional<Basic> field;
    const auto& view = field;
    auto* empty = Basic().c_str();
    assert(!view.IsValid() && view.Get().c_str() == empty);
    assert(String::BasicU8().c_str() == empty);
    Basic source("UNIT_SETTLER");
    assert(&(field = source) == &field && view && view.Get() == source);
    assert(view.Get().c_str() != source.c_str());
    auto* stored = view.Get().c_str();
    source = "UNIT";
    assert(view.Get().GetLength() == 12);
    field.Assign(source);
    assert(view.Get().c_str() == stored && view.Get() == "UNIT");
    assert(field.Get().Assign(nullptr));
    assert(view && view.Get().GetLength() == 0 && view.Get().c_str() == stored);
    field.Clear();
    assert(!field && view.Get().c_str() == empty);
    field = source;
    auto moved = std::move(field);
    assert(!field && field.Get().c_str() == empty && moved.Get() == "UNIT");
    moved = nullptr;
    assert(!moved && moved.Get().c_str() == empty);

    Basic bytes("a\0b", 3);
    assert(source.Assign(bytes) && source.GetLength() == 3 && source.c_str()[2] == 'b');
    Basic target("old");
    target = std::move(bytes);
    assert(bytes == "old" && target.GetLength() == 3);
    Basic taken(std::move(bytes));
    assert(taken == "old" && bytes.c_str() == empty);
    taken.Empty();
    assert(taken.Hash() == 0x811c9dc5u && Basic("a").Hash() == 0xe40c292cu);

    assert(String::BasicU8("\xff").Hash() == 0xf9f3a14eu);
    Basic copied(source);
    assert(copied.c_str() != source.c_str() && copied.GetLength() == 3);
    assert(copied.Assign(std::move(target)) && copied.GetLength() == 3);
}

void fixed_buffers() {
    String::Buffer<256, String::ASCII> native("abc");
    assert(native.GetLength() == 3);
    assert(native.Compare("abc") == 0 && native.Compare("abd") < 0);
    assert(native.Compare("ab") > 0 && native.Compare(nullptr) == 1);
    const String::Base<String::UTF8> unnamed;
    assert(unnamed.c_str() == String::Base<String::UTF8>::EmptyString);
    assert(*unnamed.c_str() == '\0');
    String::Base<String::UTF8> veteranName("Ada");
    assert(unnamed.IsEmpty() && !veteranName.IsEmpty());
    assert(veteranName.Compare("") > 0 && veteranName.Compare("Ada") == 0);
    Types::ptr64<const char> ptr;
    assert(!ptr);
    ptr = native.c_str();
    assert(*ptr == 'a' && ptr.operator->() == native.c_str());
    String::Buffer<5, String::ASCII> buffer;
    assert(buffer.GetLength() == 0 && buffer.GetBufferSize() == 5);
    assert(!buffer.Assign("12345") && buffer.GetLength() == 4);
    assert(std::strcmp(buffer, "1234") == 0);
    auto copy = buffer;
    assert(copy.c_str() != buffer.c_str() && copy.Assign("abcd"));
    buffer = copy;
    copy = "a";
    assert(std::strcmp(buffer, "abcd") == 0);
    {
        auto writer = buffer.GetBufferWriter();
        char* text = writer;
        assert(text == writer.GetBuffer());
        std::strcpy(text, "xy");
        assert(buffer.GetLength() == 4);
    }
    assert(buffer.GetLength() == 2 && std::strcmp(buffer, "xy") == 0);
    std::strcpy(buffer.GetBufferWriter(), "");
    assert(buffer.GetLength() == 0);
    assert(copy.Assign(nullptr) && copy.GetLength() == 0);
}

} // namespace

int main() {
    optional_values();
    optional_strings();
    fixed_buffers();
}
