// Fast I/O using fread / fwrite
namespace FastIO {
    static const int BUF = 1 << 16;
    char ibuf[BUF], obuf[BUF];
    int ipos = 0, ilen = 0, opos = 0;
    inline char gc() {
        if (ipos == ilen) {
            ilen = fread(ibuf, 1, BUF, stdin);
            ipos = 0;
            if (!ilen) return EOF;
        }
        return ibuf[ipos++];
    }
    template <class T>
    inline bool readInt(T &x) {
        char c = gc();
        while (c != EOF && c <= ' ') c = gc();
        if (c == EOF) return false;
        bool neg = false;
        if (c == '-') neg = true, c = gc();
        unsigned long long u = 0;
        for (; c >= '0' && c <= '9'; c = gc()) u = u * 10 + (c - '0');
        x = neg ? T(-u) : T(u);
        return true;
    }
    inline void flush() {
        if (opos) fwrite(obuf, 1, opos, stdout), opos = 0;
    }
    inline void pc(char c) {
        if (opos == BUF) flush();
        obuf[opos++] = c;
    }
    template <class T>
    inline void writeInt(T x, char endc = '\n') {
        unsigned long long u = (x < 0) ? (pc('-'), -((unsigned long long)x)) : (unsigned long long)x;
        char s[24]; int n = 0;
        do { s[n++] = char('0' + u % 10); u /= 10; } while (u);
        while (n--) pc(s[n]);
        if (endc) pc(endc);
    }
    struct Flusher { ~Flusher() { flush(); } } flusher;
}
