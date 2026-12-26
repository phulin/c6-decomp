"""Adapt the pinned EASTL headers to the vector helpers emitted in XP2."""


def _replace(header, replacements):
    original = text = header.read_text()
    for before, after in replacements:
        if text.count(after) == 1:
            continue
        if text.count(before) != 1:
            raise ValueError(f"Unexpected EASTL {header.name} fragment: {before!r}")
        text = text.replace(before, after)
    if text != original:
        header.write_text(text)


def _allocation(root):
    # allocate_memory (0x1fcf210) and deallocate_memory (0x1fd11e0) both
    # dispatch to the aligned overload above eight bytes. The open-source
    # DLL allocator already saves the original pointer for both paths.
    _replace(root / "internal/config.h", [
        ("#define EASTL_ALLOCATOR_MIN_ALIGNMENT (EA_PLATFORM_PTR_SIZE * 2)",
         "#define EASTL_ALLOCATOR_MIN_ALIGNMENT EA_PLATFORM_PTR_SIZE"),
    ])
    _replace(root / "allocator.h", [
        ("void  deallocate(void* p, size_t n);", """void  deallocate(void* p, size_t n);
        void  deallocate(void* p, size_t n, size_t, size_t) { deallocate(p, n); }"""),
        ("void  deallocate(void*, size_t)                 { }", """void  deallocate(void*, size_t)                 { }
        void  deallocate(void*, size_t, size_t, size_t) { }"""),
        ("void* allocate_memory(Allocator& a, size_t n, size_t alignment, size_t alignmentOffset);",
         """void* allocate_memory(Allocator& a, size_t n, size_t alignment, size_t alignmentOffset);

    template <typename Allocator>
    inline void deallocate_memory(Allocator& a, void* p, size_t n, size_t alignment, size_t offset)
    {
        if (alignment <= EASTL_ALLOCATOR_MIN_ALIGNMENT)
            a.deallocate(p, n);
        else
            a.deallocate(p, n, alignment, offset);
    }"""),
    ])
    # Both fixed-vector paths (0x2a82360, 0x2a82370) exclude the local
    # buffer and call the two-argument overflow allocator.
    _replace(root / "internal/fixed_pool.h", [
        (signature, "void deallocate(void* p, size_t n, size_t, size_t) { deallocate(p, n); }\n\t\t" + signature)
        for signature in ("void deallocate(void* p, size_t n)", "void deallocate(void* /*p*/, size_t /*n*/)")
    ])
    # Fixed lists free nodes through the same helper (0x2cd14c0), so their
    # allocator needs the aligned overload too (0x2cd14e0).
    header = root / "internal/fixed_pool.h"
    text = header.read_text()
    start = text.index("class fixed_node_allocator")
    end = text.index("class fixed_hashtable_allocator")
    nodes = text[start:end]
    old = "void deallocate(void* p, size_t)\n"
    aligned = "void deallocate(void* p, size_t n, size_t, size_t) { deallocate(p, n); }\n\n\t\t"
    if nodes.count(old) != 2:
        raise ValueError("Unexpected EASTL fixed node allocator")
    if aligned not in nodes:
        header.write_text(text[:start] + nodes.replace(old, aligned + old) + text[end:])
    _replace(root / "vector.h", [
        (f"EASTLFree(mAllocator, {args});",
         f"deallocate_memory(mAllocator, {args}, EASTL_ALIGN_OF(T), 0);")
        for args in ("mpBegin, (mpCapacity - mpBegin) * sizeof(T)", "p, n * sizeof(T)")
    ])


