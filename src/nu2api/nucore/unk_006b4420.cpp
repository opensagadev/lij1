// nu2api/nucore/unk_006b4420.cpp: ported from lb1 (tools/mapping/port.py).
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// from saga nu2api/nucore/implode.cpp
// Not paired with a LIJ1 address: the functions here need it.
static void ImplodeError(char *msg, ...) {
    va_list args;
    va_start(args, msg);

    putc('\n', stderr);
    vfprintf(stderr, msg, args);
    putc('\n', stderr);

    exit(1);
}

static unsigned int getmasktbl[5] = {0, 0xff, 0xffff, 0xffffff, 0xffffffff};
extern unsigned char *implode_inbuffer;
extern unsigned char *implode_outbuffer;

// from saga nu2api/nucore/implode.cpp
// Not paired with a LIJ1 address: the functions here need it.
static int ImplodeGetI(void *buf, int size) {
    unsigned char *char_ptr;
    unsigned int buf_reversed;

    char_ptr = (unsigned char *)buf;
    buf_reversed = *char_ptr | *(char_ptr + 1) << 0x8 | *(char_ptr + 2) << 0x10 | *(char_ptr + 3) << 0x18;

    return buf_reversed & getmasktbl[size];
}

// Not paired with a LIJ1 address: the functions here need it.
static unsigned char ImplodeGetByteFromMem(void) {
    return *implode_inbuffer++;
}

extern unsigned int implode_bitbuf;
static unsigned int subbitbuf;
static unsigned int bitcount;
extern unsigned int implode_compsize;

// from saga nu2api/nucore/implode.cpp
// Not paired with a LIJ1 address: the functions here need it.
static void ImplodeFillBuf(int count) {
    implode_bitbuf <<= count;

    while (count > bitcount) {
        implode_bitbuf |= subbitbuf << (count -= bitcount);

        if (implode_compsize != 0) {
            implode_compsize--;

            subbitbuf = ImplodeGetByteFromMem() & 0xff;
        } else {
            subbitbuf = 0;
        }

        bitcount = 8;
    }

    implode_bitbuf |= subbitbuf >> (bitcount -= count);
}

// Not paired with a LIJ1 address: the functions here need it.
static unsigned int ImplodeGetBits(int count) {
    unsigned int value;

    if (count == 0) {
        return 0;
    }

    value = implode_bitbuf >> (0x20u - count);

    ImplodeFillBuf(count);

    return value;
}

static int g_implodeUnk00af5100; // bytes left in implode_inbuffer
extern unsigned int implode_origsize;

// Not paired with a LIJ1 address: the functions here need it.
static void ImplodeInitGetBits(void) {
    implode_bitbuf = 0;
    subbitbuf = 0;
    bitcount = 0;

    ImplodeFillBuf(0x20);
}

static int gExplodeInitialised = 1;
static unsigned short offset_table[0x100];
static unsigned char offset_len[0x13];
extern unsigned short implode_left[0x3fb];
extern unsigned short implode_right[0x3fb];

// from saga nu2api/nucore/implode.cpp
// Not paired with a LIJ1 address: the functions here need it.
static unsigned int ImplodeDecodeOffset(void) {
    unsigned int offset;

    offset = offset_table[implode_bitbuf >> 0x18];
    if (offset >= 0xe) {
        unsigned int mask = 0x800000;

        do {
            if ((implode_bitbuf & mask) != 0) {
                offset = implode_right[offset];
            } else {
                offset = implode_left[offset];
            }
            mask >>= 1;
        } while (offset >= 0xe);
    }
    ImplodeFillBuf(offset_len[offset]);

    if (offset != 0) {
        offset = (1u << (offset - 1)) + ImplodeGetBits(offset - 1);
    }

    return offset;
}

static unsigned int blocksize;

// Not paired with a LIJ1 address: the functions here need it.
static void ImplodeHufDecodeStart(void) {
    ImplodeInitGetBits();

    blocksize = 0;
}

