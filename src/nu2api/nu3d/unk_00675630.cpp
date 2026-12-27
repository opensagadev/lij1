// nu2api/nu3d/unk_00675630.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/nu3d/shader_alloc_unk.h"
#include <memory>
#include <string>
#include <vector>
#include <xmemory>

extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct ShaderIterDeref {
    struct View {
        char pad0[8];
        void **end;
    } *container;

    void **ptr;
    void **Deref();
};

struct Unk_00675160_s {
    Unk_00675160_s *Get();
};

// SYNTHETIC: LEGOINDY 0x006750e0 std::_Vector_const_iterator::operator<

// SYNTHETIC: LEGOINDY 0x00675120 std::vector::capacity

// SYNTHETIC: LEGOINDY 0x00675140 std::vector::size

// FUNCTION: LEGOINDY 0x00675160
Unk_00675160_s *Unk_00675160_s::Get() {
    return this;
}

// FUNCTION: LEGOINDY 0x00675170
void **ShaderIterDeref::Deref() {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    return ptr;
}

struct ShaderIterDiff {
    void *container;
    void **ptr;
    i32 Diff(const ShaderIterDiff &other) const;
};

struct Unk_006751a0_s {
    u8 unk_00[0x14];
    i32 value; // 0x14
    i32 Get();
};

// FUNCTION: LEGOINDY 0x006751a0
i32 Unk_006751a0_s::Get() {
    return value;
}

// std::string's buffer pointer, two out-of-line copies (StdString below).
struct Unk_006751b0_s {
    u32 proxy;

    union {
        char buf[16];
        char *ptr;
    } u;

    u32 size;
    u32 cap; // 0x18
    char *Myptr();
};

// FUNCTION: LEGOINDY 0x006751b0
char *Unk_006751b0_s::Myptr() {
    return cap >= 16 ? u.ptr : u.buf;
}

struct Unk_006751c0_s {
    Unk_006751c0_s *Get(i32 a);
};

// FUNCTION: LEGOINDY 0x006751c0
Unk_006751c0_s *Unk_006751c0_s::Get(i32 a) {
    return this;
}

// std::allocator::deallocate, out of line.
struct Unk_006751d0_s {
    void Deallocate(void *p, u32 n);
};

// FUNCTION: LEGOINDY 0x006751d0
void Unk_006751d0_s::Deallocate(void *p, u32 n) {
    operator delete(p);
}

struct Unk_006751e0_s {
    Unk_006751e0_s *Get(i32 a);
};

// FUNCTION: LEGOINDY 0x006751e0
Unk_006751e0_s *Unk_006751e0_s::Get(i32 a) {
    return this;
}

struct Unk_006751f0_s {
    void Deallocate(void *p, u32 n);
};

// FUNCTION: LEGOINDY 0x006751f0
void Unk_006751f0_s::Deallocate(void *p, u32 n) {
    operator delete(p);
}

// FUNCTION: LEGOINDY 0x00675240
i32 Unk_00675240(void) {
    return 0x3fffffff;
}

// FUNCTION: LEGOINDY 0x00675250
i32 ShaderIterDiff::Diff(const ShaderIterDiff &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr - other.ptr;
}

struct ShaderIterEq {
    void *container;
    void **ptr;
    bool Equal(const ShaderIterEq &other) const;
};

// FUNCTION: LEGOINDY 0x00675280
bool ShaderIterEq::Equal(const ShaderIterEq &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr == other.ptr;
}

struct Unk_006752b0_s {
    Unk_006752b0_s *Get(i32 a);
};

// FUNCTION: LEGOINDY 0x006752b0
Unk_006752b0_s *Unk_006752b0_s::Get(i32 a) {
    return this;
}

struct ShaderIterAdd {
    struct View {
        char pad0[4];
        void **begin;
        void **end;
    } *container;

    void **ptr;
    ShaderIterAdd &Add(i32 n);
};

struct Unk_006752c0_s {
    Unk_006752c0_s *Get();
};

// FUNCTION: LEGOINDY 0x006752c0
Unk_006752c0_s *Unk_006752c0_s::Get() {
    return this;
}

// FUNCTION: LEGOINDY 0x006752d0
i32 Unk_006752d0(void) {
    return -1;
}

// FUNCTION: LEGOINDY 0x006752e0
ShaderIterAdd &ShaderIterAdd::Add(i32 n) {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    void **p = ptr + n;
    if (p > container->end || p < container->begin) {
        _invalid_parameter_noinfo();
    }
    ptr += n;
    return *this;
}
struct ShaderParserInclude;

// The copy constructor VC8 generates for std::bad_alloc, which _Allocate
// throws. A friend declaration only names it for the annotation: it has no
// source line of its own.
struct Unk_00675440_Name {
    friend std::bad_alloc::bad_alloc(const std::bad_alloc &);
};

template <class T> void SafeDeleteArray(T *&p) {
    if (p != NULL) {
        delete[] p;
        p = NULL;
    }
}

// SYNTHETIC: LEGOINDY 0x00675360 SafeDeleteArray<char const>
template void SafeDeleteArray<char const>(char const *&);

// SYNTHETIC: LEGOINDY 0x00675380 std::_Allocate<struct ShaderParserInclude *>

// SYNTHETIC: LEGOINDY 0x006753e0 std::_Allocate<char>

// SYNTHETIC: LEGOINDY 0x00675460 std::_Ptr_cat<char *, char *>
template std::_Scalar_ptr_iterator_tag std::_Ptr_cat<char *, char *>(char *&, char *&);

// SYNTHETIC: LEGOINDY 0x00675440 std::bad_alloc::bad_alloc(class std::bad_alloc const &)

// SYNTHETIC: LEGOINDY 0x00675470 std::_Traits_helper::copy_s<struct std::char_traits<char>>(char *, unsigned int, char const *, unsigned int)

// SYNTHETIC: LEGOINDY 0x00675320 std::basic_string::_Inside

// FUNCTION: LEGOINDY 0x006754a0
i32 Unk_006754a0(i32 a) {
    return a;
}

// SYNTHETIC: LEGOINDY 0x006754b0 std::_Ptr_cat<struct ShaderParserInclude **, struct ShaderParserInclude **>

// SYNTHETIC: LEGOINDY 0x00675500 std::_Traits_helper::move_s<struct std::char_traits<char>>(char *, unsigned int, char const *, unsigned int)

// SYNTHETIC: LEGOINDY 0x006754c0 std::_Copy_opt

// FUNCTION: LEGOINDY 0x00675530
void Unk_00675530(void) {
}

typedef struct Unk_00675570_s {
    i32 value; // 0x0
} Unk_00675570_t;

// FUNCTION: LEGOINDY 0x00675540
void Unk_00675540(u32 *first, u32 *last, const u32 *value) {
    while (first != last) {
        *first = *value;
        ++first;
    }
}

// SYNTHETIC: LEGOINDY 0x00675560 std::_Move_cat

// FUNCTION: LEGOINDY 0x00675570
i32 Unk_00675570(Unk_00675570_t *p) {
    return p->value;
}

// FUNCTION: LEGOINDY 0x00675580
int *Unk_00675580(int *first, int *last, int *dest_end) {
    int count = last - first;
    int *dest = dest_end - count;
    if (count > 0) {
        memmove_s(dest, count * 4, first, count * 4);
    }
    return dest;
}

// FUNCTION: LEGOINDY 0x006755b0
i32 Unk_006755b0(i32 a) {
    return a;
}

// SYNTHETIC: LEGOINDY 0x006755c0 std::_Fill_n<struct ShaderParserInclude **, unsigned int, struct ShaderParserInclude *>(struct ShaderParserInclude **, unsigned int, struct ShaderParserInclude *const &, struct std::_Range_checked_iterator_tag)

// SYNTHETIC: LEGOINDY 0x006755f0 std::_Uninit_copy

// FUNCTION: LEGOINDY 0x00675620
void ShaderParserNuError(void) {
}

// FUNCTION: LEGOINDY 0x00675630
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_00675630(f32 *v, f32 a, i32 i) {
    NuVec4Set(v, a, a, a, a);
}

i32 ShaderConditionPrecedence(const char *token);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOINDY 0x00675890
extern "C" bool ShaderConditionHigherPrecedence(const char *left, const char *right) {
    return ShaderConditionPrecedence(left) > ShaderConditionPrecedence(right);
}

// MSVC8 std::string layout (SSO buffer of 16).
struct StdString {
    u32 proxy;

    union {
        char buf[16];
        char *ptr;
    } u;

    u32 size;
    u32 cap;