# 0x29fb410 -> 0x29fb4f0 -> 0x29fb500 -> 0x29fb510. XP2 uses memmove
# for scalar pointers (int at 0x2045590), but moves even trivially
# copyable class elements individually. 0x264e570 calls move assignment.
_MOVE_DISPATCH = """template<bool CanMemmove, class Category>
    struct @operation@_impl
    {
        template<class Input, class Output>
        static Output do_move(Input first, Input last, Output dest)
        {
            @loop@
            return dest;
        }
    };

    template<>
    struct @operation@_impl<true, std::random_access_iterator_tag>
    {
        template<class T>
        static T* do_move(const T* first, const T* last, T* dest)
        {
            @transfer@
        }
    };

    template<class Input, class Output>
    inline Output @operation@_chooser(Input first, Input last, Output dest)
    {
        using T = typename iterator_traits<Input>::value_type;
        using U = typename iterator_traits<Output>::value_type;
        using Category = typename std::iterator_traits<Input>::iterator_category;
        constexpr bool canMemmove = is_pointer<Input>::value && is_pointer<Output>::value &&
                                    is_same<T, U>::value && is_scalar<T>::value;
        return @operation@_impl<canMemmove, Category>::do_move(first, last, dest);
    }

    template<bool InputWrapped, bool OutputWrapped>
    struct @operation@_generic_iterator
    {
        template<class Input, class Output>
        static Output do_move(Input first, Input last, Output dest)
        {
            if constexpr (InputWrapped || OutputWrapped)
                return Output(eastl::@operation@_chooser(eastl::unwrap_generic_iterator(first),
                    eastl::unwrap_generic_iterator(last), eastl::unwrap_generic_iterator(dest)));
            else
                return eastl::@operation@_chooser(first, last, dest);
        }
    };

    """


# The forward chain at 0x2870d90 mirrors the backward dispatch.
def _move_dispatch(backward):
    if backward:
        operation = "move_backward"
        loop = """while (first != last)
                *--dest = EASTL_MOVE_INLINE(*--last);"""
        transfer = """dest -= last - first;
            memmove(dest, first, (last - first) * sizeof(T));
            return dest;"""
    else:
        operation = "move"
        loop = """for (; first != last; ++dest, ++first)
                *dest = EASTL_MOVE_INLINE(*first);"""
        transfer = """if (first == last) return dest;
            memmove(dest, first, (last - first) * sizeof(T));
            return dest + (last - first);"""
    return (_MOVE_DISPATCH.replace("@operation@", operation)
            .replace("@loop@", loop).replace("@transfer@", transfer))


# 0x29fb460 wraps all three pointers. Even the int specialization
# (0x203f650) uses the element loop. 0x26ad239 invokes String(String&&).
_MOVE_START = """template<bool Trivial, class Category>
        struct uninitialized_move_impl
        {
            template<class Input, class Output>
            static Output do_move_start(Input first, Input last, Output dest)
            {
                using T = typename iterator_traits<Output>::value_type;
                for (; first != last; ++first, ++dest)
                    ::new((void*)&*dest) T(EASTL_MOVE_INLINE(*first));
                return dest;
            }
        };

        template<class Input, class Output>
        inline Output uninitialized_move_start(Input first, Input last, Output dest)
        {
            using Category = typename std::iterator_traits<typename Input::iterator_type>::iterator_category;
            constexpr bool trivial = is_pointer<Input>::value && is_pointer<Output>::value &&
                                     is_scalar<typename iterator_traits<Input>::value_type>::value;
            return uninitialized_move_impl<trivial, Category>::do_move_start(first, last, dest);
        }

        template<class First, class Last, class Result>
        inline Result uninitialized_move_ptr(First first, Last last, Result dest)
        {
            const generic_iterator<Result, void> i(eastl::uninitialized_move_start(
                generic_iterator<First, void>(first), generic_iterator<Last, void>(last),
                generic_iterator<Result, void>(dest)));
            return i.base();
        }
"""


def _moves(root):
    _replace(root / "internal/copy_help.h", [
        ("#include <EASTL/iterator.h>",
         "#include <EASTL/iterator.h>\n#include <EASTL/internal/generic_iterator.h>\n#include <iterator>"),
        ("/// move\n", _move_dispatch(False) + "/// move\n"),
        ("return eastl::move_and_copy_unwrapper<true>(eastl::unwrap_iterator(first), "
         "eastl::unwrap_iterator(last), result);",
         """return move_generic_iterator<is_generic_iterator<InputIterator>::value,
            is_generic_iterator<OutputIterator>::value>::do_move(first, last, result);"""),
    ])
    _replace(root / "algorithm.h", [
        ("#include <EASTL/internal/generic_iterator.h>", "#include <EASTL/internal/generic_iterator.h>\n#include <iterator>"),
        ("/// move_backward\n", _move_dispatch(True) + "/// move_backward\n"),
        ("return eastl::move_and_copy_backward_unwrapper<true>(eastl::unwrap_iterator(first), "
         "eastl::unwrap_iterator(last), resultEnd);",
         """return move_backward_generic_iterator<is_generic_iterator<BidirectionalIterator1>::value,
            is_generic_iterator<BidirectionalIterator2>::value>::do_move(first, last, resultEnd);"""),
    ])
    # Retain the upstream exception-enabled implementation with its rollback.
    implementation = ("namespace Internal\n\t\t{\n\t\t\ttemplate <typename InputIterator, typename ForwardIterator>"
                      "\n\t\t\tinline ForwardIterator uninitialized_move_impl")
    _replace(root / "memory.h", [
        ("#if EASTL_MOVE_SEMANTICS_ENABLED\n\t\t" + implementation,
         "#if EASTL_MOVE_SEMANTICS_ENABLED && !EASTL_EXCEPTIONS_ENABLED\n\t\t" + _MOVE_START +
         "\t#elif EASTL_MOVE_SEMANTICS_ENABLED\n\t\t" + implementation),
    ])