// from saga nu2api/nucore/implode.cpp
// Not paired with a LIJ1 address: the functions here need it.
static void ImplodeMakeTable(int size, unsigned char *len, int unknown, unsigned short *table) {
    unsigned short symbol_count[17];
    unsigned short masks[17];
    unsigned short offsets[18];
    unsigned int symbol;
    int shift;
    unsigned int length;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int unknown2;
    unsigned int unknown3;
    unsigned int unknown4;
    unsigned short *cursor;

    for (i = 1; i <= 0x10; i++) {
        symbol_count[i] = 0;
    }

    for (i = 0; i < size; i++) {
        symbol_count[len[i]]++;
    }

    offsets[1] = 0;

    for (i = 1; i <= 0x10; i++) {
        offsets[i + 1] = offsets[i] + (symbol_count[i] << (0x10 - i));
    }

    if (offsets[0x11] != 0) {
        ImplodeError("Bad table");
    }

    shift = 0x10 - unknown;

    for (i = 1; i <= unknown; i++) {
        offsets[i] >>= shift;
        masks[i] = 1 << (unknown - i);
    }

    for (; i <= 0x10; i++) {
        masks[i] = 1 << (0x10 - i);
    }

    i = (int)offsets[unknown + 1] >> shift;
    if (i != 0) {
        for (j = 1 << unknown; i != j; i++) {
            table[i] = 0;
        }
    }

    unknown2 = size;
    unknown3 = 1 << (0xf - unknown);

    for (symbol = 0; symbol < size; symbol++) {
        if ((length = len[symbol]) == 0) {
            continue;
        }

        unknown4 = offsets[length] + masks[length];
        if (length <= unknown) {
            for (i = offsets[length]; i < unknown4; i++) {
                table[i] = symbol;
            }
        } else {
            j = offsets[length];
            cursor = table + (j >> shift);

            for (k = length - unknown; k != 0; k--) {
                if (*cursor == 0) {
                    implode_left[unknown2] = 0;
                    implode_right[unknown2] = implode_left[unknown2];
                    *cursor = unknown2;

                    unknown2++;
                }

                if ((j & unknown3) != 0) {
                    cursor = implode_right + *cursor;
                } else {
                    cursor = implode_left + *cursor;
                }

                j <<= 1;
            }

            *cursor = symbol;
        }

        offsets[length] = unknown4;
    }
}

// The encoder's Huffman tree builder: ar002's maketree.c (Okumura), with the
// make_len overflow message compiled out.

static int n;
static int heapsize;
static short heap[0x1fe + 1];
static unsigned short *freq;
static unsigned short *sortptr;
static unsigned short len_cnt[17];
static unsigned char *len;