    ~StdString();
    StdString(const char *s);
    StdString(const StdString &s);
    StdString &assign(const char *s, u32 n);
    StdString &FUN_006776b0(const StdString &s, u32 off, u32 n);
    void FUN_00676630(u32 n, u32 keep);

    // Inlined xstring helpers of FUN_00676630.
    char *Myptr() {
        return cap >= 16 ? u.ptr : u.buf;
    }

    static void Assign(char &left, const char &right) {
        left = right;
    }

    void Eos(u32 n) {
        Assign(Myptr()[size = n], char());
    }

    StdString &assign(const char *s);
    char *FUN_00675110();

    void Tidy(bool built, u32 newsize = 0) {
        if (built && cap >= 16) {
            operator delete(u.ptr);
        }
        cap = 15;
        Eos(newsize);
    }
};

void operator delete(void *p);

struct ShaderIterIncB {
    struct View {
        char pad0[8];
        void **end;
    } *container;

    void **ptr;
    ShaderIterIncB &Inc();
};

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// FUNCTION: LEGOINDY 0x00675950
ShaderIterIncB &ShaderIterIncB::Inc() {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    ++ptr;
    return *this;
}

struct ShaderIterDerefB {
    struct View {
        char pad0[8];
        void **end;
    } *container;

    void **ptr;
    void **Deref();
};

// FUNCTION: LEGOINDY 0x00675900
void **ShaderIterDerefB::Deref() {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    return ptr;
}

struct Unk_00675930_s {
    Unk_00675930_s *Get(i32 a);
};

// FUNCTION: LEGOINDY 0x00675930
Unk_00675930_s *Unk_00675930_s::Get(i32 a) {
    return this;
}

struct Unk_00675940_s {
    Unk_00675940_s *Get(i32 a);
};

// FUNCTION: LEGOINDY 0x00675940
Unk_00675940_s *Unk_00675940_s::Get(i32 a) {
    return this;
}

struct ShaderIterDiffB {
    void *container;
    void **ptr;
    i32 Diff(const ShaderIterDiffB &other) const;
};

// SYNTHETIC: LEGOINDY 0x00675980 std::basic_string::_Eos

// FUNCTION: LEGOINDY 0x006759a0
i32 Unk_006759a0(void) {
    return 0x3fffffff;
}

// std::allocator<ShaderParserInclude *>::allocate; the two allocators' names
// are alike without their template arguments, hence the views.
struct ShaderParserIncludeAllocView {
    ShaderParserInclude **Allocate(u32 count);
};

// FUNCTION: LEGOINDY 0x006759b0
ShaderParserInclude **ShaderParserIncludeAllocView::Allocate(u32 count) {
    return std::_Allocate<ShaderParserInclude *>(count, (ShaderParserInclude **)0);
}

// FUNCTION: LEGOINDY 0x006759d0
i32 ShaderIterDiffB::Diff(const ShaderIterDiffB &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr - other.ptr;
}

struct ShaderIterNe {
    void *container;
    void **ptr;
    bool NotEqual(const ShaderIterNe &other) const;
};

// SYNTHETIC: LEGOINDY 0x00675a00 std::_Vector_const_iterator::_Vector_const_iterator

// FUNCTION: LEGOINDY 0x00675a40
bool ShaderIterNe::NotEqual(const ShaderIterNe &other) const {
    if (container == 0 || container != other.container) {
        _invalid_parameter_noinfo();
    }
    return ptr != other.ptr;
}

struct ShaderIterPostInc {
    struct View {
        char pad0[8];
        void **end;
    } *container;

    void **ptr;
    ShaderIterPostInc PostInc(int);
};

struct ShaderParseNode {
    u32 w0, w1, w2, w3, w4;
};

struct ShaderParsePool {
    char pad0[4];
    u32 cur;
};

struct ShaderParseStack {
    char pad0[0x114];
    ShaderParseNode *first;
    u32 *link;
    ShaderParsePool *pool;
    char pad1[0x134 - 0x120];
    ShaderParseNode *stack[1];
    char pad2[0x2c4 - 0x138];
    i32 depth;
    ShaderParseNode *stack2[1];
    char pad3[0x458 - 0x2cc];
    i32 depth2;
    void FlushText();
    void PushNode(u32 arg);
    void PushNode2(u32 arg);
};

// FUNCTION: LEGOINDY 0x00675a70
i32 Unk_00675a70(void) {
    return -2;
}

// SYNTHETIC: LEGOINDY 0x00675b10 std::_Traits_helper::move_s<struct std::char_traits<char>>(char *, unsigned int, char const *, unsigned int, struct std::_Secure_char_traits_tag)

// SYNTHETIC: LEGOINDY 0x00675ae0 std::_Traits_helper::copy_s<struct std::char_traits<char>>(char *, unsigned int, char const *, unsigned int, struct std::_Secure_char_traits_tag)

// FUNCTION: LEGOINDY 0x00675b40
void Unk_00675b40(void) {
}

typedef struct Unk_00675b50_s {
    i32 value; // 0x0
} Unk_00675b50_t;

// FUNCTION: LEGOINDY 0x00675b50
i32 Unk_00675b50(Unk_00675b50_t *p) {
    return p->value;
}

// FUNCTION: LEGOINDY 0x00675b60
int *Unk_00675b60(int *first, int *last, int *dest_end) {
    int count = last - first;
    int *dest = dest_end - count;
    if (count > 0) {
        memmove_s(dest, count * 4, first, count * 4);
    }
    return dest;
}

// FUNCTION: LEGOINDY 0x00675b90
void Unk_00675b90(u32 *first, u32 count, const u32 *value) {
    u32 n = count;
    u32 *ptr = first;
    for (; n > 0; --n, ++ptr) {
        *ptr = *value;
    }
}

// SYNTHETIC: LEGOINDY 0x00675bc0 stdext::unchecked_uninitialized_copy

// FUNCTION: LEGOINDY 0x00675e40
void ShaderParseStack::PushNode(u32 arg) {
    FlushText();
    link = (u32 *)((char *)stack[depth - 1] + 0xc);
    ShaderParsePool *p = pool;
    u32 a = (p->cur + 3) & ~3u;
    p->cur = a + 0x14;
    ShaderParseNode *n;
    if (a) {
        n = (ShaderParseNode *)a;
        n->w0 = 0;
        n->w1 = 0;
        n->w2 = 0;
        n->w3 = 0;
        n->w4 = arg;
    } else {
        n = 0;
    }
    if (link == 0) {
        first = n;
        link = (u32 *)((char *)n + 4);
    } else {
        *link = (u32)n;
        link = (u32 *)((char *)n + 4);
    }
    stack[depth] = n;
    depth += 1;
    link = (u32 *)((char *)n + 8);
}

// FUNCTION: LEGOINDY 0x00675d80
void ShaderParseStack::PushNode2(u32 arg) {
    FlushText();
    ShaderParsePool *p = pool;
    u32 a = (p->cur + 3) & ~3u;
    p->cur = a + 0x14;
    ShaderParseNode *n;
    if (a) {
        n = (ShaderParseNode *)a;
        n->w0 = 0;
        n->w1 = 0;
        n->w2 = 0;
        n->w3 = 0;
        n->w4 = arg;
    } else {
        n = 0;
    }
    if (link == 0) {
        first = n;
        link = (u32 *)((char *)n + 4);
    } else {
        *link = (u32)n;
        link = (u32 *)((char *)n + 4);
    }
    stack[depth] = n;
    depth += 1;
    stack2[depth2] = n;
    depth2 += 1;
    link = (u32 *)((char *)n + 8);
}
struct VirtualStackAllocator;

char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

struct ShaderParseStr {
    u32 w0, w1;
    char *a;
    char *b;
};

struct ShaderParseStrOwner {
    char pad0[0x114];
    ShaderParseStr *first;
    u32 *link;
    ShaderParsePool *pool;
    void FlushText();
    void PushStr(const char *s1, const char *s2);
};

// FUNCTION: LEGOINDY 0x00675c60
void ShaderParseStrOwner::PushStr(const char *s1, const char *s2) {
    FlushText();
    char *a = ShaderCloneArenaString(s1, (VirtualStackAllocator *)pool);
    char *b;
    if (s2) {
        b = ShaderCloneArenaString(s2, (VirtualStackAllocator *)pool);
    } else {
        b = 0;
    }
    ShaderParsePool *p = pool;
    u32 x = (p->cur + 3) & ~3u;
    p->cur = x + 0x10;
    ShaderParseStr *n;
    if (x) {
        n = (ShaderParseStr *)x;
        n->w0 = 1;
        n->w1 = 0;
        n->a = a;
        n->b = b;
    } else {
        n = 0;
    }
    if (link == 0) {
        first = n;
        link = (u32 *)((char *)n + 4);
    } else {
        *link = (u32)n;
        link = (u32 *)((char *)n + 4);
    }
}