def _insertion(header):
    # The nonlocal destructor (0x2036d00) calls DoDestroyValues. The
    # forward loop at 0x2168410 disappears for trivial local elements.
    _replace(header, [
        ("void DoClearCapacity();", """void DoClearCapacity();

        void DoDestroyValues(iterator first, iterator last)
        {
            for (; first < last; ++first)
                first->~value_type();
        }"""),
        ("// Call destructor for the values. Parent class will free the memory.\n\t\teastl::destruct(mpBegin, mpEnd);",
         "// Call destructor for the values. Parent class will free the memory.\n\t\tDoDestroyValues(mpBegin, mpEnd);"),
    ])
    # Both typed overloads (0x2045450, 0x26acf40) move the prefix before
    # constructing the inserted value, then move the suffix and destroy
    # the old range. The same order occurs with nontrivial moves in
    # CultureBombRecord (0x2be5430). As in XP2 the argument must survive
    # moving the prefix. Keep the variadic and exception paths separate.
    original = text = header.read_text()
    for signature, value in (("value_type&& value", "EASTL_MOVE_INLINE(value)"), ("const value_type& value", "value")):
        start = text.index(f"void vector<T, Allocator>::DoInsertValue(iterator position, {signature})")
        end = text.index("DoFree(mpBegin,", start)
        body = text[start:end]
        if "DoDestroyValues(mpBegin, mpEnd);" in body:
            continue
        body = body.replace("eastl::move(*(mpEnd - 1))", "EASTL_MOVE_INLINE(*(mpEnd - 1))")
        body = body.replace("eastl::move(*pValue)", "EASTL_MOVE_INLINE(*pValue)")
        branch = body.index("#else", body.index("#if EASTL_EXCEPTIONS_ENABLED"))
        if body[branch:].count("uninitialized_move_ptr_if_noexcept(") != 2:
            raise ValueError("Unexpected EASTL vector insertion growth")
        indent = body[body.rindex("\n", 0, branch) + 1:branch]
        body = body[:branch] + f"""#else
{indent}    pointer pNewEnd = eastl::uninitialized_move_ptr(mpBegin, destPosition, pNewData);
{indent}    ::new((void*)pNewEnd) value_type({value});
{indent}    pNewEnd = eastl::uninitialized_move_ptr(destPosition, mpEnd, ++pNewEnd);
{indent}#endif

{indent}DoDestroyValues(mpBegin, mpEnd);
{indent}"""
        text = text[:start] + body + text[end:]
    if text != original:
        header.write_text(text)