// Not paired with a LIJ1 address: the functions here need it.
static void count_len(int i) {
    static int depth = 0;

    if (i < n) {
        len_cnt[(depth < 16) ? depth : 16]++;
    } else {
        depth++;
        count_len(implode_left[i]);
        count_len(implode_right[i]);
        depth--;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void make_len(int root) {
    int i, k;
    unsigned int cum;

    for (i = 0; i <= 16; i++) {
        len_cnt[i] = 0;
    }
    count_len(root);
    cum = 0;
    for (i = 16; i > 0; i--) {
        cum += len_cnt[i] << (16 - i);
    }
    while (cum != (1U << 16)) {
        len_cnt[16]--;
        for (i = 15; i > 0; i--) {
            if (len_cnt[i] != 0) {
                len_cnt[i]--;
                len_cnt[i + 1] += 2;
                break;
            }
        }
        cum--;
    }
    for (i = 16; i > 0; i--) {
        k = len_cnt[i];
        while (--k >= 0) {
            len[*sortptr++] = i;
        }
    }
}

// Not paired with a LIJ1 address: the functions here need it.
static void downheap(int i) {
    int j, k;

    k = heap[i];
    while ((j = 2 * i) <= heapsize) {
        if (j < heapsize && freq[heap[j]] > freq[heap[j + 1]]) {
            j++;
        }
        if (freq[k] <= freq[heap[j]]) {
            break;
        }
        heap[i] = heap[j];
        i = j;
    }
    heap[i] = k;
}

// Not paired with a LIJ1 address: the functions here need it.
static void make_code(int n, unsigned char len[], unsigned short code[]) {
    int i;
    unsigned short start[18];

    start[1] = 0;
    for (i = 1; i <= 16; i++) {
        start[i + 1] = (start[i] + len_cnt[i]) << 1;
    }
    for (i = 0; i < n; i++) {
        code[i] = start[len[i]]++;
    }
}

// The decoder's table readers (saga implode.cpp); they sit after the
// string/file code in the exe, inside the same nupad_gen.cpp TU span.

#define SELECT(dst, table, shift, count, initial_mask, len)                                                                                \
    {                                                                                                                                      \
        (dst) = (table)[implode_bitbuf >> shift];                                                                                          \
        if ((dst) >= (count)) {                                                                                                            \
            unsigned int mask = (initial_mask);                                                                                            \
            do {                                                                                                                           \
                if ((implode_bitbuf & mask) != 0)                                                                                          \
                    (dst) = implode_right[(dst)];                                                                                          \
                else                                                                                                                       \
                    (dst) = implode_left[(dst)];                                                                                           \
                mask >>= 1;                                                                                                                \
            } while ((dst) >= (count));                                                                                                    \
        }                                                                                                                                  \
        ImplodeFillBuf((len)[(dst)]);                                                                                                      \
    }
static unsigned short literal_table[0x1000];
static unsigned char literal_len[0x1fe];
// GLOBAL: LEGOINDY 0x00ad8584
static int bytes_to_copy;

// Not paired with a LIJ1 address: the functions here need it.
static void decode_start(void) {
    ImplodeHufDecodeStart();
    bytes_to_copy = 0;
}

// Not paired with a LIJ1 address: the functions here need it.
static void read_offset_len(int table_size, int bit_count, int zero_value) {
    int n;
    int i;
    int value;

    n = ImplodeGetBits(bit_count);
    if (n == 0) {
        value = ImplodeGetBits(bit_count);
        for (i = 0; i < table_size; i++) {
            offset_len[i] = 0;
        }
        for (i = 0; i < 0x100; i++) {
            offset_table[i] = value;
        }
        return;
    }

    i = 0;
    while (i < n) {
        value = implode_bitbuf >> 0x1d;
        if (value == 7) {
            for (unsigned int k = 0x10000000; (implode_bitbuf & k) != 0; k >>= 1, value++) {
            }
        }
        ImplodeFillBuf(value < 7 ? 3 : value - 3);
        offset_len[i] = value;
        i++;
        if (i == zero_value) {
            value = ImplodeGetBits(2);
            while (--value >= 0) {
                offset_len[i] = 0;
                i++;
            }
        }
    }
    for (; i < table_size; i++) {
        offset_len[i] = 0;
    }
    ImplodeMakeTable(table_size, offset_len, 8, offset_table);
}

// Not paired with a LIJ1 address: the functions here need it.
static void read_literal_len(void) {
    int n;
    int i;
    int value;

    n = ImplodeGetBits(9);
    if (n == 0) {
        value = ImplodeGetBits(9);
        for (i = 0; i < (int)sizeof(literal_len); i++) {
            literal_len[i] = 0;
        }
        for (i = 0; i < 0x1000; i++) {
            literal_table[i] = value;
        }
        return;
    }

    i = 0;
    while (i < n) {
        SELECT(value, offset_table, 0x18, 0x13, 0x800000, offset_len);
        if (value <= 2) {
            if (value == 0) {
                value = 1;
            } else if (value == 1) {
                value = ImplodeGetBits(4) + 0x3;
            } else {
                value = ImplodeGetBits(9) + 0x14;
            }
            while (--value >= 0) {
                literal_len[i] = 0;
                i++;
            }
        } else {
            literal_len[i] = value - 2;
            i++;
        }
    }
    for (; i < (int)sizeof(literal_len); i++) {
        literal_len[i] = 0;
    }
    ImplodeMakeTable(sizeof(literal_len), literal_len, 0xc, literal_table);
}

// Not paired with a LIJ1 address: the functions here need it.
static unsigned int ImplodeDecodeC(void) {
    unsigned int value;

    if (blocksize == 0) {
        blocksize = ImplodeGetBits(0x10);
        read_offset_len(0x13, 5, 3);
        read_literal_len();
        read_offset_len(0xe, 4, -1);
    }
    blocksize--;
    SELECT(value, literal_table, 0x14, 0x1fe, 0x80000, literal_len);
    return value;
}

// FUNCTION: LEGOINDY 0x006b4420
static void decode(unsigned int size, unsigned char *buf) {
    static unsigned int i;
    unsigned int n;
    unsigned int c;

    n = 0;
    while (--bytes_to_copy >= 0) {
        buf[n] = buf[i];
        i = (i + 1) & 0x1fff;
        if (++n == size) {
            return;
        }
    }
    for (;;) {
        c = ImplodeDecodeC();
        if (c <= 0xff) {
            buf[n] = c;
            if (++n == size) {
                return;
            }
        } else {
            bytes_to_copy = c - 0xfd;
            i = (n - ImplodeDecodeOffset() - 1) & 0x1fff;
            while (--bytes_to_copy >= 0) {
                buf[n] = buf[i];
                i = (i + 1) & 0x1fff;
                if (++n == size) {
                    return;
                }
            }
        }
    }
}

static unsigned char buffer[0x2000];
extern unsigned int implode_origsize;

// Not paired with a LIJ1 address: the functions here need it.
int ExplodeBufferNoHeader_6b4420(char *in_buf, char *out_buf, int compressed_size, int orig_size) {
    int total_read;
    unsigned int read_size;

    if (gExplodeInitialised == 0) {
        return 0;
    }
    implode_inbuffer = (unsigned char *)in_buf;
    implode_outbuffer = (unsigned char *)out_buf;
    implode_origsize = orig_size;
    implode_compsize = compressed_size;
    decode_start();
    total_read = 0;
    while (implode_origsize != 0) {
        read_size = implode_origsize > 0x2000 ? 0x2000 : implode_origsize;
        decode(read_size, buffer);
        memcpy(implode_outbuffer, buffer, read_size);
        implode_outbuffer += read_size;
        implode_origsize -= read_size;
        total_read += read_size;
    }
    return total_read;
}