struct ShaderParseBig {
    u32 w0, w1, w2, w3, w4;
    char *s1;
    u32 w6;
    char *s2;
    u32 w8, w9;
};

struct ShaderParseBigOwner {
    char pad0[0x114];
    ShaderParseBig *first;
    u32 *link;
    ShaderParsePool *pool;
    void FlushText();
    void PushBig(u32 a1, u32 a2, u32 a3, const char *s1, u32 a5, const char *s2, u32 a7, u32 a8);
};

// FUNCTION: LEGOINDY 0x00676060
void ShaderParseBigOwner::PushBig(u32 a1, u32 a2, u32 a3, const char *s1, u32 a5, const char *s2, u32 a7, u32 a8) {
    FlushText();
    char *a;
    a = ShaderCloneArenaString(s1, (VirtualStackAllocator *)pool);
    char *b;
    if (s2) {
        b = ShaderCloneArenaString(s2, (VirtualStackAllocator *)pool);
    } else {
        b = 0;
    }
    ShaderParsePool *p = pool;
    u32 x = (p->cur + 3) & ~3u;
    p->cur = x + 0x28;
    ShaderParseBig *n;
    if (x) {
        n = (ShaderParseBig *)x;
        n->w2 = a1;
        n->w3 = a2;
        n->w4 = a3;
        n->w6 = a5;
        n->s2 = b;
        n->w0 = 3;
        n->w1 = 0;
        n->s1 = a;
        n->w8 = a7;
        n->w9 = a8;
    } else {
        n = 0;
    }
    if (link == 0) {
        first = n;
        link = (u32 *)((char *)n + 4);
    } else {
        *link = (u32)n;
        link = (u32 *)((char *)n + 4);
    }
}

// FUNCTION: LEGOINDY 0x00676480
ShaderIterPostInc ShaderIterPostInc::PostInc(int) {
    ShaderIterPostInc tmp = *this;
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    ++ptr;
    return tmp;
}

template std::_Vector_iterator<ShaderParserInclude *, std::allocator<ShaderParserInclude *>>::_Vector_iterator(
    ShaderParserInclude **, const std::_Container_base *);

struct ShaderIterAdd2 {
    struct View {
        char pad0[4];
        void **begin;
        void **end;
    } *container;

    void **ptr;
    ShaderIterAdd2 &Add(i32 n);
};

// FUNCTION: LEGOINDY 0x00675a80
ShaderIterAdd2 &ShaderIterAdd2::Add(i32 n) {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    void **p = ptr + n;
    if (p > container->end || p < container->begin) {
        _invalid_parameter_noinfo();
    }
    ptr += n;
    return *this;
}

// std::allocator<char>::allocate.
struct CharAllocView {
    char *Allocate(u32 count);
};

// FUNCTION: LEGOINDY 0x00675ac0
char *CharAllocView::Allocate(u32 count) {
    return std::_Allocate<char>(count, (char *)0);
}

extern "C" int __cdecl memmove_s(void *, unsigned int, const void *, unsigned int);

extern void Unk0073f9b7_Xran();

struct Unk00676550String {
    char pad0[4];

    union {
        char buf[16];
        char *ptr;
    } u;

    u32 size;
    u32 res;

    char *Myptr() {
        return res >= 16 ? u.ptr : u.buf;
    }

    Unk00676550String &erase(u32 pos, u32 n);
};

// SYNTHETIC: LEGOINDY 0x006764c0 std::basic_string::_Tidy

// SYNTHETIC: LEGOINDY 0x00676510 std::_Vector_iterator::_Vector_iterator

// FUNCTION: LEGOINDY 0x00676550
Unk00676550String &Unk00676550String::erase(u32 pos, u32 n) {
    if (size < pos) {
        Unk0073f9b7_Xran();
    }
    u32 rem = size - pos;
    if (rem < n) {
        n = rem;
    }
    if (n > 0) {
        memmove_s(Myptr() + pos, res - pos, Myptr() + pos + n, rem - n);
        u32 newsize = size - n;
        size = newsize;
        Myptr()[newsize] = 0;
    }
    return *this;
}

// FUNCTION: LEGOINDY 0x006765e0
void __stdcall Unk_006765e0(i32 a, i32 b) {
}

typedef std::vector<ShaderParserInclude *>::iterator ShaderIncludeIt;

template ShaderIncludeIt std::_Vector_iterator<ShaderParserInclude *, std::allocator<ShaderParserInclude *>>::operator+(int) const;

// SYNTHETIC: LEGOINDY 0x00676780 stdext::unchecked_copy

// SYNTHETIC: LEGOINDY 0x006765f0 std::_Vector_iterator::operator+

// FUNCTION: LEGOINDY 0x006767c0
void FUN_006767c0(u32 *first, u32 *last, const u32 *value) {
    while (first != last) {
        *first = *value;
        ++first;
    }
}

extern "C" int __cdecl memmove_s(void *, unsigned int, const void *, unsigned int);

