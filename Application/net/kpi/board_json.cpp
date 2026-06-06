#include "board_json.hpp"
#include <string.h>

namespace
{

const char* memfind(const char* hay, const char* end, const char* needle)
{
    const int nlen = (int)strlen(needle);
    if (nlen == 0)
    {
        return 0;
    }
    for (const char* p = hay; p + nlen <= end; ++p)
    {
        if (memcmp(p, needle, (size_t)nlen) == 0)
        {
            return p;
        }
    }
    return 0;
}

// Locate quotedKey (e.g. "\"parts\"") in [p,end) and return the value start
// (just past the colon and any spaces), or 0.
const char* afterKey(const char* p, const char* end, const char* quotedKey)
{
    const char* k = memfind(p, end, quotedKey);
    if (k == 0)
    {
        return 0;
    }
    k += strlen(quotedKey);
    while (k < end && *k != ':')
    {
        ++k;
    }
    if (k < end)
    {
        ++k; // past ':'
    }
    while (k < end && (*k == ' ' || *k == '\t'))
    {
        ++k;
    }
    return (k < end) ? k : 0;
}

long parseLong(const char** pp, const char* end)
{
    const char* p = *pp;
    bool neg = false;
    if (p < end && *p == '-')
    {
        neg = true;
        ++p;
    }
    long v = 0;
    while (p < end && *p >= '0' && *p <= '9')
    {
        v = v * 10 + (*p - '0');
        ++p;
    }
    *pp = p;
    return neg ? -v : v;
}

// Parse a JSON number (fraction 0..1) as percent ×10: 0.131 -> 131, 0.3 -> 300.
int parseRateX10(const char** pp, const char* end)
{
    const char* p = *pp;
    bool neg = false;
    if (p < end && *p == '-')
    {
        neg = true;
        ++p;
    }
    long ip = 0;
    while (p < end && *p >= '0' && *p <= '9')
    {
        ip = ip * 10 + (*p - '0');
        ++p;
    }
    long frac = 0;
    int fdig = 0;
    if (p < end && *p == '.')
    {
        ++p;
        while (p < end && *p >= '0' && *p <= '9' && fdig < 3)
        {
            frac = frac * 10 + (*p - '0');
            ++p;
            ++fdig;
        }
        while (p < end && *p >= '0' && *p <= '9') // skip extra precision
        {
            ++p;
        }
    }
    while (fdig < 3) // right-pad to 3 fractional digits
    {
        frac *= 10;
        ++fdig;
    }
    long v = ip * 1000 + frac;
    *pp = p;
    return (int)(neg ? -v : v);
}

// Copy a JSON string value (pp at the opening quote) into dst (NUL-terminated).
void parseString(const char** pp, const char* end, char* dst, int cap)
{
    const char* p = *pp;
    int n = 0;
    if (p < end && *p == '"')
    {
        ++p;
    }
    while (p < end && *p != '"')
    {
        char c = *p;
        if (c == '\\' && (p + 1) < end)
        {
            ++p;
            char e = *p;
            c = (e == 'n') ? '\n' : (e == 't') ? '\t' : e;
        }
        if (n < cap - 1)
        {
            dst[n++] = c;
        }
        ++p;
    }
    if (p < end && *p == '"')
    {
        ++p;
    }
    dst[n] = '\0';
    *pp = p;
}

void parseProducts(const char* json, const char* end, BoardSnapshot& out)
{
    const char* a = memfind(json, end, "\"products\"");
    if (a == 0)
    {
        return;
    }
    const char* lb = a;
    while (lb < end && *lb != '[') { ++lb; }
    if (lb >= end) { return; }
    ++lb;
    const char* rb = lb;
    while (rb < end && *rb != ']') { ++rb; } // no nested arrays in this payload

    const char* p = lb;
    int count = 0;
    while (p < rb && count < ANDON_MAX_PRODUCTS)
    {
        const char* ob = p;
        while (ob < rb && *ob != '{') { ++ob; }
        if (ob >= rb) { break; }
        const char* oe = ob;
        while (oe < rb && *oe != '}') { ++oe; }
        if (oe >= rb) { break; }

        ProductInfo& pi = out.products[count];
        const char* f;
        f = afterKey(ob, oe, "\"name\"");    if (f) { parseString(&f, oe, pi.name, ANDON_NAME_LEN); }
        f = afterKey(ob, oe, "\"parts\"");   if (f) { pi.parts = (int32_t)parseLong(&f, oe); }
        f = afterKey(ob, oe, "\"nc_rate\""); if (f) { pi.ncRateX10 = parseRateX10(&f, oe); }
        pi.severity = Severity::Unknown;

        ++count;
        p = oe + 1;
    }
    out.productCount = count;
}

void parseDefects(const char* json, const char* end, BoardSnapshot& out)
{
    const char* a = memfind(json, end, "\"defects\"");
    if (a == 0)
    {
        return;
    }
    const char* lb = a;
    while (lb < end && *lb != '[') { ++lb; }
    if (lb >= end) { return; }
    ++lb;
    const char* rb = lb;
    while (rb < end && *rb != ']') { ++rb; }

    const char* p = lb;
    int count = 0;
    while (p < rb && count < ANDON_MAX_DEFECTS)
    {
        const char* ob = p;
        while (ob < rb && *ob != '{') { ++ob; }
        if (ob >= rb) { break; }
        const char* oe = ob;
        while (oe < rb && *oe != '}') { ++oe; }
        if (oe >= rb) { break; }

        DefectInfo& di = out.defects[count];
        const char* f;
        f = afterKey(ob, oe, "\"label\""); if (f) { parseString(&f, oe, di.label, ANDON_LABEL_LEN); }
        f = afterKey(ob, oe, "\"count\""); if (f) { di.count = (int32_t)parseLong(&f, oe); }
        f = afterKey(ob, oe, "\"ratio\""); if (f) { di.ratioX10 = parseRateX10(&f, oe); }
        di.severity = Severity::Unknown;

        ++count;
        p = oe + 1;
    }
    out.defectCount = count;
}

} // namespace

bool board_json_parse(const char* json, int len, BoardSnapshot& out)
{
    if (json == 0 || len <= 0)
    {
        return false;
    }

    memset(&out, 0, sizeof(out));
    const char* end = json + len;

    // Top-level scalars live before the "products" array.
    const char* prod = memfind(json, end, "\"products\"");
    const char* scalarEnd = prod ? prod : end;

    const char* f;
    f = afterKey(json, scalarEnd, "\"nc_rate\"");         if (f) { out.ncRateX10     = parseRateX10(&f, scalarEnd); }
    f = afterKey(json, scalarEnd, "\"inspected_parts\""); if (f) { out.inspectedParts = (int32_t)parseLong(&f, scalarEnd); }
    f = afterKey(json, scalarEnd, "\"nc_parts\"");        if (f) { out.ncParts        = (int32_t)parseLong(&f, scalarEnd); }

    parseProducts(json, end, out);
    parseDefects(json, end, out);

    out.valid = true;
    return true;
}
