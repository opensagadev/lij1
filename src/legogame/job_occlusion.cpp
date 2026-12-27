// legogame/job_occlusion.cpp: ported from lb1 (tools/mapping/port.py).
#pragma optimize("", off)
#pragma inline_depth(0)

// FUNCTION: LEGOINDY 0x00711ae0
void JobOccVec4Set(float *v, float x, float y, float z, float w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

// FUNCTION: LEGOINDY 0x00711b50
void JobOccVec4Mul(float *d, const float *a, const float *b) {
    d[0] = a[0] * b[0];
    d[1] = a[1] * b[1];
    d[2] = a[2] * b[2];
    d[3] = a[3] * b[3];
}

// FUNCTION: LEGOINDY 0x00711ba0
void JobOccVec4Copy(float *d, const float *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

// FUNCTION: LEGOINDY 0x00711be0
void JobOccVec3Add(float *d, const float *a, const float *b) {
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

// FUNCTION: LEGOINDY 0x00711c20
void JobOccVec3Transform(float *d, const float *v, const float *m) {
    d[0] = v[0] * m[0] + v[1] * m[4] + v[2] * m[8] + m[12];
    d[1] = v[0] * m[1] + v[1] * m[5] + v[2] * m[9] + m[13];
    d[2] = v[0] * m[2] + v[1] * m[6] + v[2] * m[10] + m[14];
    d[3] = v[0] * m[3] + v[1] * m[7] + v[2] * m[11] + m[15];
}

// FUNCTION: LEGOINDY 0x00711cf0
void JobOccVec3Scale(float *d, const float *a, float s) {
    d[0] = a[0] * s;
    d[1] = a[1] * s;
    d[2] = a[2] * s;
}

// FUNCTION: LEGOINDY 0x00711d20
void JobOccVec3Sub(float *d, const float *a, const float *b) {
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

// FUNCTION: LEGOINDY 0x00711ec0
bool JobOccGetBit(unsigned int index, const unsigned char *bits) {
    unsigned int byteIndex = index >> 3;
    unsigned int bitIndex = index - (byteIndex << 3);
    bool result = (bits[byteIndex] >> bitIndex) & 1;
    return result;
}

// FUNCTION: LEGOINDY 0x00711f80
int JobOccGet2Bits(const unsigned char *bits, unsigned int index) {
    return (bits[index >> 2] >> ((index & 3) << 1)) & 3;
}
struct nuvec_s;

void NuVecMax(nuvec_s *, nuvec_s *, nuvec_s *);
struct nuvec_s;

void NuVecMin(nuvec_s *, nuvec_s *, nuvec_s *);

// FUNCTION: LEGOINDY 0x00711b10
void JobOccUnk00711b10(float *a, float *b, float *c) {
    NuVecMin((nuvec_s *)a, (nuvec_s *)b, (nuvec_s *)c);
}

// FUNCTION: LEGOINDY 0x00711b30
void JobOccUnk00711b30(float *a, float *b, float *c) {
    NuVecMax((nuvec_s *)a, (nuvec_s *)b, (nuvec_s *)c);
}

// Not paired with a LIJ1 address: the functions here need it.
void JobOccVec3TransformMtx(float *d, const float *v, const float *m) {
    d[0] = v[0] * m[0] + v[1] * m[4] + v[2] * m[8] + m[12];
    d[1] = v[0] * m[1] + v[1] * m[5] + v[2] * m[9] + m[13];
    d[2] = v[0] * m[2] + v[1] * m[6] + v[2] * m[10] + m[14];
    d[3] = v[0] * m[3] + v[1] * m[7] + v[2] * m[11] + m[15];
}

// `mask` must be block-scoped: /Od places inner-block locals below the
// function-scope ones.
// FUNCTION: LEGOINDY 0x00711f00
void JobOccSet2Bits(unsigned char *bits, unsigned int index, unsigned char value) {
    unsigned int byteIndex = index >> 2;
    unsigned int shift = (index & 3) << 1;
    {
        unsigned char mask = 3 << shift;
        bits[byteIndex] |= mask;
        bits[byteIndex] ^= mask;
    }
    bits[byteIndex] |= value << shift;
}

// True when the box [min, max] (xy in clip space, z >= 0) is not fully inside.
// FUNCTION: LEGOINDY 0x007122c0
bool JobOccBoxOutsideClip(const float *max, const float *min) {
    bool result;
    if (!(min[0] < -1.0) && !(min[1] < -1.0) && !(min[2] < 0.0) && !(max[0] > 1.0) && !(max[1] > 1.0)) {
        result = false;
    } else {
        result = true;
    }
    return result;
}

// FUNCTION: LEGOINDY 0x00712340
bool JobOccUnk00712340(const float *a, const float *b, const float *c, const float *d) {
    bool result;
    if (a[2] > d[2] && a[0] > c[0] && a[1] > c[0] && b[0] < d[0] && b[1] < d[1]) {
        result = true;
    } else {
        result = false;
    }
    return result;
}

struct __declspec(align(16)) JobOccVec {
    float v[4];
    JobOccVec();
    JobOccVec &Set(const float *src);
    JobOccVec &operator*=(float s);
    JobOccVec &Add(const float *o);
};

struct JobOccVecHolder {
    float v[4];
    JobOccVec Mul(const float *other);
};

// FUNCTION: LEGOINDY 0x00712260
JobOccVec JobOccVecHolder::Mul(const float *other) {
    JobOccVec result;
    JobOccVec4Mul(result.v, v, other);
    return result;
}

// FUNCTION: LEGOINDY 0x007123c0
void JobOccProject(JobOccVec *vec, const float *m) {
    JobOccVec t;
    JobOccVec3TransformMtx(t.v, vec->v, m);
    vec->Set(t.v);
    *vec *= 1.0f / vec->v[3];
}

struct JobOccVecSet {
    float v[4];
    void Unk00403f00(float x, float y, float z, float w);
    void Unk005224e0(float x, float y, float z, float w);
};

// GLOBAL: LEGOINDY 0x02a115b0
int g_jobOccCubeInitialised;
// GLOBAL: LEGOINDY 0x02a11650
JobOccVecSet g_jobOccCube[8];

// FUNCTION: LEGOINDY 0x00711d60
void JobOccInitCube() {
    if (g_jobOccCubeInitialised == 0) {
        g_jobOccCube[0].Unk005224e0(1.0f, 1.0f, 1.0f, 1.0f);
        g_jobOccCube[1].Unk005224e0(1.0f, 1.0f, -1.0f, 1.0f);
        g_jobOccCube[2].Unk005224e0(-1.0f, 1.0f, -1.0f, 1.0f);
        g_jobOccCube[3].Unk005224e0(-1.0f, 1.0f, 1.0f, 1.0f);
        g_jobOccCube[4].Unk005224e0(-1.0f, -1.0f, 1.0f, 1.0f);
        g_jobOccCube[5].Unk005224e0(-1.0f, -1.0f, -1.0f, 1.0f);
        g_jobOccCube[6].Unk005224e0(1.0f, -1.0f, -1.0f, 1.0f);
        g_jobOccCube[7].Unk005224e0(1.0f, -1.0f, 1.0f, 1.0f);
        g_jobOccCubeInitialised = 1;
    }
}

// Same 16-byte aligned layout, no constructor (no ctor call in the original).
struct __declspec(align(16)) JobOccVecB {
    float v[4];
    JobOccVecB &Unk005f2940(JobOccVecB *out, const JobOccVecB *other);
};

// Counts edges of a 4-vertex polygon crossed by the horizontal ray from p;
// 0 as soon as two are hit.
// FUNCTION: LEGOINDY 0x00712430
unsigned char JobOccPointInQuad(const float *p, JobOccVecB *quad) {
    unsigned int count = 0;
    unsigned int i;
    for (i = 0; i < 4; i++) {
        JobOccVecB *a = &quad[i];
        JobOccVecB *b = &quad[(i + 1) % 4];
        JobOccVecB d;
        b->Unk005f2940(&d, a);
        float t = (p[1] - a->v[1]) / d.v[1];
        float x = t * d.v[0] + a->v[0];
        if (t > 0.0 && t < 1.0 && x > p[0]) {
            count++;
        }
        if (count == 2) {
            return 0;
        }
    }
    return (unsigned char)count;
}

void NuFree(void *ptr, const char *file, int line);

struct JobOccSrc {
    const JobOccVec *verts; // 0x0, 4 clip-space points per item
    int unk4;
    unsigned int *countPtr; // 0x8
};

struct VecMinView {
    float v[4];
    void Min(VecMinView *o);
    void Max(VecMinView *o);
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// Projects each item's 4 points, builds a min/max pair per item and drops
// the items whose box is outside clip space; returns the number kept.
// Not paired with a LIJ1 address: the functions here need it.
int JobOccUnk00712520(JobOccVec **out, JobOccSrc *src, const float *m) {
    // The local names and their declaration order give the /Od stack slots.
    JobOccVec *numP; // corner being projected
    unsigned int j;
    int outs; // first output of this item
    JobOccVecSet *max;
    JobOccVecSet *loPtr;
    unsigned int box;
    const JobOccVec *source;
    unsigned int item; // number of items
    int culled;
    item = *src->countPtr;
    source = src->verts;
    culled = 0;
    *out = (JobOccVec *)NuMemAllocFn(item * 6 * 16, ".\\job_occlusion.cpp", 0xcf);
    for (box = 0; box < item; box++) {
        outs = (box - culled) * 6;
        loPtr = (JobOccVecSet *)&(*out)[outs + 4];
        max = (JobOccVecSet *)&(*out)[outs + 5];
        loPtr->Unk005224e0(2.0f, 2.0f, 2.0f, 1.0f);
        max->Unk005224e0(-2.0f, -2.0f, -2.0f, 1.0f);
        for (j = 0; j < 4; j++) {
            (*out)[outs + j].Set(source[j + box * 4].v);
            numP = &(*out)[outs + j];
            JobOccProject(numP, m);
            ((VecMinView *)loPtr)->Min((VecMinView *)numP);
            ((VecMinView *)max)->Max((VecMinView *)numP);
        }
        if (JobOccBoxOutsideClip(loPtr->v, max->v)) {
            culled++;
        }
    }
    return item - culled;
}

// Tests the 8 corners of a box (item origin + cube corners * item extent)
// projected with m against the clip box and the per-entry rectangles in buf
// (0x60 each).
// FUNCTION: LEGOINDY 0x00711fa0
unsigned char JobOccUnk00711fa0(const float *item, const float *m, void *buf, unsigned int count) {
    const float *a = item;
    const float *b = item + 4;
    JobOccVec vecs[8];
    JobOccVecSet lo;
    JobOccVecSet hi;
    lo.Unk00403f00(2.0f, 2.0f, 2.0f, 1.0f);
    hi.Unk00403f00(-2.0f, -2.0f, -2.0f, 1.0f);
    for (unsigned int i = 0; i < 8; i++) {
        vecs[i].Set(((JobOccVecHolder *)&g_jobOccCube[i])->Mul(b).v);
        vecs[i].Add(a);
        vecs[i].v[3] = 1.0f;
        JobOccProject(&vecs[i], m);
        ((VecMinView *)&lo)->Min((VecMinView *)&vecs[i]);
        ((VecMinView *)&hi)->Max((VecMinView *)&vecs[i]);
    }
    if (JobOccBoxOutsideClip(lo.v, hi.v)) {
        return 1;
    }
    for (unsigned int j = 0; j < count; j++) {
        JobOccVecB *box = (JobOccVecB *)buf + j * 6;
        const float *r0 = (const float *)box + 0x10;
        const float *r1 = (const float *)box + 0x14;
        if (!JobOccUnk00712340(lo.v, hi.v, r0, r1)) {
            continue;
        }
        int all = 1;
        for (unsigned int k = 0; k < 8; k++) {
            if (!JobOccPointInQuad(vecs[k].v, box)) {
                all = 0;
                break;
            }
        }
        if (all == 0) {
            continue;
        }
        return 1;
    }
    return 0;
}

struct JobOccHeader {
    unsigned int unk0;
    unsigned char pad[4];
    unsigned int *countPtr;
};

struct JobOccList {
    unsigned char *items;
    unsigned int bits;
    int count;
};

struct JobOccJob {
    JobOccHeader *header;
    unsigned int *flags;
    JobOccList *list;
    int unk0c;
};

struct JobOccItem {
    unsigned char b[0x20];
};

// The local names and their declaration order are chosen for their stack
// slots: /Od orders the slots by name hash, then by declaration.
// FUNCTION: LEGOINDY 0x00711970
void JobOccRun(JobOccJob *job) {
    unsigned int j;
    unsigned int numEntries;
    JobOccVecB *pBox;
    int pos; // box bit index
    int source;
    unsigned int bit; // enabled-box word
    void *buffer;
    void *keptData; // occluders kept
    JobOccHeader *theHeader;
    JobOccList *boxInfo;
    int countBuf;           // the list's matrix
    unsigned int limit;     // number to test
    unsigned int *flagBits; // job->flags
    unsigned int occlusion; // 2 result bits per box
    unsigned int n;         // boxes tested
    JobOccInitCube();
    theHeader = job->header;
    flagBits = job->flags;
    boxInfo = job->list;
    source = job->unk0c;
    occlusion = theHeader->unk0;
    bit = *flagBits;
    countBuf = boxInfo->count;
    limit = *theHeader->countPtr;
    buffer = 0;
    keptData = (void *)JobOccUnk00712520((JobOccVec **)&buffer, (JobOccSrc *)source, (const float *)countBuf);
    n = 0;
    pos = 0;
    numEntries = boxInfo->bits >> 5;
    pBox = (JobOccVecB *)boxInfo->items;
    for (j = 0; j < numEntries && n < limit; j++) {
        while (!JobOccGetBit(pos, (const unsigned char *)bit)) {
            pos++;
        }
        int state = (signed char)JobOccGet2Bits((const unsigned char *)occlusion, pos);
        if (state == 1) {
            if (JobOccUnk00711fa0((const float *)&pBox[j * 2], (const float *)countBuf, (void *)buffer, (unsigned int)keptData)) {
                JobOccSet2Bits((unsigned char *)occlusion, pos, 0);
            }
        }
        n++;
        pos++;
    }
    NuFree(buffer, ".\\job_occlusion.cpp", 0x124);
}

// Empty functions at the end of the TU's address neighbourhood.
#pragma inline_depth()
#pragma optimize("", on)

// FUNCTION: LEGOINDY 0x0076b1e0
void Unk_0076b1e0() {
}

// FUNCTION: LEGOINDY 0x0076b1f0
void Unk_0076b1f0() {
}