// FUNCTION: LEGOINDY 0x006767e0
int *CopyBackwardInts(int *first, int *last, int *dest_end) {
    int count = last - first;
    int *dest = dest_end - count;
    if (count > 0) {
        memmove_s(dest, count * 4, first, count * 4);
    }
    return dest;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOINDY 0x00676810
void Unk_00676810(u32 *first, u32 count, const u32 *value) {
    u32 n = count;
    u32 *ptr = first;
    for (; n > 0; --n, ++ptr) {
        *ptr = *value;
    }
}

// SYNTHETIC: LEGOINDY 0x00676840 std::_Uninit_move

// FUNCTION: LEGOINDY 0x00677350
StdString::~StdString() {
    if (cap >= 16) {
        operator delete(u.ptr);
    }
    cap = 15;
    size = 0;
    u.buf[0] = 0;
}

struct ShaderVecIter {
    void *container;
    void *ptr;
};

struct ShaderVecBegin {
    char pad0[4];
    void *first;
    void *last;
    ShaderVecIter Begin();
};

// FUNCTION: LEGOINDY 0x00677380
ShaderVecIter ShaderVecBegin::Begin() {
    ShaderVecIter it;
    void *p = first;
    it.container = 0;
    if (p > last) {
        _invalid_parameter_noinfo();
    }
    it.container = this;
    it.ptr = p;
    return it;
}

struct ShaderVecEnd {
    char pad0[4];
    void *first;
    void *last;
    ShaderVecIter End();
};

// FUNCTION: LEGOINDY 0x006773b0
ShaderVecIter ShaderVecEnd::End() {
    ShaderVecIter it;
    void *p = last;
    it.container = 0;
    if (first > p) {
        _invalid_parameter_noinfo();
    }
    it.container = this;
    it.ptr = p;
    return it;
}

struct ShaderVecFree {
    int pad0;
    void *first;
    void *last;
    void *end;
    void Clear();
};

struct ShaderVecErase {
    char pad0[8];
    int *end;
    ShaderVecIter erase(ShaderVecIter first, ShaderVecIter last);
};

// FUNCTION: LEGOINDY 0x006773e0
ShaderVecIter ShaderVecErase::erase(ShaderVecIter first, ShaderVecIter last) {
    if (first.container == 0 || first.container != last.container) {
        _invalid_parameter_noinfo();
    }
    int *f = (int *)first.ptr;
    int *l = (int *)last.ptr;
    if (f != l) {
        int count = end - l;
        int *e = f + count;
        if (count > 0) {
            memmove_s(f, count * 4, l, count * 4);
        }
        end = e;
    }
    ShaderVecIter it;
    it.container = first.container;
    it.ptr = f;
    return it;
}

// FUNCTION: LEGOINDY 0x00677440
void ShaderVecFree::Clear() {
    if (first) {
        operator delete(first);
    }
    first = 0;
    last = 0;
    end = 0;
}

struct ExcBase070 {
    char pad4[8];
    ExcBase070();
    ExcBase070(const ExcBase070 &);
    virtual ~ExcBase070();
};

// The std::string member of std::logic_error.
struct Str070 {
    u32 proxy;

    union {
        char buf[0x10];
        char *ptr;
    } u;

    i32 size;
    u32 cap;

    ~Str070() {
        if (cap >= 16) {
            operator delete(u.ptr);
        }
        cap = 15;
        size = 0;
        u.buf[0] = 0;
    }
};

struct LogicError070 : ExcBase070 {
    Str070 msg;
    ~LogicError070();
};

// SYNTHETIC: LEGOINDY 0x00677470 std::basic_string::_Grow

// FUNCTION: LEGOINDY 0x00677530
void Unk_00677530(u32 *first, u32 count, const u32 *value) {
    u32 n = count;
    u32 *ptr = first;
    for (; n > 0; --n, ++ptr) {
        *ptr = *value;
    }
}

// SYNTHETIC: LEGOINDY 0x00677560 stdext::_Unchecked_uninitialized_move

// FUNCTION: LEGOINDY 0x00677590
LogicError070::~LogicError070() {
}

struct Unk_006775d0_s {
    u32 proxy;

    union {
        char buf[16];
        char *ptr;
    } u;

    u32 size;
    u32 cap; // 0x18
    char *Myptr();
};

// FUNCTION: LEGOINDY 0x006775d0
char *Unk_006775d0_s::Myptr() {
    return cap >= 16 ? u.ptr : u.buf;
}

extern "C" void ShaderLexicalClassesInit(void);

void operator delete[](void *p) throw();

struct ShaderParserInclude {
    char *name;                         // 0x0
    ShaderCompilerBufferAllocator text; // 0x4

    ShaderParserInclude(char *owned_name, i32 size) : name(owned_name), text(size, true) {
    }

    ~ShaderParserInclude();
    ShaderParserInclude *Destroy(u32 flags);
};

struct ShaderLexicalSlice {
    const char *begin; // 0x0
    i32 length;        // 0x4

    ShaderLexicalSlice(const char *b, i32 n) : begin(b), length(n) {
    }

    bool Equals(const char *text);
    bool StartsWith(const char *text);
    i32 AsInteger(i32 skipped_prefix);
    char *HeapCopy();
    char *ArenaCopy(VirtualStackAllocator *arena);
};

struct ShaderLexicalReader {
    bool Next(ShaderCompilerBufferAllocator *input, i32 *cursor, ShaderLexicalSlice *slice);
    i32 IsSpecialToken(const char *token);
};

// FUNCTION: LEGOINDY 0x00675650
ShaderParserInclude::~ShaderParserInclude() {
    if (name != 0) {
        delete[] name;
        name = 0;
    }
}

// FUNCTION: LEGOINDY 0x006758c0
ShaderParserInclude *ShaderParserInclude::Destroy(u32 flags) {
    this->~ShaderParserInclude();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

#include <string.h>

// std::vector<ShaderParserInclude *> helpers (MSVC8 <vector>); the vector
// object is only `this`, unused.
struct ShaderParserIncludeVector {
    ShaderParserInclude **Ufill(ShaderParserInclude **first, u32 count, ShaderParserInclude *const *value);
    ShaderParserInclude **Ucopy(ShaderParserInclude *const *first, ShaderParserInclude *const *last, ShaderParserInclude **dest);
};

struct ShaderParserNode {
    int pad0;
    ShaderParserNode *next;
};
struct VirtualStackAllocator;

class ShaderCompilerParser { // size 0x45c
  public:
    char include_directories[0x100];             // 0x000
    std::vector<ShaderParserInclude *> includes; // 0x100
    u8 lexical_state[0x114 - 0x110];             // 0x110
    ShaderParserNode *head;                      // 0x114
    ShaderParserNode **tail;                     // 0x118
    VirtualStackAllocator *arena;                // 0x11c
    u8 emit_text;                                // 0x120
    u8 pad121[3];
    ShaderCompilerBufferAllocator alloc124;          // 0x124
    ShaderParserNode *branches[(0x2c4 - 0x134) / 4]; // 0x134
    i32 branch_count;
    ShaderParserNode *scopes[(0x458 - 0x2c8) / 4]; // 0x2c8
    i32 scope_count;

    ShaderCompilerParser();
    ~ShaderCompilerParser();
    void ClearIncludes();
    void FlushText();
    void BeginElse();
    void AddFlagNode(u8 flag);
    void AddValueNode(int value);
    void AddTextNode(const char *text);
    void AddCmdNode(int a, int b, const char *text);
    void EndIf();
    bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
    ShaderCompilerBufferAllocator *LoadInclude(const char *name);
    void ProcessDirective(ShaderCompilerBufferAllocator *input, i32 *cursor);
    void ParseDeclaration(ShaderCompilerBufferAllocator *input, i32 *cursor);
    u32 ParseExpression(ShaderCompilerBufferAllocator *input, i32 *cursor);
    bool ReadLine(const ShaderCompilerBufferAllocator *text, i32 *position, ShaderCompilerBufferAllocator *line);

    void AppendTextLine(const ShaderCompilerBufferAllocator &line) {
        alloc124.AppendBytes(line.data, line.length);
    }

    void LoadSourceLines(ShaderCompilerBufferAllocator *input, i32 offset);
    ShaderParserNode *Parse(ShaderCompilerBufferAllocator *input, i32 offset, u8 emit, VirtualStackAllocator *memory);
};

// FUNCTION: LEGOINDY 0x00675e20
void ShaderCompilerParser::BeginElse() {
    FlushText();
    *(char **)((char *)this + 0x118) = ((char **)((char *)this + 0x130))[*(i32 *)((char *)this + 0x2c4)] + 0xc;
}

// FUNCTION: LEGOINDY 0x00675ee0
void ShaderCompilerParser::EndIf() {
    FlushText();
    while (branches[branch_count - 1] != scopes[scope_count - 1]) {
        --branch_count;
    }
    --branch_count;
    tail = &branches[branch_count]->next;
    --scope_count;
}

struct ShaderParserTextNode {
    int type;
    ShaderParserNode *next;
    u8 flag;
};

// FUNCTION: LEGOINDY 0x00675f60
void ShaderCompilerParser::AddFlagNode(u8 flag) {
    FlushText();
    VirtualStackAllocator *a = arena;
    int p = ((int)a->cursor + 3) & ~3;
    a->cursor = (u8 *)(p + 0xc);
    ShaderParserTextNode *n;
    if (p != 0) {
        n = (ShaderParserTextNode *)p;
        n->type = 5;
        n->next = NULL;
        n->flag = flag;
    } else {
        n = NULL;
    }
    if (tail == NULL) {
        head = (ShaderParserNode *)n;
    } else {
        *tail = (ShaderParserNode *)n;
    }
    tail = &((ShaderParserNode *)n)->next;
}

struct ShaderParserValueNode {
    int type;
    ShaderParserNode *next;
    int value;
};

// FUNCTION: LEGOINDY 0x00676130
void ShaderCompilerParser::AddValueNode(int value) {
    FlushText();
    VirtualStackAllocator *a = arena;
    int p = ((int)a->cursor + 3) & ~3;
    a->cursor = (u8 *)(p + 0xc);
    ShaderParserValueNode *n;
    if (p != 0) {
        n = (ShaderParserValueNode *)p;
        n->type = 6;
        n->next = NULL;
        n->value = value;
    } else {
        n = NULL;
    }
    if (tail == NULL) {
        head = (ShaderParserNode *)n;
    } else {
        *tail = (ShaderParserNode *)n;
    }
    tail = &((ShaderParserNode *)n)->next;
}

struct CharClassBits {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 rest : 6;
};

// GLOBAL: LEGOINDY 0x00ad5f28
extern CharClassBits g_charClassTable[];

struct ShaderConditionNode { // size 0xc
    ShaderConditionNode *left;
    ShaderConditionNode *right;
    char *token;

    ShaderConditionNode(char *token, ShaderConditionNode *left, ShaderConditionNode *right) : left(left), right(right), token(token) {
    }

    ShaderConditionNode *AppendOperand(ShaderConditionNode *operand) {
        if (left != NULL) {
            if (right != NULL) {
                return NULL;
            }
            right = operand;
            return operand;
        }
        left = operand;
        return operand;
    }
};

// Not paired with a LIJ1 address: the functions here need it.
inline i32 ShaderLexicalReader::IsSpecialToken(const char *token) {
    return (g_charClassTable[(u8)token[0]].rest & 1) != 0 || strcmp(token, "defined") == 0;
}

// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOINDY 0x006761a0
u32 ShaderCompilerParser::ParseExpression(ShaderCompilerBufferAllocator *input, i32 *cursor) {
    ShaderConditionNode *stack[100];
    i32 count = 0;
    ShaderConditionNode *current = NULL;
    ShaderLexicalSlice slice(NULL, 0);
    while (((ShaderLexicalReader *)lexical_state)->Next(input, cursor, &slice)) {
        char *token = slice.ArenaCopy(arena);
        void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
        arena->cursor = (u8 *)memory + sizeof(ShaderConditionNode);
        ShaderConditionNode *node = new (memory) ShaderConditionNode(token, NULL, NULL);
        if (current == NULL) {
            current = node;
        } else if (strcmp(token, "(") == 0) {
            stack[count++] = current;
            current = current->AppendOperand(node);
        } else if (strcmp(token, ")") == 0) {
            do {
                if (strcmp(current->token, "(") == 0) {
                    break;
                }
                if (count == 0) {
                    current = NULL;
                    break;
                }
                current = stack[--count];
            } while (current != NULL);
            current->token[0] = '\x80';
        } else if (((ShaderLexicalReader *)lexical_state)->IsSpecialToken(token)) {
            if (strcmp(current->token, "(") == 0) {
                stack[count++] = current;
            } else if (((ShaderLexicalReader *)lexical_state)->IsSpecialToken(current->token) &&
                       ShaderConditionPrecedence(token) > ShaderConditionPrecedence(current->token)) {
                stack[count++] = current;
                current = current->AppendOperand(node);
            } else {
                bool attached = false;
                while (count != 0) {
                    ShaderConditionNode *parent = stack[count - 1];
                    if (strcmp(parent->token, "(") == 0) {
                        node->left = current;
                        parent->left = node;
                        current = node;
                        attached = true;
                        break;
                    }
                    if (ShaderConditionPrecedence(token) > ShaderConditionPrecedence(parent->token)) {
                        node->left = current;
                        parent->right = node;
                        current = node;
                        attached = true;
                        break;
                    }
                    current = stack[--count];
                }
                if (!attached) {
                    node->left = current;
                    current = node;
                }
            }
        } else if (strcmp(current->token, "(") == 0 || ((ShaderLexicalReader *)lexical_state)->IsSpecialToken(current->token)) {
            stack[count++] = current;
            current = current->AppendOperand(node);
        }
    }
    return (u32)stack[0];
}

char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

struct ShaderParserStrNode {
    int type;
    ShaderParserNode *next;
    char *text;
};

// FUNCTION: LEGOINDY 0x00675d00
void ShaderCompilerParser::AddTextNode(const char *text) {
    FlushText();
    char *s = ShaderCloneArenaString(text, arena);
    VirtualStackAllocator *a = arena;
    int p = ((int)a->cursor + 3) & ~3;
    a->cursor = (u8 *)(p + 0xc);
    ShaderParserStrNode *n;
    if (p != 0) {
        n = (ShaderParserStrNode *)p;
        n->type = 2;
        n->next = NULL;
        n->text = s;
    } else {
        n = NULL;
    }
    if (tail == NULL) {
        head = (ShaderParserNode *)n;
    } else {
        *tail = (ShaderParserNode *)n;
    }
    tail = &((ShaderParserNode *)n)->next;
}

struct ShaderParserCmdNode {
    int type;
    ShaderParserNode *next;
    int a;
    int b;
    char *text;
};

// FUNCTION: LEGOINDY 0x00675fd0
void ShaderCompilerParser::AddCmdNode(int a, int b, const char *text) {
    FlushText();
    char *s = ShaderCloneArenaString(text, arena);
    VirtualStackAllocator *v = arena;
    int p = ((int)v->cursor + 3) & ~3;
    v->cursor = (u8 *)(p + 0x14);
    ShaderParserCmdNode *n;
    if (p != 0) {
        n = (ShaderParserCmdNode *)p;
        n->type = 4;
        n->next = NULL;
        n->a = a;
        n->b = b;
        n->text = s;
    } else {
        n = NULL;
    }
    if (tail == NULL) {
        head = (ShaderParserNode *)n;
    } else {
        *tail = (ShaderParserNode *)n;
    }
    tail = &((ShaderParserNode *)n)->next;
}

namespace Tokenizer {
    struct Token;
}

struct GraphBuilder {
    static i32 convertToSemantic(Tokenizer::Token const &token);
};

extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel);

// Not paired with a LIJ1 address: the functions here need it.
static inline bool ShaderFlagsUniform(u32 flags) {
    return (flags & 0x20) != 0;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOINDY 0x00676870
void ShaderCompilerParser::ParseDeclaration(ShaderCompilerBufferAllocator *input, i32 *cursor) {
    char temporary[200];
    VirtualStackAllocator memory(temporary, sizeof(temporary));
    i32 count = -1;
    i32 vertex = -1;
    i32 depth = 0;
    char *name = NULL;
    char *custom = NULL;
    i32 pixel = -1;
    i32 semantic = 1;
    u32 flags = 1;
    i32 state = 0;
    i32 type = 0;
    u8 shared = 0;
    ShaderLexicalSlice token(NULL, 0);
    while (state != 26 && ((ShaderLexicalReader *)lexical_state)->Next(input, cursor, &token)) {
        switch (state) {
            case 0:
                if (token.Equals("nu2_use")) {
                    state = 2;
                } else if (token.Equals("nu2_declare")) {
                    state = 7;
                } else if (token.Equals("nu2_anchorPoint")) {
                    state = 22;
                } else if (token.Equals("nu2_showDefine")) {
                    state = 1;
                } else {
                    token.Equals("nu2_debug");
                    state = 26;
                }
                break;
            case 1: {
                u8 show;
                if (token.Equals("true")) {
                    show = 1;
                } else if (token.Equals("false")) {
                    show = 0;
                }
                AddFlagNode(show);
                state = 26;
                break;
            }
            case 2:
                if (token.Equals("(")) {
                    state = 3;
                } else {
                    state = 26;
                }
                break;
            case 3:
                if (token.Equals("vs_local")) {
                    flags = 0x2002;
                } else if (token.Equals("fs_local")) {
                    flags = 0x1004;
                } else if (token.Equals("varying")) {
                    flags = 0x3008;
                } else if (token.Equals("attribute")) {
                    flags = 0x2010;
                } else if (token.Equals("uniform")) {
                    flags = 0x3020;
                } else {
                    state = 26;
                    break;
                }
                state = 4;
                break;
            case 4:
                token.Equals(",");
                state = 5;
                break;
            case 5:
                if (token.Equals("*")) {
                    ++depth;
                } else {
                    name = token.ArenaCopy(&memory);
                    state = 6;
                }
                break;
            case 6:
                if (token.Equals(")")) {
                    AddCmdNode(flags, depth, name);
                }
                state = 26;
                break;
            case 7:
                token.Equals("(");
                state = 8;
                break;
            case 8:
                if (token.Equals("vs_local")) {
                    flags = 0x2002;
                    state = 12;
                } else if (token.Equals("fs_local")) {
                    flags = 0x1004;
                    state = 12;
                } else if (token.Equals("varying")) {
                    flags = 0x3008;
                    state = 12;
                } else if (token.Equals("attribute")) {
                    flags = 0x2010;
                    state = 12;
                } else if (token.Equals("uniform")) {
                    flags = 0x3020;
                    state = 10;
                } else if (token.Equals("shared")) {
                    state = 9;
                    shared = 1;
                } else {
                    state = 26;
                }
                break;
            case 9:
                if (token.Equals("uniform")) {
                    flags = 0x3020;
                    state = 10;
                } else {
                    state = 26;
                }
                break;
            case 10:
                if (token.Equals(",")) {
                    flags = 0x3020 | (shared ? 0x4000 : 0);
                    state = 13;
                } else {
                    if (token.StartsWith("vreg")) {
                        vertex = token.AsInteger(4);
                    } else if (token.StartsWith("freg")) {
                        pixel = token.AsInteger(4);
                    }
                    state = 11;
                }
                break;
            case 11:
                if (token.Equals(",")) {
                    state = 13;
                    flags = ShaderDeclarationFlags(shared, vertex >= 0, pixel >= 0);
                } else {
                    if (token.StartsWith("vreg")) {
                        vertex = token.AsInteger(4);
                    } else if (token.StartsWith("freg")) {
                        pixel = token.AsInteger(4);
                    }
                    state = 12;
                }
                break;
            case 12: {
                token.Equals(",");
                if (ShaderFlagsUniform(flags)) {
                    flags = ShaderDeclarationFlags(shared, vertex >= 0, pixel >= 0);
                }
                state = 13;
                break;
            }
            case 13:
                if (token.Equals("1")) {
                    type = 1;
                } else if (token.Equals("2")) {
                    type = 3;
                } else if (token.Equals("3")) {
                    type = 4;
                } else if (token.Equals("4")) {
                    type = 5;
                } else if (token.Equals("float")) {
                    type = 1;
                } else if (token.Equals("float1")) {
                    type = 2;
                } else if (token.Equals("float2")) {
                    type = 3;
                } else if (token.Equals("float3")) {
                    type = 4;
                } else if (token.Equals("float4")) {
                    type = 5;
                } else if (token.Equals("float3x3")) {
                    type = 6;
                } else if (token.Equals("float4x4")) {
                    type = 7;
                } else if (token.Equals("half")) {
                    type = 8;
                } else if (token.Equals("half1")) {
                    type = 9;
                } else if (token.Equals("half2")) {
                    type = 10;
                } else if (token.Equals("half3")) {
                    type = 11;
                } else if (token.Equals("half4")) {
                    type = 12;
                } else if (token.Equals("half3x3")) {
                    type = 13;
                } else if (token.Equals("half4x4")) {
                    type = 14;
                } else if (token.Equals("bool")) {
                    type = 15;
                } else if (token.Equals("hook")) {
                    type = 21;
                } else if (token.Equals("int")) {
                    type = 16;
                } else if (token.Equals("sampler")) {
                    type = 18;
                } else if (token.Equals("sampler1D")) {
                    type = 17;
                } else if (token.Equals("sampler2D")) {
                    type = 18;
                } else if (token.Equals("sampler3D")) {
                    type = 19;
                } else if (token.Equals("samplerCUBE")) {
                    type = 20;
                }
                state = type != 0 ? 14 : 26;
                break;
            case 14:
                if (token.Equals("[")) {
                    state = 15;
                } else if (token.Equals(",")) {
                    state = 18;
                } else {
                    state = 26;
                }
                break;
            case 15:
                if (token.Equals("]")) {
                    count = -2;
                    state = 17;
                } else {
                    count = token.AsInteger(0);
                    state = 16;
                }
                break;
            case 16:
                if (token.Equals("]")) {
                    state = 17;
                } else {
                    state = 26;
                }
                break;
            case 17:
                if (token.Equals(",")) {
                    state = 18;
                } else {
                    state = 26;
                }
                break;
            case 18:
                name = token.ArenaCopy(&memory);
                state = 19;
                break;
            case 19:
                token.Equals(",");
                state = 20;
                break;
            case 20:
                semantic = GraphBuilder::convertToSemantic(*(Tokenizer::Token const *)&token);
                if (semantic == 0) {
                    custom = token.ArenaCopy(&memory);
                }
                state = 21;
                break;
            case 21:
                if (token.Equals(")")) {
                    ((ShaderParseBigOwner *)this)->PushBig(flags, type, count, name, semantic, custom, vertex, pixel);
                }
                state = 26;
                break;
            case 22:
                token.Equals("(");
                state = 23;
                break;
            case 23:
                if (token.Equals("uniform")) {
                    flags = 0x3020;
                } else if (token.Equals("attribute")) {
                    flags = 0x2010;
                } else if (token.Equals("varying")) {
                    flags = 0x3008;
                } else if (token.Equals("vs_local")) {
                    flags = 0x2002;
                } else if (token.Equals("fs_local")) {
                    flags = 0x1004;
                } else {
                    state = 26;
                    break;
                }
                state = 24;
                break;
            case 24:
                if (token.Equals(")")) {
                    AddValueNode(flags);
                }
                state = 26;
                break;
            default:
                break;
        }
    }
}

struct ShaderParserBlobNode {
    int type;
    ShaderParserNode *next;
    char *data;
    int size;
};

// Not paired with a LIJ1 address: the functions here need it.
inline bool ShaderCompilerParser::ReadLine(const ShaderCompilerBufferAllocator *text, i32 *position, ShaderCompilerBufferAllocator *line) {
    if (*position >= text->length) {
        return false;
    }
    const char *c = text->data + *position;
    const char *end = text->data + text->length;
    i32 count = 0;
    while (c < end) {
        ++count;
        if (*c == '\n') {
            break;
        }
        ++c;
    }
    const char *source = text->data;
    line->AppendBytes(source + *position, count);
    *position += count;
    return true;
}

// Not paired with a LIJ1 address: the functions here need it.
static bool ShaderLineIsDirective(ShaderCompilerBufferAllocator *line, i32 *position) {
    for (i32 i = 0; i < line->length; ++i) {
        u8 c = line->data[i];
        if (c != ' ' && c != '\t') {
            if (c == '#') {
                *position = i;
                return true;
            }
            break;
        }
    }
    return false;
}

// from lb1 nu2api/nu3d/unk_00675630.cpp
// FUNCTION: LEGOINDY 0x00675680
void ShaderCompilerParser::LoadSourceLines(ShaderCompilerBufferAllocator *input, i32 offset) {
    char line_memory[0x220];
    VirtualStackAllocator memory(line_memory, sizeof(line_memory));
    ShaderCompilerBufferAllocator line(memory, 0x200);
    while (ReadLine(input, &offset, &line)) {
        i32 cursor = 0;
        if (ShaderLineIsDirective(&line, &cursor)) {
            ++cursor;
            ProcessDirective(&line, &cursor);
        } else if (emit_text != 0) {
            AppendTextLine(line);
        }
        line.length = 0;
    }
}

// FUNCTION: LEGOINDY 0x00675800
void ShaderCompilerParser::FlushText() {
    int n = *(int *)((char *)this + 0x128);
    if (n > 0) {
        VirtualStackAllocator *v = arena;
        char *data = (char *)v->cursor;
        v->cursor += n;
        memcpy(data, *(void **)((char *)this + 0x124), n);
        v = arena;
        int p = ((int)v->cursor + 3) & ~3;
        v->cursor = (u8 *)(p + 0x10);
        ShaderParserBlobNode *node;
        if (p != 0) {
            node = (ShaderParserBlobNode *)p;
            node->type = 7;
            node->next = NULL;
            node->data = data;
            node->size = n;
        } else {
            node = NULL;
        }
        if (tail == NULL) {
            head = (ShaderParserNode *)node;
        } else {
            *tail = (ShaderParserNode *)node;
        }
        tail = &((ShaderParserNode *)node)->next;
        *(int *)((char *)this + 0x128) = 0;
    }
}

// FUNCTION: LEGOINDY 0x00675bf0
ShaderParserNode *ShaderCompilerParser::Parse(ShaderCompilerBufferAllocator *input, i32 offset, u8 emit, VirtualStackAllocator *memory) {
    arena = memory;
    emit_text = emit;
    head = NULL;
    tail = NULL;
    branch_count = 0;
    scope_count = 0;
    LoadSourceLines(input, offset);
    FlushText();
    ShaderParserNode *result = head;
    arena = NULL;
    emit_text = 0;
    return result;
}

struct ShaderVecFree2 {
    int pad0;
    void *first;
    void *last;
    void *end;
    void Clear();
};

// SYNTHETIC: LEGOINDY 0x006775e0 std::logic_error::what

// SYNTHETIC: LEGOINDY 0x006775f0 LogicErrorLike::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x00677640
void ShaderVecFree2::Clear() {
    if (first) {
        operator delete(first);
    }
    first = 0;
    last = 0;
    end = 0;
}

struct ShaderVecClear : ShaderVecErase {
    void clear();
};

// FUNCTION: LEGOINDY 0x00677670
void ShaderVecClear::clear() {
    int *b = (int *)*(void **)((char *)this + 8);
    if (*(void **)((char *)this + 4) > (void *)b) {
        _invalid_parameter_noinfo();
    }
    int *f = *(int **)((char *)this + 4);
    if ((void *)f > *(void **)((char *)this + 8)) {
        _invalid_parameter_noinfo();
    }
    ShaderVecIter a, z;
    a.container = this;
    a.ptr = f;
    z.container = this;
    z.ptr = b;
    erase(a, z);
}

extern "C" int memcpy_s(void *, u32, const void *, u32);

void __cdecl FUN_0073f978(void);

// FUNCTION: LEGOINDY 0x006776b0
StdString &StdString::FUN_006776b0(const StdString &s, u32 off, u32 n) {
    if (s.size < off) {
        Unk0073f9b7_Xran();
    }
    u32 cnt = s.size - off;
    if (n < cnt) {
        cnt = n;
    }
    if (this == &s) {
        ((Unk00676550String *)this)->erase(cnt + off, (u32)-1);
        ((Unk00676550String *)this)->erase(0, off);
        return *this;
    }
    if (cnt > 0xfffffffe) {
        FUN_0073f978();
    }
    if (cap < cnt) {
        FUN_00676630(cnt, size);
    } else if (cnt == 0) {
        size = cnt;
        (cap >= 16 ? u.ptr : u.buf)[0] = 0;
        return *this;
    }
    if (cnt > 0) {
        memcpy_s(cap >= 16 ? u.ptr : u.buf, cap, (s.cap >= 16 ? s.u.ptr : s.u.buf) + off, cnt);
        size = cnt;
        (cap >= 16 ? u.ptr : u.buf)[cnt] = 0;
    }
    return *this;
}

// FUNCTION: LEGOINDY 0x00677790
StdString &StdString::assign(const char *s, u32 n) {
    if (!(s < (cap >= 16 ? u.ptr : u.buf)) && (cap >= 16 ? u.ptr : u.buf) + size > s) {
        char *p = cap >= 16 ? u.ptr : u.buf;
        return FUN_006776b0(*this, s - p, n);
    }
    if (n > 0xfffffffe) {
        FUN_0073f978();
    }
    if (cap < n) {
        FUN_00676630(n, size);
    } else if (n == 0) {
        size = 0;
        (cap >= 16 ? u.ptr : u.buf)[0] = 0;
        return *this;
    }
    if (n > 0) {
        memcpy_s(cap >= 16 ? u.ptr : u.buf, cap, s, n);
        size = n;
        (cap >= 16 ? u.ptr : u.buf)[n] = 0;
    }
    return *this;
}

// FUNCTION: LEGOINDY 0x00677860
void Unk_00677860(u32 *first, u32 count, const u32 *value) {
    u32 n = count;
    u32 *ptr = first;
    for (; n > 0; --n, ++ptr) {
        *ptr = *value;
    }
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOINDY 0x006778c0
void ShaderCompilerParser::ClearIncludes() {
    for (std::vector<ShaderParserInclude *>::iterator i = includes.begin(); i < includes.end(); ++i) {
        delete *i;
    }
    includes.clear();
}

// from lb1 nu2api/nu3d/unk_00675630.cpp
// FUNCTION: LEGOINDY 0x00677990
StdString::StdString(const StdString &s) {
    Tidy(false);
    FUN_006776b0(s, 0, (u32)-1);
}

// FUNCTION: LEGOINDY 0x006779c0
ShaderParserInclude **ShaderParserIncludeVector::Ufill(ShaderParserInclude **first, u32 count, ShaderParserInclude *const *value) {
    u32 n = count;
    ShaderParserInclude **ptr = first;
    for (; n > 0; --n, ++ptr) {
        *ptr = *value;
    }
    return first + count;
}

// FUNCTION: LEGOINDY 0x006779f0
StdString &StdString::assign(const char *s) {
    return assign(s, strlen(s));
}

// FUNCTION: LEGOINDY 0x00677890
ShaderParserInclude **ShaderParserIncludeVector::Ucopy(ShaderParserInclude *const *first, ShaderParserInclude *const *last,
                                                       ShaderParserInclude **dest) {
    i32 count = last - first;
    ShaderParserInclude **end = dest + count;
    if (count != 0) {
        memmove_s(dest, count * sizeof(*first), first, count * sizeof(*first));
    }
    return end;
}

#include <stdlib.h>

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// std::_Vector_const_iterator<ShaderParserInclude *> (checked iterator).
struct ShaderParserIncludeConstIterator {
    void *container;           // 0x0
    ShaderParserInclude **ptr; // 0x4

    bool operator<(const ShaderParserIncludeConstIterator &other) const;
};

// FUNCTION: LEGOINDY 0x00675110
char *StdString::FUN_00675110() {
    return Myptr();
}

template unsigned int std::vector<ShaderParserInclude *>::capacity() const;

template unsigned int std::vector<ShaderParserInclude *>::size() const;

struct ShaderParserIncludeVecView {
    char pad0[8];
    ShaderParserInclude **end;
};

struct ShaderParserIncludeIterInc {
    ShaderParserIncludeVecView *container;
    ShaderParserInclude **ptr;
    ShaderParserIncludeIterInc &Inc();
};

// FUNCTION: LEGOINDY 0x00675200
ShaderParserIncludeIterInc &ShaderParserIncludeIterInc::Inc() {
    if (container == 0) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr < container->end)) {
        _invalid_parameter_noinfo();
    }
    ++ptr;
    return *this;
}

struct Unk_00675230_s {
    i32 value; // 0x0
    Unk_00675230_s();
};

// FUNCTION: LEGOINDY 0x00675230
Unk_00675230_s::Unk_00675230_s() {
    value = 0;
}

struct ExceptionBase0 {
    char pad0[8];
    virtual ~ExceptionBase0();
};

struct LogicErrorLike : ExcBase070 {
    std::string msg;
    LogicErrorLike(const void *what);
    virtual ~LogicErrorLike();
    LogicErrorLike(const LogicErrorLike &o);
    LogicErrorLike *Destroy(i32 flags);
};

struct LengthErrorLike : LogicErrorLike {
    // FUNCTION: LEGOINDY 0x00677a90
    LengthErrorLike(const void *what) : LogicErrorLike(what) {
    }

    virtual ~LengthErrorLike();
    LengthErrorLike(const LengthErrorLike &o);
};

// std::logic_error: `what` is the std::string it copies.
// FUNCTION: LEGOINDY 0x00677a20
LogicErrorLike::LogicErrorLike(const void *what) : msg(*(const std::string *)what) {
}

// FUNCTION: LEGOINDY 0x00677ab0
LogicErrorLike::~LogicErrorLike() {
}

// FUNCTION: LEGOINDY 0x00677af0
LogicErrorLike *LogicErrorLike::Destroy(i32 flags) {
    this->LogicErrorLike::~LogicErrorLike();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: LEGOINDY 0x00677b40
ShaderCompilerParser::~ShaderCompilerParser() {
    ClearIncludes();
}

struct PtrVecIter {
    void *container;
    int **ptr;
};

struct PtrVecPushBack {
    int pad0;
    int **first;
    int **last;
    int **end_cap;
    PtrVecIter insert(PtrVecIter where, int *const &val);
    void push_back(int *const &val);

    u32 Size() const {
        return first == 0 ? 0 : (u32)(last - first);
    }

    u32 Capacity() const {
        return first == 0 ? 0 : (u32)(end_cap - first);
    }

    PtrVecIter End() {
        int **l = last;
        if (first > l) {
            _invalid_parameter_noinfo();
        }
        PtrVecIter w;
        w.container = this;
        w.ptr = l;
        return w;
    }
};

struct StrTmpView {
    u32 proxy;
    char buf[16];
    u32 size;
    u32 cap;
    void assign(const char *s, u32 n);
    ~StrTmpView();

    StrTmpView(const char *p, u32 n) {
        cap = 15;
        size = 0;
        buf[0] = 0;
        assign(p, n);
    }

    const void *self() const {
        return this;
    }
};

// from lb1 nu2api/nu3d/unk_00675630.cpp
// FUNCTION: LEGOINDY 0x00677bc0
StdString::StdString(const char *s) {
    Tidy(false);
    assign(s);
}

// FUNCTION: LEGOINDY 0x00677c00
void ThrowVectorTooLong() {
    throw LengthErrorLike(StrTmpView("vector<T> too long", 0x12).self());
}

// FUNCTION: LEGOINDY 0x00677c80
LogicErrorLike::LogicErrorLike(const LogicErrorLike &o) : ExcBase070(o), msg(o.msg) {
}

// FUNCTION: LEGOINDY 0x00677d00
LengthErrorLike::LengthErrorLike(const LengthErrorLike &o) : LogicErrorLike(o) {
}
struct PtrVecInsert;

// MSVC8 <vector>'s checked iterator, as insert inlines it.
struct PtrVecIt {
    const PtrVecInsert *cont;
    int **ptr;

    PtrVecIt() {
    }

    PtrVecIt(int **p, const PtrVecInsert *v);
    PtrVecIt &operator+=(i32 off);

    PtrVecIt operator+(i32 off) const {
        PtrVecIt tmp = *this;
        return tmp += off;
    }

    i32 operator-(const PtrVecIt &right) const {
        if (!(cont != 0 && cont == right.cont)) {
            _invalid_parameter_noinfo();
        }
        return ptr - right.ptr;
    }
};

struct PtrVecInsert {
    char pad0[4];
    int **first;
    int **last;
    int **end;
    void InsertN(PtrVecIt where, u32 count, int *const &val);
    PtrVecIt insert(PtrVecIt where, int *const &val);

    u32 size() const {
        return first == 0 ? 0 : last - first;
    }

    PtrVecIt begin() {
        return PtrVecIt(first, this);
    }
};

// Not paired with a LIJ1 address: the functions here need it.
inline PtrVecIt::PtrVecIt(int **p, const PtrVecInsert *v) : cont(v), ptr(p) {
    if (!(v == 0 || (v->first <= p && p <= v->last))) {
        _invalid_parameter_noinfo();
    }
}

inline PtrVecIt &PtrVecIt::operator+=(i32 off) {
    if (!(cont != 0)) {
        _invalid_parameter_noinfo();
    }
    if (!(ptr + off <= cont->last && ptr + off >= cont->first)) {
        _invalid_parameter_noinfo();
    }
    ptr += off;
    return *this;
}

// SYNTHETIC: LEGOINDY 0x00677d20 std::vector::_Buy

// FUNCTION: LEGOINDY 0x00677d70
void PtrVecInsert::InsertN(PtrVecIt where, u32 count, int *const &val) {
    ShaderParserIncludeVector *self = (ShaderParserIncludeVector *)this;
    ShaderParserInclude *tmp = (ShaderParserInclude *)val;
    u32 cap = first == 0 ? 0 : (u32)(end - first);
    if (count != 0) {
        if (0x3fffffff - (first == 0 ? 0 : (u32)(last - first)) < count) {
            ThrowVectorTooLong();
        }
        if (cap < (first == 0 ? 0 : (u32)(last - first)) + count) {
            u32 half = cap >> 1;
            if (0x3fffffff - half < cap) {
                cap = 0;
            } else {
                cap = cap + half;
            }
            if (cap < (first == 0 ? 0 : (u32)(last - first)) + count) {
                cap = (first == 0 ? 0 : (u32)(last - first)) + count;
            }
            ShaderParserInclude **nb = std::_Allocate<ShaderParserInclude *>(cap, 0);
            ShaderParserInclude **p = self->Ucopy((ShaderParserInclude **)first, (ShaderParserInclude **)where.ptr, nb);
            p = self->Ufill(p, count, &tmp);
            self->Ucopy((ShaderParserInclude **)where.ptr, (ShaderParserInclude **)last, p);
            u32 sz = (first == 0 ? 0 : (u32)(last - first)) + count;
            if (first != 0) {
                operator delete(first);
            }
            end = (int **)(nb + cap);
            last = (int **)(nb + sz);
            first = (int **)nb;
        } else {
            int **l = last;
            int **w = (int **)where.ptr;
            u32 bytes = count * 4;
            if ((u32)(l - w) < count) {
                self->Ucopy((ShaderParserInclude **)w, (ShaderParserInclude **)l, (ShaderParserInclude **)w + count);
                self->Ufill((ShaderParserInclude **)last, count - (u32)(last - w), &tmp);
                last += count;
                FUN_006767c0((u32 *)w, (u32 *)(last - count), (const u32 *)&tmp);
            } else {
                int **m = l - count;
                last = (int **)self->Ucopy((ShaderParserInclude **)m, (ShaderParserInclude **)l, (ShaderParserInclude **)l);
                CopyBackwardInts((int *)w, (int *)m, (int *)l);
                FUN_006767c0((u32 *)w, (u32 *)((char *)w + bytes), (const u32 *)&tmp);
            }
        }
    }
}

struct Unk_00677f30_s {
    u8 unk_00[0x4];
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    i32 field_0c; // 0xc
    Unk_00677f30_s();
};

// FUNCTION: LEGOINDY 0x00677f30
Unk_00677f30_s::Unk_00677f30_s() {
    field_04 = 0;
    field_08 = 0;
    field_0c = 0;
}

// FUNCTION: LEGOINDY 0x00677f40
PtrVecIt PtrVecInsert::insert(PtrVecIt where, int *const &val) {
    u32 off = size() == 0 ? 0 : where - begin();
    InsertN(where, (u32)1, val);
    return (begin() + off);
}

// FUNCTION: LEGOINDY 0x00677fd0
ShaderCompilerParser::ShaderCompilerParser() : alloc124((ShaderLexicalClassesInit(), 0x1000), true) {
    include_directories[0] = 0;
    head = 0;
    tail = 0;
    emit_text = 0;
    arena = 0;
    memset(branches, 0, 0x190);
    branch_count = 0;
    memset(scopes, 0, 0x190);
    scope_count = 0;
}

// FUNCTION: LEGOINDY 0x00678090
void PtrVecPushBack::push_back(int *const &val) {
    if (Size() < Capacity()) {
        int **p = last;
        *p = val;
        last = p + 1;
    } else {
        insert(End(), val);
    }
}

extern i64 NuFileOpenSize(i32 id);

int NuFileOpen(char *path, int mode);

int NuFileRead(int file, void *buf, int size);

void NuFileClose(int file);

// The original sees this body here: `cursor`'s slot is free after the calls.
// Not paired with a LIJ1 address: the functions here need it.
inline bool ShaderCompilerParser::NextIncludeDirectory(const char *paths, i32 *cursor, char *directory) {
    if (*cursor >= (i32)strlen(paths)) {
        return false;
    }
    paths += *cursor;
    while (*paths != 0 && *paths != ';') {
        *directory++ = *paths++;
        ++*cursor;
    }
    *directory = 0;
    if (*paths == ';') {
        ++*cursor;
    }
    return true;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOINDY 0x00678100
ShaderCompilerBufferAllocator *ShaderCompilerParser::LoadInclude(const char *name) {
    for (std::vector<ShaderParserInclude *>::iterator i = includes.begin(); i < includes.end(); i++) {
        ShaderParserInclude *include = *i;
        if (strcmp(include->name, name) == 0) {
            return &include->text;
        }
    }
    char directory[256];
    char path[256];
    int file = 0;
    i32 cursor = 0;
    while (NextIncludeDirectory(include_directories, &cursor, directory) && file == 0) {
        sprintf(path, "%s\\%s", directory, name);
        file = NuFileOpen(path, 0);
    }
    i32 size = (i32)NuFileOpenSize(file);
    if (size <= 0) {
        return NULL;
    }
    ShaderParserInclude *include = new ShaderParserInclude(_strdup(name), size);
    ShaderCompilerBufferAllocator *buffer = &include->text;
    if (buffer->capacity < size) {
        buffer->Resize(size);
    }
    buffer->length = size;
    includes.push_back(include);
    NuFileRead(file, buffer->data, include->text.length);
    NuFileClose(file);
    return buffer;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOINDY 0x00678300
void ShaderCompilerParser::ProcessDirective(ShaderCompilerBufferAllocator *input, i32 *cursor) {
    __declspec(align(8)) char temporary[200];
    VirtualStackAllocator memory(temporary, sizeof(temporary));
    char *name = NULL;
    ShaderLexicalSlice token(NULL, 0);
    i32 state = 0;
    while (state != 5 && ((ShaderLexicalReader *)lexical_state)->Next(input, cursor, &token)) {
        switch (state) {
            case 0:
                if (token.Equals("define")) {
                    state = 1;
                } else if (token.Equals("ifdef")) {
                    // Not handled; the following tokens are still scanned.
                } else if (token.Equals("ifndef")) {
                    // Not handled; the following tokens are still scanned.
                } else if (token.Equals("undef")) {
                    state = 3;
                } else if (token.Equals("include")) {
                    state = 4;
                } else if (token.Equals("pragma")) {
                    ParseDeclaration(input, cursor);
                    state = 5;
                } else if (token.Equals("if")) {
                    ((ShaderParseStack *)this)->PushNode2(ParseExpression(input, cursor));
                    state = 5;
                } else if (token.Equals("else")) {
                    BeginElse();
                    state = 5;
                } else if (token.Equals("elif")) {
                    ((ShaderParseStack *)this)->PushNode(ParseExpression(input, cursor));
                    state = 5;
                } else if (token.Equals("endif")) {
                    EndIf();
                    state = 5;
                } else {
                    state = 5;
                }
                break;
            case 1:
                name = token.ArenaCopy(&memory);
                state = 2;
                break;
            case 2:
                ((ShaderParseStrOwner *)this)->PushStr(name, token.ArenaCopy(&memory));
                state = 5;
                break;
            case 3:
                AddTextNode(token.ArenaCopy(&memory));
                state = 5;
                break;
            case 4: {
                char *path = token.HeapCopy();
                ShaderCompilerBufferAllocator *included = LoadInclude(path + 1);
                if (included != NULL) {
                    LoadSourceLines(included, 0);
                }
                delete path;
                state = 5;
                break;
            }
        }
    }
    if (state == 2) {
        ((ShaderParseStrOwner *)this)->PushStr(name, NULL);
    }
}

// FUNCTION: LEGOINDY 0x006785c0
void Unk_006785c0(...) {
}

// FUNCTION: LEGOINDY 0x006785d0
void Unk_006785d0(...) {
}

// FUNCTION: LEGOINDY 0x006785e0
void Unk_006785e0(void) {
}