def _fixed_push_back(root):
    # XP2 calls vector::push_back directly for fixed vectors with overflow
    # (0x2a75543, 0x28e5d70). Keep the non-growing case from instantiating
    # DoInsertValue, which would require even non-growing T to be assignable.
    header = root / "fixed_vector.h"
    text = header.read_text()
    if "using base_type::push_back;" not in text:
        start = text.index("void      push_back(const value_type& value);")
        end = text.index("// OverflowAllocator", start)
        text = text[:start] + "using base_type::push_back;\n\t\treference push_back();\n\n\t\t" + text[end:]
        start = text.index("void      DoPushBack(true_type, const value_type& value);")
        end = text.index("reference DoPushBack(false_type);", start)
        text = text[:start] + text[end:]
        template = "template <typename T, size_t nodeCount, bool bEnableOverflow, typename OverflowAllocator>"
        for signature, following in (("::push_back(const value_type& value)", "::push_back()"),
                                     ("::push_back(value_type&& value)", "::get_overflow_allocator() const")):
            start = text.rindex(template, 0, text.index(signature))
            if "&&" in signature:
                start = text.rindex("#if EASTL_MOVE_SEMANTICS_ENABLED", 0, start)
            end = text.rindex(template, 0, text.index(following, start))
            text = text[:start] + text[end:]
        header.write_text(text)
    _replace(header, [
        ("/// fixed_vector\n", """template<size_t Size, size_t Count, size_t Alignment, size_t Offset, class Allocator>
    struct vector_can_grow<fixed_vector_allocator<Size, Count, Alignment, Offset, false, Allocator>> : false_type {};

    /// fixed_vector
"""),
    ])
    _replace(root / "vector.h", [
        ("template <typename T, typename Allocator>\n\tinline void vector<T, Allocator>::push_back(const value_type& value)",
         """template<class Allocator>
    struct vector_can_grow : true_type {};

    template <typename T, typename Allocator>
    inline void vector<T, Allocator>::push_back(const value_type& value)"""),
        ("else\n\t\t\tDoInsertValue(mpEnd, value);",
         """else if constexpr (vector_can_grow<Allocator>::value)
            DoInsertValue(mpEnd, value);
        else
            EASTL_FAIL_MSG("fixed_vector capacity exceeded");"""),
        ("::new((void*)mpEnd++) value_type(eastl::move(value));\n\t\t\telse\n\t\t\t\tDoInsertValue(mpEnd, eastl::move(value));",
         """::new((void*)mpEnd++) value_type(EASTL_MOVE_INLINE(value));
            else if constexpr (vector_can_grow<Allocator>::value)
                DoInsertValue(mpEnd, EASTL_MOVE_INLINE(value));
            else
                EASTL_FAIL_MSG("fixed_vector capacity exceeded");"""),
    ])


def _copy_and_fill(header):
    # Both the vector of rows (0x2870570) and the individual trackers
    # (0x2870760, 0x2870d30) use the class-element implementations.
    # XP2's int pointer wrappers select true (0x203e4c0, 0x203f2f0).
    original = text = header.read_text()
    for operation in ("uninitialized_copy", "uninitialized_fill_n"):
        helper = operation + "_impl"
        if "Internal::" + helper in text:
            first = text.index(helper + "(")
            start = text.rindex("\tnamespace Internal\n\t{\n", 0, first)
            end = text.index("\n\t}", first)
            block = text[start + len("\tnamespace Internal\n\t{\n"):end]
            if block.count(helper + "(") != 2:
                raise ValueError(f"Unexpected EASTL {helper} overloads")
            block = "\n".join(line.removeprefix("\t") for line in block.split("\n"))
            text = text[:start] + block + text[end + 3:]
            text = text.replace("Internal::" + helper, "eastl::" + helper)
        start = text.index(" " + operation + "_ptr(")
        end = text.index("\n\t}", start)
        body = text[start:end].replace("is_trivially_copy_assignable<value_type>", "is_scalar<value_type>")
        if body.count("is_scalar<value_type>") != 1:
            raise ValueError(f"Unexpected EASTL {operation} pointer dispatch")
        text = text[:start] + body + text[end:]
    if text != original:
        header.write_text(text)


def _counted_insertion(header):
    # 0x28702d0 copies a value-initialized temporary into each slot.
    # Keep the upstream default construction for move-only elements.
    # Range erase (0x28708b0) destroys the tail beginning at move's result.
    _replace(header, [
        ("eastl::uninitialized_default_fill_n(mpBegin, n);",
         """if constexpr (eastl::is_copy_constructible<value_type>::value)
            eastl::uninitialized_fill_n_ptr(mpBegin, n, value_type());
        else
            eastl::uninitialized_default_fill_n(mpBegin, n);"""),
        ("eastl::destruct(position, mpEnd);", "DoDestroyValues(position, mpEnd);"),
    ])
    original = text = header.read_text()
    for signature in ("DoInsertValues(const_iterator position, size_type n, const value_type& value)",
                      "DoInsert(const_iterator position, Integer n, Integer value, true_type)"):
        mutable = signature.replace("const_iterator", "iterator")
        if text.count(signature) == 2 and mutable not in text:
            text = text.replace(signature, mutable)
        elif text.count(mutable) != 2 or signature in text:
            raise ValueError(f"Unexpected EASTL {signature}")
    # 0x2870900 retains the original end for overlapping moves. Each
    # constructed range advances mpEnd before the next operation.
    start = text.index("void vector<T, Allocator>::DoInsertValues(iterator position,")
    end = text.index("\n\t}", start)
    body = text[start:end]
    if "iterator const oldEnd = mpEnd;" not in body:
        a = body.index("if(n < nExtra)")
        b = body.index("mpEnd += n;", a) + len("mpEnd += n;")
        if body[a:b].count("eastl::uninitialized_move_ptr(") != 2:
            raise ValueError("Unexpected EASTL counted insertion")
        body = body[:a] + """iterator const oldEnd = mpEnd;
                if (n < nExtra)
                {
                    eastl::uninitialized_move_ptr(oldEnd - n, oldEnd, oldEnd);
                    mpEnd += n;
                    eastl::move_backward(destPosition, oldEnd - n, oldEnd);
                    eastl::fill(destPosition, destPosition + n, temp);
                }
                else
                {
                    eastl::uninitialized_fill_n_ptr(oldEnd, n - nExtra, temp);
                    mpEnd += n - nExtra;
                    eastl::uninitialized_move_ptr(destPosition, oldEnd, mpEnd);
                    mpEnd += nExtra;
                    eastl::fill(destPosition, oldEnd, temp);
                }""" + body[b:]
        branch = body.index("#else", body.index("#if EASTL_EXCEPTIONS_ENABLED"))
        if body[branch:].count("uninitialized_move_ptr_if_noexcept(") != 2:
            raise ValueError("Unexpected EASTL counted growth")
        body = body[:branch] + body[branch:].replace("uninitialized_move_ptr_if_noexcept(", "uninitialized_move_ptr(")
        body = body.replace("eastl::destruct(mpBegin, mpEnd);", "DoDestroyValues(mpBegin, mpEnd);")
        text = text[:start] + body + text[end:]
    if text != original:
        header.write_text(text)


def _reserve(header):
    # 0x2177560 calls DoReallocMove (0x2177fb0) before releasing the old
    # allocation. The end pointer is rebuilt from the original element count.
    grow = "void DoGrow(size_type n);"
    _replace(header, [
        (grow, grow + """

        template <typename ForwardIterator>
        pointer DoReallocMove(size_type n, ForwardIterator first, ForwardIterator last)
        {
            pointer data = DoAllocate(n);
            eastl::uninitialized_move_ptr(first, last, data);
            return data;
        }"""),
        ("DoGrow(n);", """{
            pointer const data = DoReallocMove(n, mpBegin, mpEnd);
            DoDestroyValues(mpBegin, mpEnd);
            DoFree(mpBegin, (size_type)(mpCapacity - mpBegin));

            // XP2 reads both addresses after release. Use the flat x86-64
            // address representation to compute the byte offset.
            const uintptr_t bytes = reinterpret_cast<uintptr_t>(mpEnd) - reinterpret_cast<uintptr_t>(mpBegin);
            mpBegin = data;
            mpEnd = reinterpret_cast<pointer>(reinterpret_cast<unsigned char*>(data) + bytes);
            mpCapacity = data + n;
        }"""),
    ])


def xp2_vector_helpers(include):
    root = include / "EASTL"
    # XP2 EASTL algorithms use libc++ iterator categories, e.g.
    # distance_impl at 0x2177660 and the move dispatch above.
    _replace(root / "internal/config.h", [
        ("#define EASTL_STD_ITERATOR_CATEGORY_ENABLED 0",
         "#define EASTL_STD_ITERATOR_CATEGORY_ENABLED 1"),
    ])
    # This version guards its own contiguous category with the standard
    # tags even though copy_help.h always refers to the EASTL extension.
    anchor = "// struct iterator\n"
    _replace(root / "iterator.h", [
        (anchor, """#if EASTL_STD_ITERATOR_CATEGORY_ENABLED
        struct contiguous_iterator_tag : public std::random_access_iterator_tag {};
    #endif

    """ + anchor),
    ])
    _allocation(root)
    _moves(root)
    _insertion(root / "vector.h")
    _fixed_push_back(root)
    _copy_and_fill(root / "memory.h")
    _counted_insertion(root / "vector.h")
    _reserve(root / "vector.h")
